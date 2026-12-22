// libnc -- src\api\mirror_utils.hpp
// Author: Will Marshall
// Created: 12/21/2026, 8:20:01 PM

#ifndef LIBNC_MIRROR_UTILS_HPP
#define LIBNC_MIRROR_UTILS_HPP

#include "vector_utils.hpp"
#include <nc/machine_state.hpp>
#include <nc/param.hpp>

namespace nc::_::mirror {
  Vec3 mirror_vec(const Vec3& p, const Vec3& p0, const Vec3& nhat) {
    const double twod = (2 * (p - p0).dot(nhat));
    return (p - (nhat * twod));
  }

  void process_xyz_abs(const nc::MachineState& state, nc::ParamMap& params, const Vec3& p0, const Vec3& nhat) {
    Vec3 xyz = get_xyz(params, state);
    xyz = mirror_vec(xyz, p0, nhat);
    params.insert_or_assign(nc::Param::X, xyz.x());
    params.insert_or_assign(nc::Param::Y, xyz.y());
    params.insert_or_assign(nc::Param::Z, xyz.z());
  }

  void process_xyz_rel(const nc::MachineState& state, nc::ParamMap& params, const Vec3& nhat) {
    Vec3 xyz = get_xyz(params, state);
    const Vec3 o(0., 0., 0.);
    xyz = mirror_vec(xyz, o, nhat);
    params.insert_or_assign(nc::Param::X, xyz.x());
    params.insert_or_assign(nc::Param::Y, xyz.y());
    params.insert_or_assign(nc::Param::Z, xyz.z());
  }

  void process_xyz(const nc::MachineState& state, nc::ParamMap& params, const Vec3& p0, const Vec3& nhat) {
    const nc::MachineState::PositionMode& position_mode = state.position_mode();
    if (position_mode == nc::MachineState::Absolute) {
      process_xyz_abs(state, params, p0, nhat);
    } else {
      process_xyz_rel(state, params, nhat);
    }
  }

  void process_ijk(nc::ParamMap& params, const Vec3& nhat) {
    Vec3 ijk = get_ijk(params);
    const Vec3 o(0., 0., 0.);
    ijk = mirror_vec(ijk, o, nhat);
    params.insert_or_assign(nc::Param::I, ijk.x());
    params.insert_or_assign(nc::Param::J, ijk.y());
    params.insert_or_assign(nc::Param::K, ijk.z());
  }

  nc::Block& process_block(nc::MachineState& state, nc::Block& b, const Vec3& p0, const Vec3& nhat) {
    state << b;
    const nc::MachineState::PositionMode current_pm = state.position_mode();
    if (b.is_g53()) {
      return b;
    }
    switch (b.code().type()) {
      case nc::Code::G0:
      case nc::Code::G1:
        process_xyz(state, b.params(), p0, nhat);
        return b;
      case nc::Code::G2:
      case nc::Code::G3:
        process_xyz(state, b.params(), p0, nhat);
        process_ijk(b.params(), nhat);
        return b;
      default:
        return b;
    }
  }
}

#endif // LIBNC_MIRROR_UTILS_HPP