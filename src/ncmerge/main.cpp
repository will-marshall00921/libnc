// libnc -- src\ncmerge\main.cpp
// Author: Will Marshall
// Created: 11/24/2026, 2:18:00 PM

#include <nc/utility.hpp>
#include <string>
#include <stdexcept>
#include <iterator>
#include <iostream>

struct Args {
  std::vector<std::string> input_paths;
  std::string output_path;

  static constexpr int PRINT_HELP = 1;

  Args() = default;
  Args(const Args&) = default;
  Args(Args&&) = default;

  Args(int argc, char** argv) {
    bool parsing_inputs = false;
    bool parsing_output = false;
    bool parsing_repeat = false;
    int repeat_count = 1;
    for (int arg_num = 1 ; arg_num < argc ; ++arg_num) {
      if (
        (std::string("-h").compare(argv[arg_num]) == 0) 
          || (std::string("--help").compare(argv[arg_num]) == 0)
      ) {
        throw PRINT_HELP;
      } else if (
        (std::string("-i").compare(argv[arg_num]) == 0)
          || (std::string("--input-paths").compare(argv[arg_num]) == 0)
      ) {
        parsing_inputs = true;
        parsing_output = false;
      } else if (
        (std::string("-r").compare(argv[arg_num]) == 0)
          || (std::string("--repeated").compare(argv[arg_num]) == 0)
      ) {
        parsing_repeat = true;
      } else if (
        (std::string("-o").compare(argv[arg_num]) == 0)
          || (std::string("--output-path").compare(argv[arg_num]) == 0)
      ) {
        parsing_output = true;
        parsing_inputs = false;
      } else if (parsing_repeat) {
        try {
          repeat_count = std::stoi(argv[arg_num]);
        } catch (...) { throw PRINT_HELP; }
        if (!input_paths.empty()) {
          const std::string last_input_path = input_paths.back();
          while ((--repeat_count) > 0) {
            input_paths.push_back(last_input_path);
          }
        }
        parsing_repeat = false;
      } else if (parsing_inputs) {
        input_paths.push_back(std::string(argv[arg_num]));
      } else if (parsing_output) {
        if (!output_path.empty()) { throw PRINT_HELP; }
        output_path = std::string(argv[arg_num]);
      } else {
        throw PRINT_HELP;
      }
    }
    if (input_paths.empty() || output_path.empty()) {
      throw PRINT_HELP;
    }
  }

  ~Args() noexcept = default;

  Args& operator = (const Args&) = default;
  Args& operator = (Args&&) = default;
};

int main(int argc, char** argv) {
  Args args;
  try {
    args = Args(argc, argv);
  } catch (...) {
    std::cout << "ncmerge:\n"
              << "\tCombines GCode files into a single program, stripping\n"
              << "\tany program end codes and inserting only one at the end.\n\n"
              << "Usage:\n"
              << "\tncmerge -i [input_path_1] [input_path_2] [...] -o [output_path]\n"
              << "\n"
              << "\tncmerge -i [input_path_1] -r [repeat_count_1] [input_path_2] -r [repeat_count_2] [...] -o [output_path]\n\n"
              << "Arguments:\n"
              << "\t-i, --input-path\t[REQUIRED]\n"
              << "\t\tFlag to signal input paths are to follow.\n"
              << "\t-o, --output-path\t[REQUIRED]\n"
              << "\t\tFlag to signal output path is to follow.\n"
              << "\t-r, --repeated\n"
              << "\t\tRepeats the last file a given number of times.\n"
              << "\t-h, --help\n"
              << "\t\tPrints this message.\n" << std::endl;
    return 0;
  }
  nc::Program combined_program;
  for (const std::string& input_path : args.input_paths) {
    try {
      nc::Program input_program = nc::read_program(input_path);
      const nc::Code& input_final_code = input_program.back().code();
      if ((input_final_code == nc::Code::M30) || (input_final_code == nc::Code::M2)) {
        input_program.erase(std::prev(input_program.end()));
      }
      combined_program.reserve(input_program.size() + combined_program.size());
      combined_program.insert(combined_program.end(), input_program.begin(), input_program.end());
      std::cout << "-- Read input file: '" << input_path << "' (" << input_program.size() << " lines)" << std::endl;
    } catch (const std::exception& e) {
      std::cerr << "Failed to read file '" << input_path << "': " << e.what() << std::endl;
      return 1;
    }
  }
  combined_program.push_back(nc::Block(nc::Code::M30, {}));
  if (!nc::write_program(args.output_path, combined_program)) {
    std::cerr << "Failed to write file '" << args.output_path << "'!" << std::endl;
    return 1;
  }
  std::cout << "-- Write output file: '" << args.output_path << "' (" << combined_program.size() << " lines)" << std::endl;
  return 0;
}