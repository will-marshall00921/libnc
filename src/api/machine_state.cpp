// libnc -- src\api\machine_state.cpp
// Author: Will Marshall
// Created: 11/24/2026, 4:27:06 PM

#include <nc/machine_state.hpp>
#include <cmath>
#include <iostream>
#include <climits>
#include <stdexcept>

#define MM_PER_INCH 25.4
#define INCH_PER_MM 0.03937007874
#define TAU 6.283185307179586

nc::MachineState::MachineState() noexcept
  : m_position { 0., 0., 0. }
  , m_feed_rate { 0. }
  , m_spindle_speed { 0. }
  , m_spindle_status { nc::MachineState::SPINDLE_DISABLED }
  , m_units_mode { nc::MachineState::Millimeters }
  , m_position_mode { nc::MachineState::Absolute } 
  , m_arc_mode { nc::MachineState::XY } 
  , m_warn_mode { false } 
  , m_estimated_spindle_time { 0.0 } {}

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

  static auto estimate_linear_time = [this](const nc::Block& b) {
    const nc::ParamMap& block_params = b.params();
    double dx, dy, dz;
    auto param_it = block_params.find(nc::Param::X);
    const bool is_absolute_position = (m_position_mode == Absolute);
    if (param_it == block_params.end()) {
      dx = 0.0;
    } else { 
      dx = (is_absolute_position)
        ? (param_it->second - m_position[0])
        : (param_it->second); 
    }
    param_it = block_params.find(nc::Param::Y);
    if (param_it == block_params.end()) {
      dy = 0.0;
    } else { 
      dy = (is_absolute_position)
        ? (param_it->second - m_position[1])
        : (param_it->second); 
    }
    param_it = block_params.find(nc::Param::Z);
    if (param_it == block_params.end()) {
      dz = 0.0;
    } else { 
      dz = (is_absolute_position)
        ? (param_it->second - m_position[2])
        : (param_it->second); 
    }
    const double travel_speed_mmpm = (m_units_mode == Millimeters) 
      ? (m_feed_rate)
      : (m_feed_rate * MM_PER_INCH);
    if (travel_speed_mmpm < 1.0) { return 0.0; }
    const double distance = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    return (60. * distance / travel_speed_mmpm);
  };

  static auto estimate_arc_time = [this](const nc::Block& b, bool ccw = true) {
    const nc::ParamMap& block_params = b.params();
    double end_position[3];
    double arc_center_offset[3];
    const bool is_absolute_position = (m_position_mode == Absolute);
    const double travel_speed_mmpm = (m_units_mode == Millimeters) 
      ? (m_feed_rate)
      : (m_feed_rate * MM_PER_INCH);
    if (travel_speed_mmpm < 1.0) { return 0.0; }
    auto param_it = block_params.find(nc::Param::X);
    if (param_it == block_params.end()) {
      end_position[0] = m_position[0];
    } else {
      end_position[0] = (is_absolute_position) 
        ? (param_it->second) 
        : (m_position[0] + param_it->second);
    }
    param_it = block_params.find(nc::Param::Y);
    if (param_it == block_params.end()) {
      end_position[1] = m_position[1];
    } else {
      end_position[1] = (is_absolute_position) 
        ? (param_it->second) 
        : (m_position[1] + param_it->second);
    }
    param_it = block_params.find(nc::Param::Z);
    if (param_it == block_params.end()) {
      end_position[2] = m_position[2];
    } else {
      end_position[2] = (is_absolute_position) 
        ? (param_it->second) 
        : (m_position[2] + param_it->second);
    }
    param_it = block_params.find(nc::Param::I);
    if (param_it == block_params.end()) {
      arc_center_offset[0] = 0.0;
    } else {
      arc_center_offset[0] = param_it->second;
    }
    param_it = block_params.find(nc::Param::J);
    if (param_it == block_params.end()) {
      arc_center_offset[1] = 0.0;
    } else {
      arc_center_offset[1] = param_it->second;
    }
    param_it = block_params.find(nc::Param::K);
    if (param_it == block_params.end()) {
      arc_center_offset[2] = 0.0;
    } else {
      arc_center_offset[2] = param_it->second;
    }
    double start_position[3] = { m_position[0], m_position[1], m_position[2] };
    if (m_units_mode == Inches) {
      start_position[0] *= MM_PER_INCH;
      start_position[1] *= MM_PER_INCH;
      start_position[2] *= MM_PER_INCH;
      end_position[0] *= MM_PER_INCH;
      end_position[1] *= MM_PER_INCH;
      end_position[2] *= MM_PER_INCH;
      arc_center_offset[0] *= MM_PER_INCH;
      arc_center_offset[1] *= MM_PER_INCH;
      arc_center_offset[2] *= MM_PER_INCH;
    }
    double in_plane_start_position[2];
    double in_plane_end_position[2];
    double in_plane_arc_center_offset[2];
    double in_plane_arc_center_position[2];
    if (m_arc_mode == XY) {
      in_plane_start_position[0] = m_position[0];
      in_plane_start_position[1] = m_position[1];
      in_plane_end_position[0] = end_position[0];
      in_plane_end_position[1] = end_position[1];
      in_plane_arc_center_offset[0] = arc_center_offset[0];
      in_plane_arc_center_offset[1] = arc_center_offset[1];
      in_plane_arc_center_position[0] = (m_position[0] + arc_center_offset[0]);
      in_plane_arc_center_position[1] = (m_position[1] + arc_center_offset[1]);
    } else if (m_arc_mode == XZ) {
      in_plane_start_position[0] = m_position[2];
      in_plane_start_position[1] = m_position[0];
      in_plane_end_position[0] = end_position[2];
      in_plane_end_position[1] = end_position[0];
      in_plane_arc_center_offset[0] = arc_center_offset[2];
      in_plane_arc_center_offset[1] = arc_center_offset[0];
      in_plane_arc_center_position[0] = (m_position[2] + arc_center_offset[2]);
      in_plane_arc_center_position[1] = (m_position[0] + arc_center_offset[0]);
    } else {
      in_plane_start_position[0] = m_position[1];
      in_plane_start_position[1] = m_position[2];
      in_plane_end_position[0] = end_position[1];
      in_plane_end_position[1] = end_position[2];
      in_plane_arc_center_offset[0] = arc_center_offset[1];
      in_plane_arc_center_offset[1] = arc_center_offset[2];
      in_plane_arc_center_position[0] = (m_position[1] + arc_center_offset[1]);
      in_plane_arc_center_position[1] = (m_position[2] + arc_center_offset[2]);
    }
    const double in_plane_end_center_offset[2] = {
      in_plane_end_position[0] - in_plane_arc_center_position[0],
      in_plane_end_position[1] - in_plane_arc_center_position[1]
    };
    const double radii[2] = {
      std::sqrt((in_plane_arc_center_offset[0]*in_plane_arc_center_offset[0]) + (in_plane_arc_center_offset[1]*in_plane_arc_center_offset[1])),
      std::sqrt((in_plane_end_center_offset[0]*in_plane_end_center_offset[0]) + (in_plane_end_center_offset[1]*in_plane_end_center_offset[1]))
    };
    const double abs_radii_difference = std::abs(radii[0] - radii[1]);
    // MAGIC: GRBL rejects blocks where the radius differs by 0.5 mm or when the difference is both greater than 0.005 mm and the difference is more than 0.1% of the target radius
    if ((abs_radii_difference > 0.5) || ((abs_radii_difference > 0.005) && ((abs_radii_difference / radii[0]) > 0.001))) {
      return 0.0;
    }
    double arc_angle_rad;
    if (
      (in_plane_start_position[0] == in_plane_end_position[0])
      && (in_plane_start_position[1] == in_plane_end_position[1])
    ) {
      arc_angle_rad = TAU;
    } else {
      arc_angle_rad = std::atan2(
        in_plane_end_position[1] - in_plane_start_position[1],
        in_plane_end_position[0] - in_plane_start_position[0]
      );
      if ((!ccw) && (arc_angle_rad > 0.0)) {
        arc_angle_rad -= TAU;
        arc_angle_rad *= -1.;
      } else if (arc_angle_rad < 0.0) { arc_angle_rad += TAU; }
    }
    return (60. * (radii[0] * arc_angle_rad) / travel_speed_mmpm);
  };
  
  if (block.is_g53()) {
    if (m_warn_mode) { return (*this); }
    std::cerr << "[nc::MachineState::operator <<][WARNING]: Cannot track tool position across G53 commands..."
              << std::endl;
    return (*this);
  }
  if (block.is_g21() && (m_units_mode != Millimeters)) {
    m_units_mode = Millimeters;
    m_feed_rate *= MM_PER_INCH;
    m_spindle_speed *= MM_PER_INCH;
    m_position[0] *= MM_PER_INCH;
    m_position[1] *= MM_PER_INCH;
    m_position[2] *= MM_PER_INCH;
  } else if (block.is_g20() && (m_units_mode != Inches)) {
    m_units_mode = Inches;
    m_feed_rate *= INCH_PER_MM;
    m_spindle_speed *= INCH_PER_MM;
    m_position[0] *= INCH_PER_MM;
    m_position[1] *= INCH_PER_MM;
    m_position[2] *= INCH_PER_MM;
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

  int block_time = 0;
  switch (block.code().type()) {
    case nc::Code::G0:
      op_g0(block);
      break;
    case nc::Code::G1:
      block_time = estimate_linear_time(block);
      op_g0(block);
      if (m_spindle_status != SPINDLE_DISABLED) {
        m_estimated_spindle_time += block_time;
      }
      break;
    case nc::Code::G2:
      block_time = estimate_arc_time(block, false);
      op_g0(block);
      if (m_spindle_status != SPINDLE_DISABLED) {
        m_estimated_spindle_time += block_time;
      }
      break;
    case nc::Code::G3:
      block_time = estimate_arc_time(block, true);
      op_g0(block);
      if (m_spindle_status != SPINDLE_DISABLED) {
        m_estimated_spindle_time += block_time;
      }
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

  const nc::ParamMap& block_params = block.params();
  for (const auto& param : block_params) {
    const nc::Param& param_code = param.first;
    const double& param_value = param.second;
    if (param_code == nc::Param::F) {
      m_feed_rate = param_value;
    } else if (param_code == nc::Param::S) {
      m_spindle_speed = param_value;
    }
  }

  return (*this);
}

int nc::MachineState::estimated_spindle_time() const {
  if ((m_estimated_spindle_time > static_cast<double>(INT_MAX)) || (m_estimated_spindle_time < static_cast<double>(INT_MIN))) {
    throw std::overflow_error(
      std::string("Spindle time ").append(std::to_string(m_estimated_spindle_time))
        .append(" is not representable as an integer!")
    );
  }
  return static_cast<int>(m_estimated_spindle_time);
}