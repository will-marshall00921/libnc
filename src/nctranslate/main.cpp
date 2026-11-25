// libnc -- src\nctranslate\main.cpp
// Author: Will Marshall
// Created: 11/24/2026, 5:44:21 PM

#include <nc/machine_state.hpp>
#include <nc/utility.hpp>
#include <iostream>
#include <string>

struct Args {
  double x_offset;
  double y_offset;
  double z_offset;
  std::string input_path;
  std::string output_path;

  Args() = default;
  
  Args(int argc, char** argv) {
    bool parsing_x = false;
    bool parsed_x = false;
    bool parsing_y = false;
    bool parsed_y = false;
    bool parsing_z = false;
    bool parsed_z = false;
    bool parsing_input_path = false;
    bool parsing_output_path = false;
    for (int arg_num = 1 ; arg_num < argc ; ++arg_num) {
      if ((std::string("-h").compare(argv[arg_num]) == 0) || (std::string("--help").compare(argv[arg_num]) == 0)) {
        throw 0;
      } else if ((std::string("-x").compare(argv[arg_num]) == 0) && (!parsing_x) && (!parsed_x)) {
        parsing_x = true;
      } else if (parsing_x) {
        try {
          x_offset = std::stod(std::string(argv[arg_num]));
        } catch (...) {
          throw 0;
        }
        parsing_x = false;
        parsed_x = true;
      } else if ((std::string("-y").compare(argv[arg_num]) == 0) && (!parsing_y) && (!parsed_y)) {
        parsing_y = true;
      } else if (parsing_y) {
        try {
          y_offset = std::stod(std::string(argv[arg_num]));
        } catch (...) {
          throw 0;
        }
        parsing_y = false;
        parsed_y = true;
      } else if ((std::string("-z").compare(argv[arg_num]) == 0) && (!parsing_z) && (!parsed_z)) {
        parsing_z = true;
      } else if (parsing_z) {
        try {
          z_offset = std::stod(std::string(argv[arg_num]));
        } catch (...) {
          throw 0;
        }
        parsing_z = false;
        parsed_z = true;
      } else if (
        (std::string("-i").compare(argv[arg_num]) == 0)
          || (std::string("--input-path").compare(argv[arg_num]) == 0)
      ) {
        if (!input_path.empty()) { throw 0; }
        parsing_input_path = true;
      } else if (parsing_input_path) {
        input_path = argv[arg_num];
        parsing_input_path = false;
      } else if (
        (std::string("-o").compare(argv[arg_num]) == 0)
          || (std::string("--output-path").compare(argv[arg_num]) == 0)
      ) {
        if (!output_path.empty()) { throw 0; }
        parsing_output_path = true;
      } else if (parsing_output_path) {
        output_path = argv[arg_num];
        parsing_output_path = false;
      } else { throw 0; }
    }
    if (
      input_path.empty()
      || output_path.empty()
      || (!(parsed_x || parsed_y || parsed_z))
    ) { throw 0; }
  }
};

int main(int argc, char** argv) {
  Args args;
  try {
    args = Args(argc, argv);
  } catch (...) {
    std::cout << "nctranslate:\n"
              << "\tTranslates absolute positions in a program by offset (x,y,z).\n\n"
              << "Usage:\n"
              << "\tnctranslate -i [input_path] -o [output_path] -x [x_offset] -y [y_offset] -z [z_offset]\n\n"
              << "Arguments:\n"
              << "\t-i, --input-path\t[REQUIRED]\n"
              << "\t\tFile path containing the source GCode.\n"
              << "\t-o, --output-path\t[REQUIRED]\n"
              << "\t\tFile path to write the output GCode to.\n"
              << "\t-x\n"
              << "\t\tX offset in file units to translate by. Default is 0.\n"
              << "\t-y\n"
              << "\t\tY offset in file units to translate by. Default is 0.\n"
              << "\t-z\n"
              << "\t\tZ offset in file units to translate by. Default is 0.\n"
              << "\t-h, --help\n"
              << "\t\tPrints this message.\n";
    return 0;
  }

  nc::Program input_program;
  try {
    input_program = nc::read_program(args.input_path);
  } catch (const std::exception& e) {
    std::cerr << "Failed to read file '" << args.input_path << "': " << e.what()
              << std::endl;
    return 1;
  }
  std::cout << "-- Read file: '" << args.input_path << "' (" << input_program.size() << " lines)\n";
  if (input_program.empty()) {
    std::cout << "-- Nothing to translate! Exiting...\n";
    return 0;
  }
  std::cout << "-- Starting translation...\n";
  nc::Program output_program;
  output_program.reserve(input_program.size());
  nc::MachineState machine_state;
  machine_state.disable_warnings();
  auto process_block = [](nc::Block b, double dx, double dy, double dz) {
    nc::ParamMap& block_params = b.params();
    auto param_it = block_params.find(nc::Param::X);
    if (param_it != block_params.end()) {
      param_it->second += dx;
    } else {
      block_params.insert_or_assign(nc::Param::X, dx);
    }
    param_it = block_params.find(nc::Param::Y);
    if (param_it != block_params.end()) {
      param_it->second += dy;
    } else {
      block_params.insert_or_assign(nc::Param::Y, dy);
    }
    param_it = block_params.find(nc::Param::Z);
    if (param_it != block_params.end()) {
      param_it->second += dz;
    } else {
      block_params.insert_or_assign(nc::Param::Z, dz);
    }
    return b;
  };
  for (const nc::Block& input_block : input_program) {
    machine_state << input_block;
    if (machine_state.position_mode() == nc::MachineState::Relative) {
      output_program.push_back(input_block);
      continue;
    }
    switch (input_block.code().type()) {
      case nc::Code::G0:
      case nc::Code::G1:
      case nc::Code::G2:
      case nc::Code::G3:
        output_program.push_back(process_block(input_block, args.x_offset, args.y_offset, args.z_offset));
        break;
      default:
        output_program.push_back(input_block);
        break;
    }
  }
  std::cout << "-- Translation complete! Saving to file...\n";

  if (!nc::write_program(args.output_path, output_program)) {
    std::cerr << "Failed to write output file '" << args.output_path << "'!"
              << std::endl;
    return 1;
  }
  std::cout << "-- Wrote output file: '" << args.output_path << "' (" << output_program.size() << " lines)!"
            << std::endl;
  return 0;
}