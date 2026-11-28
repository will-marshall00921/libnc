// libnc -- src\ncrotate\main.cpp
// Author: Will Marshall
// Created: 11/27/2026, 7:03:08 PM

#include "rotate.hpp"
#include <nc/utility.hpp>
#include <nc/machine_state.hpp>
#include <string>
#include <stdexcept>
#include <iostream>

class Args {
  struct ParseFlags {
    struct ParseFlag {
      bool parsing;
      bool parsed;

      ParseFlag() : parsing { false }
                  , parsed { false }
                  {}

      bool done() const noexcept { return (parsing && parsed); }

      void completed() noexcept {
        parsing = false;
        parsed = true;
      }
    };

    ParseFlag x_position;
    ParseFlag y_position;
    ParseFlag z_position;
    ParseFlag axis_x_direction;
    ParseFlag axis_y_direction;
    ParseFlag axis_z_direction;
    ParseFlag rotate_angle;
    ParseFlag input_path;
    ParseFlag output_path;
  };

  bool is_flag(const char* arg, const char* short_name, const char* long_name) {
    return (
      (std::string(short_name).compare(arg) == 0)
      || (std::string(long_name).compare(arg) == 0)
    );
  }

  public:
    double x_position;
    double y_position;
    double z_position;

    double axis_x_direction;
    double axis_y_direction;
    double axis_z_direction;

    double rotate_angle;

    std::string input_path;
    std::string output_path;

    Args() noexcept = default;

