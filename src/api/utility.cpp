// libnc -- src\api\utility.cpp
// Author: Will Marshall
// Created: 11/22/2026, 4:18:03 PM

#include <nc/utility.hpp>
#include <nc/machine_state.hpp>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <cmath>

#include "vector_utils.hpp"
#include "rotation_utils.hpp"
#include "mirror_utils.hpp"

bool is_blank_line(const std::string& s) {
  const std::string ignored_chars = " \f\n\r\t\v";
  auto first_checked_pos = s.find_first_not_of(ignored_chars);
  if (first_checked_pos == std::string::npos) {
    return true;
  }
  return false;
}

nc::Program nc::read_program(const std::string& fpath) {
  std::ifstream file(fpath, std::ios_base::in);
  if (!file.is_open()) {
    throw std::runtime_error(std::string("Failed to open file: ").append(fpath));
  }

  nc::Program program;
  std::string line_read;
  int line_number = 1;
  while (std::getline(file, line_read)) {
    if (is_blank_line(line_read)) {
      ++line_number;
      continue;
    }
    try {
      nc::Block block_parsed = nc::Block::parse(line_read);
      program.push_back(block_parsed);
    } catch (const std::exception& e) {
      std::stringstream err_msg;
      err_msg << "Encountered parsing error on line:\n"
              << "[" << line_number << "] | " << line_read << "\n"
              << "\t->" << e.what();
      throw std::runtime_error(err_msg.str());
    }
    ++line_number;
  }

  return program;
}

bool nc::write_program(const std::string& fpath, const Program& prog) noexcept {
  std::ofstream file(fpath, std::ios_base::out);
  if (!file.is_open()) {
    return false;
  }

  for (const nc::Block& block : prog) {
    const std::string block_modal_commands = block.modal_str();
    const std::string block_command = block.as_str();
    if (!block_modal_commands.empty()) {
      file << block_modal_commands << ((block_command.empty()) ? ("\n") : (" "));
    }
    if (!block_command.empty()) { file << block.as_str() << "\n"; }
  }

  return true;
}

nc::Program nc::translate_program(nc::Program prog, double dx, double dy, double dz) noexcept {
  nc::MachineState machine_state;
  machine_state.disable_warnings();
  static auto process_block = [](nc::Block b, double x0, double y0, double z0, double dx, double dy, double dz) {
    nc::ParamMap& block_params = b.params();
    auto param_it = block_params.find(nc::Param::X);
    if (param_it != block_params.end()) {
      param_it->second += dx;
    } else if (std::abs(dx) > 1e-9) {
      block_params.insert_or_assign(nc::Param::X, x0 + dx);
    }
    param_it = block_params.find(nc::Param::Y);
    if (param_it != block_params.end()) {
      param_it->second += dy;
    } else if (std::abs(dy) > 1e-9) {
      block_params.insert_or_assign(nc::Param::Y, y0 + dy);
    }
    param_it = block_params.find(nc::Param::Z);
    if (param_it != block_params.end()) {
      param_it->second += dz;
    } else if ((std::abs(dz) > 1e-9)) {
      block_params.insert_or_assign(nc::Param::Z, z0 + dz);
    }
    return b;
  };
  double x0, y0, z0;
  for (nc::Block& block : prog) {
    x0 = machine_state.x();
    y0 = machine_state.y();
    z0 = machine_state.z();
    machine_state << block;
    if (machine_state.position_mode() == nc::MachineState::Relative) {
      continue;
    }
    switch (block.code().type()) {
      case nc::Code::G0:
      case nc::Code::G1:
      case nc::Code::G2:
      case nc::Code::G3:
        if (!block.is_g53()) { block = process_block(block, x0, y0, z0, dx, dy, dz); }
        break;
      default:
        break;
    }
  }
  return prog;
}

nc::Program nc::rotate_program(
  nc::Program prog,
  double theta,
  double x0, double y0, double z0,
  double u, double v, double w
) {
  using namespace nc::_::rotation;
  nc::_::Vec3 axis(u, v, w);
  const double given_axis_length = axis.norm();
  if (given_axis_length < 1e-6) {
    throw std::invalid_argument(
      std::string("Given axis must have a practically non-zero length, given length: ")
        .append(std::to_string(given_axis_length))
    );
  }
  axis /= given_axis_length;
  const nc::_::Vec3 axis_origin(x0, y0, z0);
  nc::MachineState machine_state;
  machine_state.disable_warnings();
  theta *= (3.141592653589793 / 180.); // MAGIC: degrees to radians conversion
  for (nc::Block& block : prog) {
    process_block(
      machine_state,
      block,
      axis_origin,
      axis,
      theta
    );
  }
  return prog;
}

nc::Program nc::mirror_program(
  nc::Program prog,
  double nx, double ny, double nz,
  double x0, double y0, double z0
) {
  using namespace nc::_::mirror;
  nc::_::Vec3 n_vec(nx, ny, nz);
  const double given_normal_vec_length = n_vec.norm();
  if (given_normal_vec_length < 1e-6) {
    throw std::invalid_argument(
      std::string("Given axis must have a practically non-zero length, given length: ")
        .append(std::to_string(given_normal_vec_length))
    );
  }
  n_vec /= given_normal_vec_length;
  const nc::_::Vec3 p0(x0, y0, z0);
  nc::MachineState state;
  state.disable_warnings();
  for (nc::Block& b : prog) {
    process_block(state, b, p0, n_vec);
  }
  return prog;
}