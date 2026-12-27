// libnc -- src\ncmirror\args.hpp
// Author: Will Marshall
// Created: 12/26/2026, 5:33:02 PM

#ifndef ARGS_HPP
#define ARGS_HPP

#include <string>
#include <iostream>

struct Args {
  std::string input_path;
  std::string output_path;
  double reference_x_position;
  double reference_y_position;
  double reference_z_position;
  double normal_x_component;
  double normal_y_component;
  double normal_z_component;

  private:
    struct ParseFlags {
      struct ParseFlag {
        bool parsing_complete = false;
        bool parsing_active = false;
        
        bool is_parsing_active() const noexcept { return (parsing_active && (!parsing_complete)); }
        void activate_parsing() noexcept { parsing_active = true; }
        bool is_parsing_complete() const noexcept { return parsing_complete; }
        bool should_begin_parsing() const noexcept { return (!(parsing_active || parsing_complete)); }
        void complete_parsing() noexcept { parsing_active = false; parsing_complete = true; }
      };

      ParseFlag input_path;
      ParseFlag output_path;
      ParseFlag reference_x_position;
      ParseFlag reference_y_position;
      ParseFlag reference_z_position;
      ParseFlag normal_x_component;
      ParseFlag normal_y_component;
      ParseFlag normal_z_component;
    };

    bool try_begin_parse(const std::string& arg, const char* short_name, const char* long_name, ParseFlags::ParseFlag& flag) {
      if (((arg.compare(short_name) == 0) || (arg.compare(long_name) == 0)) && (flag.should_begin_parsing())) {
        flag.activate_parsing();
        return true;
      } else {
        return false;
      }
    }
    bool try_parse_num(const std::string& arg, double& out, ParseFlags::ParseFlag& flag) {
      if (flag.is_parsing_active()) {
        out = std::stod(arg);
        flag.complete_parsing();
        return true;
      } else {
        return false;
      }
    }
    bool try_parse_str(const std::string& arg, std::string& out, ParseFlags::ParseFlag& flag) {
      if (flag.is_parsing_active()) {
        out = arg;
        flag.complete_parsing();
        return true;
      } else {
        return false;
      }
    }

  public:
    Args() noexcept = default;
    Args(int argc, char** argv) 
      : reference_x_position { 0.0 }
      , reference_y_position { 0.0 } 
      , reference_z_position { 0.0 } 
      , normal_x_component { 1.0 } 
      , normal_y_component { 0.0 } 
      , normal_z_component { 0.0 } {
      ParseFlags flags;
      std::string arg;
      for (int i = 1 ; i < argc ; ++i) {
        #define PARSE_TARGETS                                                   \
          X("-i", "--input-file", input_path, str)                              \
          X("-o", "--output-file", output_path, str)                            \
          X("-x0", "--reference-x-position", reference_x_position, num)         \
          X("-y0", "--reference-y-position", reference_y_position, num)         \
          X("-z0", "--reference-z-position", reference_z_position, num)         \
          X("-nx", "--normal-x-component", normal_x_component, num)             \
          X("-ny", "--normal-y-component", normal_y_component, num)             \
          X("-nz", "--normal-z-component", normal_z_component, num)                  
        #define X(shrt_flag, long_flag, flag, val_type)                         \
          else if (try_begin_parse(arg, shrt_flag, long_flag, flags.flag)) {}        \
          else if (try_parse_##val_type(arg, flag, flags.flag)) {}
          arg = argv[i];
        if ((arg.compare("-h") == 0) || (arg.compare("--help") == 0)) { throw 0; }
        PARSE_TARGETS
        else {
          std::cerr << "Unrecognized input argument: " << arg << std::endl;
          throw 0;
        }
        #undef X
      }
      if (!flags.input_path.is_parsing_complete()) {
        std::cerr << "Missing required input path argument!" << std::endl;
        throw 0;
      } else if (!flags.output_path.is_parsing_complete()) {
        std::cerr << "Missing required output path argument!" << std::endl;
        throw 0;
      } else if (
        flags.normal_x_component.is_parsing_complete() != flags.normal_y_component.is_parsing_complete()
      ) {
        std::cerr << "Must provide both X and Y normal vector components when either an X or Y component is specified!"
                  << std::endl;
        throw 0;
      }
    }
};

std::ostream& operator << (std::ostream& os, const Args& a) {
  os << "ncmirror\n"
     << "\tMirrors a GCode program over a specified plane.\n\n"
     << "Usage:\n"
     << "\tncmirror -i [input_path] -o [output_path] -x0 [reference_x_position] -y0 [reference_y_position] -z0 [reference_z_position] -nx [normal_x] -ny [normal_y] -nz [normal_z]\n\n"
     << "Arguments:\n"
     << "\t-i, --input-file               [REQUIRED]\n"
     << "\t\tPath to the input GCode program to load and mirror.\n"
     << "\t-o, --output-file              [REQUIRED]\n"
     << "\t\tPath to save the mirrored GCode program to.\n"
     << "\t-x0, -reference-x-position\n"
     << "\t\tThe x-position of a reference point on the mirror plane. The default value is 0.\n"
     << "\t-y0, -reference-y-position\n"
     << "\t\tThe y-position of a reference point on the mirror plane. The default value is 0.\n"
     << "\t-z0, -reference-z-position\n"
     << "\t\tThe z-position of a reference point on the mirror plane. The default value is 0.\n"
     << "\t-nx, -normal-x-component\n"
     << "\t\tThe x-component of the mirror plane normal vector. When specified, a value must also be given for the `-ny` argument. The default value is 1.\n"
     << "\t-ny, -normal-y-component\n"
     << "\t\tThe y-component of the mirror plane normal vector. When specified, a value must also be given for the `-nx` argument. The default value is 0.\n"
     << "\t-nz, -normal-z-component\n"
     << "\t\tThe z-component of the mirror plane normal vector. The default value is 0.\n"
     << "\t-h, --help\n"
     << "\t\tPrints this message.\n\n";
  return os;
}

#endif // ARGS_HPP