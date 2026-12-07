// libnc -- src\ncbreak\main.cpp
// Author: Will Marshall
// Created: 12/7/2026, 11:26:01 AM

#include <nc/utility.hpp>
#include <nc/machine_state.hpp>

#include <iostream>
#include <stdexcept>
#include <string>

struct Args {
  public:
    std::string input_path;
    std::string output_path;
    int interval;
    int dwell;
    bool verbose_mode;

    struct ParseFlags {
      struct ParseFlag {
        bool parsed;
        bool parsing;

        ParseFlag() noexcept : parsed { false }, parsing { false } {}

        bool is_parsing() const noexcept { return parsing; }
        void begin_parsing() noexcept { parsing = true; }
        bool is_parsed() const noexcept { return parsed; }
        bool should_begin_parsing() const noexcept { return (!(parsing || parsed)); }
        void parse_done() noexcept { parsing = false; parsed = true; }
      };

      ParseFlag input_path;
      ParseFlag output_path;
      ParseFlag interval;
      ParseFlag dwell;
      ParseFlag verbose_mode;
    };

  private:
    bool try_begin_parse(const std::string& arg, const char* short_name, const char* long_name, ParseFlags::ParseFlag& flag) {
      if (((arg.compare(short_name) == 0) || (arg.compare(long_name) == 0)) && (flag.should_begin_parsing())) {
        flag.begin_parsing();
        return true;
      } else {
        return false;
      }
    }
    bool try_parse_int(const std::string& arg, int& out, ParseFlags::ParseFlag& flag) {
      if (flag.is_parsing()) {
        out = std::stoi(arg);
        flag.parse_done();
        return true;
      } else {
        return false;
      }
    }
    bool try_parse_str(const std::string& arg, std::string& out, ParseFlags::ParseFlag& flag) {
      if (flag.is_parsing()) {
        out = arg;
        flag.parse_done();
        return true;
      } else {
        return false;
      }
    }

  public:
    Args() noexcept = default;

    Args(int argc, char** argv) {
      ParseFlags flags;
      for (int i = 1 ; i < argc ; i ++) {
        const char* arg = argv[i];
        const std::string arg_str(arg);
        if ((arg_str.compare("-h") == 0) || (arg_str.compare("--help") == 0)) {
          throw 0;
        } 
        else if (try_begin_parse(arg_str, "-i", "--input-file", flags.input_path)) {}
        else if (try_parse_str(arg_str, input_path, flags.input_path)) {}
        else if (try_begin_parse(arg_str, "-o", "--output-file", flags.output_path)) {}
        else if (try_parse_str(arg_str, output_path, flags.output_path)) {}
        else if (try_begin_parse(arg_str, "-e", "--every", flags.interval)) {}
        else if (try_parse_int(arg_str, interval, flags.interval)) {}
        else if (try_begin_parse(arg_str, "-d", "--dwell", flags.dwell)) {}
        else if (try_parse_int(arg_str, dwell, flags.dwell)) {}
        else if (((arg_str.compare("-v") == 0) || (arg_str.compare("--verbose") == 0)) && (!flags.verbose_mode.parsed)) {
          verbose_mode = true;
          flags.verbose_mode.parsed = true;
        }
        else {
          std::cerr << "Unrecognized input argument: " << arg_str << std::endl;
          throw 0;
        }
      }
      if (!flags.input_path.is_parsed()) {
        std::cerr << "Missing required input path argument." << std::endl;
        throw 0;
      }
      if (!flags.output_path.is_parsed()) {
        std::cerr << "Missing required output path argument." << std::endl;
        throw 0;
      }
      if (!flags.interval.is_parsed()) {
        std::cerr << "Missing required time interval argument." << std::endl;
        throw 0;
      }
      if (!flags.dwell.is_parsed()) {
        std::cerr << "Missing required dwell argument." << std::endl;
        throw 0;
      }
      if (interval <= 0) {
        std::cerr << "Illegal time interval: " << interval << std::endl;
        throw 0;
      }
      if (dwell <= 0) {
        std::cerr << "Illegal dwell time: " << dwell << std::endl;
        throw 0;
      }
    }
};

