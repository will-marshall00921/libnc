// libnc -- src\api\rotation_utils.hpp
// Author: Will Marshall
// Created: 12/21/2026, 6:18:00 PM

#ifndef LIBNC_ROTATION_UTILS_HPP
#define LIBNC_ROTATION_UTILS_HPP

#include <nc/block.hpp>
#include <nc/machine_state.hpp>
#include <cmath>

#include "vector_utils.hpp"

namespace nc::_::rotation {

  Vec3 rotate_vec(const Vec3& r, const Vec3& a, double theta) {
    const double c = std::cos(theta);
    const double s = std::sin(theta);

    const Vec3 v1 = (r * c);
    const Vec3 v2 = (a.cross(r) * s);
    const Vec3 v3 = (a * r.dot(a) * (1 - c));

    return (v1 + v2 + v3);
  }

  void process_xyz_abs(const nc::MachineState& state, nc::ParamMap& params, const Vec3& o, const Vec3& a, double theta) {
    Vec3 xyz = get_xyz(params, state);
    xyz -= o;
    Vec3 rotated_xyz = rotate_vec(xyz, a, theta);
    rotated_xyz += o;
    params.insert_or_assign(nc::Param::X, rotated_xyz.x());
    params.insert_or_assign(nc::Param::Y, rotated_xyz.y());
    params.insert_or_assign(nc::Param::Z, rotated_xyz.z());
  }

  void process_xyz_rel(const nc::MachineState& state, nc::ParamMap& params, const Vec3& a, double theta) {
    const Vec3 xyz = get_xyz(params, state);
    const Vec3 rotated_xyz = rotate_vec(xyz, a, theta);
    params.insert_or_assign(nc::Param::X, rotated_xyz.x());
    params.insert_or_assign(nc::Param::Y, rotated_xyz.y());
    params.insert_or_assign(nc::Param::Z, rotated_xyz.z());
  }

  void process_ijk(nc::ParamMap& params, const Vec3& a, double theta) {
    const Vec3 ijk = get_ijk(params);
    const Vec3 rotated_ijk = rotate_vec(ijk, a, theta);
    params.insert_or_assign(nc::Param::I, rotated_ijk.x());
    params.insert_or_assign(nc::Param::J, rotated_ijk.y());
    params.insert_or_assign(nc::Param::K, rotated_ijk.z());
  }

  void process_xyz(const nc::MachineState& state, nc::ParamMap& params, const Vec3& o, const Vec3& a, double theta) {
    const nc::MachineState::PositionMode& position_mode = state.position_mode();
    if (position_mode == nc::MachineState::Absolute) {
      process_xyz_abs(state, params, o, a, theta);
    } else {
      process_xyz_rel(state, params, a, theta);
    }
  }

  nc::Block& process_block(nc::MachineState& state, nc::Block& b, const Vec3& o, const Vec3& a, double theta) {
    state << b;
    const nc::MachineState::PositionMode current_pm = state.position_mode();
    if (b.is_g53()) {
      return b;
    }
    switch (b.code().type()) {
      case nc::Code::G0:
      case nc::Code::G1:
        process_xyz(state, b.params(), o, a, theta);
        return b;
      case nc::Code::G2:
      case nc::Code::G3:
        process_xyz(state, b.params(), o, a, theta);
        process_ijk(b.params(), a, theta);
        return b;
      default:
        return b;
    }
  }
}

#endif // LIBNC_ROTATION_UTILS_HPP