// libnc -- src\api\machine_state.cpp
// Author: Will Marshall
// Created: 11/24/2026, 4:27:06 PM

#include <nc/machine_state.hpp>
#include <iostream>

nc::MachineState::MachineState() noexcept
  : m_position { 0., 0., 0. }
  , m_feed_rate { 0. }
  , m_spindle_speed { 0. }
  , m_spindle_status { nc::MachineState::SPINDLE_DISABLED }
  , m_units_mode { nc::MachineState::Millimeters }
  , m_position_mode { nc::MachineState::Absolute } 
  , m_arc_mode { nc::MachineState::XY } 
  , m_warn_mode { false } {}

nc::MachineState::MachineState(
  double _x, double _y, double _z,
  double _fr, double _ss,
  nc::MachineState::UnitsMode _um, nc::MachineState::PositionMode _pm
) noexcept
  : m_position { _x, _y, _z }
  , m_feed_rate { _fr }
  , m_spindle_speed { _ss }
  , m_spindle_status { nc::MachineState::SPINDLE_DISABLED }
  , m_units_mode { _um }
  , m_position_mode { _pm }
  , m_arc_mode { nc::MachineState::XY }
  , m_warn_mode { false }
  {}

double nc::MachineState::x(double _x) noexcept {
  const double old = m_position[0];
  m_position[0] = _x;
  return old;
}

double nc::MachineState::y(double _y) noexcept {
  const double old = m_position[1];
  m_position[1] = _y;
  return old;
}

double nc::MachineState::z(double _z) noexcept {
  const double old = m_position[2];
  m_position[2] = _z;
  return old;
}

double nc::MachineState::feed_rate(double _fr) noexcept {
  const double old = m_feed_rate;
  m_feed_rate = _fr;
  return old;
}

double nc::MachineState::spindle_speed(double _ss) noexcept {
  const double old = m_spindle_speed;
  m_spindle_speed = _ss;
  return old;
}

int nc::MachineState::spindle_status(int _status) noexcept {
  const int old = m_spindle_status;
  m_spindle_status = _status;
  return old;
}

nc::MachineState::UnitsMode nc::MachineState::units_mode(nc::MachineState::UnitsMode _um) noexcept {
  const nc::MachineState::UnitsMode old = m_units_mode;
  m_units_mode = _um;
  return old;
}

nc::MachineState::PositionMode nc::MachineState::position_mode(nc::MachineState::PositionMode _pm) noexcept {
  const nc::MachineState::PositionMode old = m_position_mode;
  m_position_mode = _pm;
  return old;
}

nc::MachineState::ArcMode nc::MachineState::arc_mode(nc::MachineState::ArcMode _am) noexcept {
  const nc::MachineState::ArcMode old = m_arc_mode;
  m_arc_mode = _am;
  return old;
}

nc::MachineState& nc::MachineState::operator << (const nc::Block& block) noexcept {
  static auto op_g0 = [this](const nc::Block& b) {
    const nc::ParamMap& block_params = b.params();
    auto param_it = block_params.find(nc::Param::X);
    if ((param_it == block_params.end()) && (m_position_mode == Absolute)) {
      m_position[0] = 0.;
    } else if (param_it != block_params.end()) {
      if (m_position_mode == Absolute) { m_position[0] = param_it->second; }
      else if (m_position_mode == Relative) { m_position[0] += param_it->second; }
    }
    param_it = block_params.find(nc::Param::Y);
    if ((param_it == block_params.end()) && (m_position_mode == Absolute)) {
      m_position[1] = 0.;
    } else if (param_it != block_params.end()) {
      if (m_position_mode == Absolute) { m_position[1] = param_it->second; }
      else if (m_position_mode == Relative) { m_position[1] += param_it->second; }
    }
    param_it = block_params.find(nc::Param::Z);
    if ((param_it == block_params.end()) && (m_position_mode == Absolute)) {
      m_position[2] = 0.;
    } else if (param_it != block_params.end()) {
      if (m_position_mode == Absolute) { m_position[2] = param_it->second; }
      else if (m_position_mode == Relative) { m_position[2] += param_it->second; }
    }
  };

  static auto op_g92 = [this](const nc::Block& b) {
    const nc::ParamMap& block_params = b.params();
    auto param_it = block_params.find(nc::Param::X);
    if (param_it != block_params.end()) {
      m_position[0] -= param_it->second;
    }
    param_it = block_params.find(nc::Param::Y);
    if (param_it != block_params.end()) {
      m_position[1] -= param_it->second;
    }
    param_it = block_params.find(nc::Param::Z);
    if (param_it != block_params.end()) {
      m_position[2] -= param_it->second;
    }
  };
  
  if (block.is_g53()) {
    if (m_warn_mode) { return (*this); }
    std::cerr << "[nc::MachineState::operator <<][WARNING]: Cannot track tool position across G53 commands..."
              << std::endl;
    return (*this);
  }
  if (block.is_g21() && (m_units_mode != Millimeters)) {
    m_units_mode = Millimeters;
  } else if (block.is_g20() && (m_units_mode != Inches)) {
    m_units_mode = Inches;
  }
  if (block.is_g90() && (m_position_mode != Absolute)) {
    m_position_mode = Absolute;
  } else if (block.is_g91() && (m_position_mode != Relative)) {
    m_position_mode = Relative;
  }
  if (block.is_g17() && (m_arc_mode != XY)) {
    m_arc_mode = XY;
  } else if (block.is_g18() && (m_arc_mode != XZ)) {
    m_arc_mode = XZ;
  } else if (block.is_g19() && (m_arc_mode != YZ)) {
    m_arc_mode = YZ;
  }

  switch (block.code().type()) {
    case nc::Code::G0:
    case nc::Code::G1:
    case nc::Code::G2:
      op_g0(block);
      break;
    case nc::Code::G92:
      op_g92(block);
      break;
    case nc::Code::M3:
      m_spindle_status = nc::MachineState::SPINDLE_CW;
      break;
    case nc::Code::M4:
      m_spindle_status = nc::MachineState::SPINDLE_CCW;
      break;
    case nc::Code::M5:
      m_spindle_status = nc::MachineState::SPINDLE_DISABLED;
      break;
    case nc::Code::G28:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: Cannot track position across a G28 command!"
                << std::endl;
      break;
    case nc::Code::G30:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: Cannot track position across a G30 command!"
                << std::endl;
      break;
    case nc::Code::G38P2:
    case nc::Code::G38P3:
    case nc::Code::G38P4:
    case nc::Code::G38P5:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: Cannot track position across a G38.X command!"
                << std::endl;
      break;
    case nc::Code::G55:
    case nc::Code::G56:
    case nc::Code::G57:
    case nc::Code::G58:
    case nc::Code::G59:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: Only G54 coordinate systems are supported for position tracking!"
                << std::endl;
      break;
    case nc::Code::G92P1:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: G92.1 commands break position tracking!"
                << std::endl;
      break;
    case nc::Code::G93:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: G93 is currently unsupported!"
                << std::endl;
      break;
    case nc::Code::M8:
    case nc::Code::M9:
      if (m_warn_mode) { break; }
      std::cerr << "[nc::MachineState::operator <<][WARNING]: M8 and M9 commands are currently unsupported!"
                << std::endl;
      break;
    case nc::Code::G28P1:
    case nc::Code::G40:
    case nc::Code::G43P1: 
    case nc::Code::G49:
    case nc::Code::G61:
    case nc::Code::G80:
    case nc::Code::M30:
    default: break;
  }

  return (*this);
}