    Args(int argc, char** argv) {
      ParseFlags parse_flags = ParseFlags();
      for (int argnum = 1 ; argnum < argc ; ++argnum) {
        const char* argn = argv[argnum];
        if (is_flag(argn, "-h", "--help")) {
          throw 0;
        } else if (is_flag(argn, "-i", "--input-path") && (!parse_flags.input_path.done())) {
          parse_flags.input_path.parsing = true;
        } else if (parse_flags.input_path.parsing) {
          input_path = argn;
          parse_flags.input_path.completed();
        } else if (is_flag(argn, "-o", "--output-path") && (!parse_flags.output_path.done())) {
          parse_flags.output_path.parsing = true;
        } else if (parse_flags.output_path.parsing) {
          output_path = argn;
          parse_flags.output_path.completed();
        } else if (is_flag(argn, "-x", "--x-position") && (!parse_flags.x_position.done())) {
          parse_flags.x_position.parsing = true;
        } else if (parse_flags.x_position.parsing) {
          try {
            x_position = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid position value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.x_position.completed();
        } else if (is_flag(argn, "-y", "--y-position") && (!parse_flags.y_position.done())) {
          parse_flags.y_position.parsing = true;
        } else if (parse_flags.y_position.parsing) {
          try {
            y_position = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid position value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.y_position.completed();
        } else if (is_flag(argn, "-z", "--z-position") && (!parse_flags.z_position.done())) {
          parse_flags.z_position.parsing = true;
        } else if (parse_flags.z_position.parsing) {
          try {
            z_position = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid position value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.z_position.completed();
        } else if (is_flag(argn, "-u", "--axis-x-direction") && (!parse_flags.axis_x_direction.done())) {
          parse_flags.axis_x_direction.parsing = true;
        } else if (parse_flags.axis_x_direction.parsing) {
          try {
            axis_x_direction = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid direction value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.axis_x_direction.completed();
        } else if (is_flag(argn, "-v", "--axis-y-direction") && (!parse_flags.axis_y_direction.done())) {
          parse_flags.axis_y_direction.parsing = true;
        } else if (parse_flags.axis_y_direction.parsing) {
          try {
            axis_y_direction = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid direction value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.axis_y_direction.completed();
        } else if (is_flag(argn, "-w", "--axis-z-direction") && (!parse_flags.axis_z_direction.done())) {
          parse_flags.axis_z_direction.parsing = true;
        } else if (parse_flags.axis_z_direction.parsing) {
          try {
            axis_z_direction = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid direction value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.axis_z_direction.completed();
        } else if (is_flag(argn, "-r", "--rotate-by") && (!parse_flags.rotate_angle.done())) {
          parse_flags.rotate_angle.parsing = true;
        } else if (parse_flags.rotate_angle.parsing) {
          try {
            rotate_angle = std::stod(argn);
          } catch (...) {
            std::cerr << "Invalid angle value: " << argn << std::endl;
            throw 0;
          }
          parse_flags.rotate_angle.completed();
        } else {
          std::cerr << "Unrecognized argument: " << argn << std::endl;
          throw 0;
        }
      }
      if (!parse_flags.x_position.parsed) {
        x_position = 0.0;
      }
      if (!parse_flags.y_position.parsed) {
        y_position = 0.0;
      }
      if (!parse_flags.z_position.parsed) {
        z_position = 0.0;
      }
      if (
        (!parse_flags.axis_x_direction.parsed)
        && (!parse_flags.axis_y_direction.parsed)
        && (!parse_flags.axis_z_direction.parsed)
      ) {
        std::cerr << "Missing at least one required axis direction argument!"
                  << std::endl;
        throw 0;
      } else {
        if (!parse_flags.axis_x_direction.parsed) {
          axis_x_direction = 0.0;
        }
        if (!parse_flags.axis_y_direction.parsed) {
          axis_y_direction = 0.0;
        }
        if (!parse_flags.axis_z_direction.parsed) {
          axis_z_direction = 0.0;
        }
      }
      if (!parse_flags.rotate_angle.parsed) {
        std::cerr << "Missing required rotation angle argument!" << std::endl;
        throw 0;
      }
      if (!parse_flags.input_path.parsed) {
        std::cerr << "No input filepath specified!" << std::endl;
        throw 0;
      }
      if (!parse_flags.output_path.parsed) {
        std::cerr << "No output filepath specified!" << std::endl;
        throw 0;
      }
    }
};

std::ostream& operator << (std::ostream& os, Args a) {
  os << "ncrotate:\n"
     << "\tRotates a G-Code program by a given angle around a specified direction and position.\n\n"
     << "Usage:\n"
     << "\tncrotate -i [input_path] -o [output_path] -x [axis_x_position] -y [axis_y_position] -z [axis_z_position] -u [axis_x_direction] -v [axis_y_direction] -w [axis_z_direction] -r [rotation_angle]\n\n"
     << "Arguments:\n"
     << "\t-i, --input-path           [REQUIRED]\n"
     << "\t\tSpecifies the filepath to the source program.\n"
     << "\t-o, --output-path          [REQUIRED]\n"
     << "\t\tSpecifies the filepath to write the output program to.\n"
     << "\t-r, --rotate-by            [REQUIRED]\n"
     << "\t\tSpecifies the angle to rotate by, in degrees.\n"
     << "\t-u, --axis-x-direction\n"
     << "\t\tSpecifies the x-component of the axis direction. At least one u, v,\n"
     << "\t\tor w argument is required. Defaults to 0.\n"
     << "\t-v, --axis-y-direction\n"
     << "\t\tSpecifies the y-component of the axis direction. At least one u, v,\n"
     << "\t\tor w argument is required. Defaults to 0.\n"
     << "\t-w, --axis-z-direction\n"
     << "\t\tSpecifies the z-component of the axis direction. At least one u, v,\n"
     << "\t\tor w argument is required. Defaults to 0.\n"
     << "\t-x, --x-position\n"
     << "\t\tSpecifies the x-position of the axis origin. Defaults to 0.\n"
     << "\t-y, --y-position\n"
     << "\t\tSpecifies the y-position of the axis origin. Defaults to 0.\n"
     << "\t-z, --z-position\n"
     << "\t\tSpecifies the z-position of the axis origin. Defaults to 0.\n"
     << "\t-h, --help\n"
     << "\t\tPrints this message.\n"
     << std::endl;
  return  os;
}

int main(int argc, char** argv) {
  Args args;
  try {
    args = Args(argc, argv);
  } catch (...) {
    std::cout << args;
    return 0; 
  }
  std::cout << "-- Parsing input file: '" << args.input_path << "'\n";
  nc::Program input_program;
  try {
    input_program = nc::read_program(args.input_path);
  } catch (const std::exception& e) {
    std::cerr << "-- Failed to read file: " << e.what() << std::endl;
    return 1;
  }
  std::cout << "-- File read: '" << args.input_path << "' (" << input_program.size() << " lines)\n";
  if (input_program.empty()) {
    std::cout << "-- No program contents! Exiting...\n";
    return 0;
  }
  nc::Program output_program;
  output_program.reserve(input_program.size());
  nc::MachineState machine_state;
  machine_state.disable_warnings();
  Vec3 axis(args.axis_x_direction, args.axis_y_direction, args.axis_z_direction);
  axis = axis.normalized();
  const Vec3 axis_origin(args.x_position, args.y_position, args.z_position);
  const double theta = (args.rotate_angle * 3.141592653589793 / 180.);
  std::cout << "-- Processing rotation...\n";
  for (const nc::Block& input_block : input_program) {
    output_program.push_back(process_block(machine_state, input_block, axis_origin, axis, theta));
  }
  std::cout << "-- Processing complete! Writing to file...\n";
  if (!nc::write_program(args.output_path, output_program)) {
    std::cerr << "Failed to write file: '" << args.output_path << "'!\n";
    return 1;
  }
  std::cout << "-- Wrote file: '" << args.output_path << "' (" << output_program.size() << " lines)\n";

  return 0;
}