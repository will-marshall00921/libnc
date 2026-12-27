// libnc -- src\ncmirror\main.cpp
// Author: Will Marshall
// Created: 12/26/2026, 7:58:24 PM

#include <nc/utility.hpp>
#include "args.hpp"

#include <iostream>

int main(int argc, char** argv) {
  Args args;
  try {
    args = Args(argc, argv);
  } catch (...) {
    std::cerr << args << std::endl;
    return 1;
  }
  nc::Program program;
  std::cout << "-- Loading program: '" << args.input_path << "'..." << std::endl;
  try {
    program = nc::read_program(args.input_path);
  } catch (const std::exception& e) {
    std::cerr << "ERROR -- Failed to read file '" << args.input_path << "': " << e.what() << std::endl;
    return 1;
  }
  std::cout << "-- Program file '" << args.input_path << "' loaded successfully!\n"
            << "-- Starting mirror..." << std::endl;
  std::cout << "-- Reference position: (" << args.reference_x_position << ", "
                                          << args.reference_y_position << ", "
                                          << args.reference_z_position << ")\n"
            << "-- Mirror plane normal: (" << args.normal_x_component << ", "
                                           << args.normal_y_component << ", "
                                           << args.normal_z_component << ")"
            << std::endl;
  try {
    program = nc::mirror_program(
      program,
      args.normal_x_component, args.normal_y_component, args.normal_z_component,
      args.reference_x_position, args.reference_y_position, args.reference_z_position
    );
  } catch (const std::exception& e) {
    std::cerr << "ERROR -- Mirror operation failed: " << e.what() << std::endl;
    return 1;
  }
  std::cout << "-- Mirror operation completed successfully!\n"
            << "-- Saving mirrored program to file: '" << args.output_path << "'"
            << std::endl;
  if (!nc::write_program(args.output_path, program)) {
    std::cerr << "ERROR -- Failed to save file: '" << args.output_path << "'!"
              << std::endl;
    return 1;
  }
  std::cout << "-- Mirrored program saved to file: '" << args.output_path << "'!"
            << std::endl;
  return 0;
}