std::ostream& operator << (std::ostream& os, const Args& a) {
  os << "ncbreak\n"
     << "\tInjects pause commands for a specific dwell time on an interval to\n"
     << "\tprotect diode health and assist with stability.\n\n"
     << "Usage:\n"
     << "\tncbreak -i [input_path] -o [output_path] -e [time_interval] -d [dwell_time]\n\n"
     << "Arguments:\n"
     << "\t-i, --input-file         [REQUIRED]\n"
     << "\t\tPath to the input GCode program to modify.\n"
     << "\t-o, --output-file        [REQUIRED]\n"
     << "\t\tPath to save the modified GCode program to.\n"
     << "\t-e, --every              [REQUIRED]\n"
     << "\t\tThe time interval to inject pauses at in integer seconds.\n"
     << "\t-d, --dwell              [REQUIRED]\n"
     << "\t\tThe dwell time of each pause in integer seconds.\n"
     << "\t-v, --verbose\n"
     << "\t\tFlag to enable verbose output.\n\n";
  return os;
}

int main(int argc, char** argv) {
  Args args;
  try {
    args = Args(argc, argv);
  } catch (...) {
    std::cerr << args;
    return 1;
  }

  std::cout << "-- Reading input file: '" << args.input_path << "'\n";
  nc::Program input_program;
  try {
    input_program = nc::read_program(args.input_path);
  } catch (std::runtime_error& e) {
    std::cerr << "Failed to read file: " << e.what() << std::endl;
    return 1;
  }
  std::cout << "-- File loaded successfully: '" << args.input_path << "' ("
            << input_program.size() << " lines)\n";
  std::cout << "-- Injecting pauses...\n";
  const nc::Program pause_code = {
    nc::Block(nc::Code::M5, {}),
    nc::Block(nc::Code::G4, {{nc::Param::P, static_cast<double>(args.dwell)}}),
  };
  int input_line_num = 0;
  int output_line_num = 0;
  nc::MachineState machine_state;
  if (!args.verbose_mode) {
    machine_state.disable_warnings();
  }
  nc::Program output_program;
  output_program.reserve(input_program.size());
  int pause_count = 0;
  for (; input_line_num < input_program.size() ; ++input_line_num) {
    const nc::Block& input_block = input_program.at(input_line_num);
    machine_state << input_block;
    output_program.push_back(input_block);
    ++output_line_num;
    if (machine_state.spindle_status() != nc::MachineState::SPINDLE_DISABLED) {
      if (machine_state.estimated_spindle_time() >= args.interval) {
        output_program.push_back(pause_code[0]);
        output_program.push_back(pause_code[1]);
        nc::Block resume_block(nc::Code::NullCode, {});
        if (machine_state.spindle_status() == nc::MachineState::SPINDLE_CW) {
          resume_block = nc::Block(nc::Code::M2, {{nc::Param::S, machine_state.spindle_speed()}});
        } else {
          resume_block = nc::Block(nc::Code::M3, {{nc::Param::S, machine_state.spindle_speed()}});
        }
        output_program.push_back(resume_block);
        if (args.verbose_mode) {
          std::cout << "-- Inserted pause at line [" << input_line_num << " -> "
                    << output_line_num << "]!\n";
        }
        output_line_num += 3;
        ++pause_count;
        machine_state.reset_spindle_time();
      }
    }
  }
  std::cout << "-- Insertion completed successfully [" << pause_count << " pauses]!\n";
  std::cout << "-- Writing to file...\n";
  if (!nc::write_program(args.output_path, output_program)) {
    std::cerr << "Failed to write file: " << args.output_path << "\n\n";
    return 1;
  }
  std::cout << "-- File saved: '" << args.output_path << "' (" << output_program.size() << " lines)!\n";
  return 0;
}