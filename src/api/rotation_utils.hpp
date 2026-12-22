// libnc -- src\api\rotation_utils.hpp
// Author: Will Marshall
// Created: 12/21/2026, 6:18:00 PM

#ifndef LIBNC_ROTATION_UTILS_HPP
#define LIBNC_ROTATION_UTILS_HPP

#include <nc/block.hpp>
#include <nc/machine_state.hpp>
#include <cmath>

namespace nc::_::rotation {
  class Vec3 {
    double m_data[3];

    public:
      Vec3() noexcept
        : m_data { 0., 0., 0. } {}
      
      Vec3(double x, double y, double z)
        : m_data { x, y, z } {}
      
      Vec3(const Vec3&) = default;
      Vec3(Vec3&&) noexcept = default;
      
      ~Vec3() noexcept = default;

      Vec3& operator = (const Vec3&) = default;
      Vec3& operator = (Vec3&&) noexcept = default;

      inline const double& x() const noexcept { return m_data[0]; }
      inline double& x() noexcept { return m_data[0]; }

      inline const double& y() const noexcept { return m_data[1]; }
      inline double& y() noexcept { return m_data[1]; }

      inline const double& z() const noexcept { return m_data[2]; }
      inline double& z() noexcept { return m_data[2]; }

      Vec3& operator *= (double rhs) noexcept {
        m_data[0] *= rhs;
        m_data[1] *= rhs;
        m_data[2] *= rhs;
        return *this;
      }
      
      Vec3 operator * (double rhs) const noexcept {
        Vec3 ret(*this);
        return (ret *= rhs);
      }

      Vec3& operator /= (double rhs) noexcept {
        const double irhs = (1. / rhs);
        return ((*this) *= irhs);
      }

      Vec3 operator / (double rhs) const noexcept {
        const double irhs = (1. / rhs);
        Vec3 ret(*this);
        return (ret *= irhs);
      }

      Vec3& operator += (const Vec3& rhs) noexcept {
        m_data[0] += rhs.m_data[0];
        m_data[1] += rhs.m_data[1];
        m_data[2] += rhs.m_data[2];
        return (*this);
      }

      Vec3 operator + (const Vec3& rhs) const noexcept {
        Vec3 ret(*this);
        return (ret += rhs);
      }

      Vec3& operator -= (const Vec3& rhs) noexcept {
        m_data[0] -= rhs.m_data[0];
        m_data[1] -= rhs.m_data[1];
        m_data[2] -= rhs.m_data[2];
        return (*this);
      }

      Vec3 operator - (const Vec3& rhs) const noexcept {
        Vec3 ret(*this);
        return (ret -= rhs);
      }

      double mag2() const noexcept {
        return (
          (m_data[0] * m_data[0])
          + (m_data[1] * m_data[1])
          + (m_data[2] * m_data[2])
        );
      }

      double norm() const noexcept {
        return std::sqrt(mag2());
      }

      Vec3 normalized() const noexcept {
        const double norm_factor = norm();
        return ((*this) / norm_factor);
      }

      Vec3 cross(const Vec3& rhs) const noexcept {
        const double ret_x = ((m_data[1]*rhs.m_data[2]) - (m_data[2]*rhs.m_data[1]));
        const double ret_y = ((m_data[2]*rhs.m_data[0]) - (m_data[0]*rhs.m_data[2]));
        const double ret_z = ((m_data[0]*rhs.m_data[1]) - (m_data[1]*rhs.m_data[0]));
        return Vec3(ret_x, ret_y, ret_z);
      }

      double dot(const Vec3& rhs) const noexcept {
        return (
          (m_data[0] * rhs.m_data[0])
          + (m_data[1] * rhs.m_data[1])
          + (m_data[2] * rhs.m_data[2])
        );
      }
  };

  Vec3 rotate_vec(const Vec3& r, const Vec3& a, double theta) {
    const double c = std::cos(theta);
    const double s = std::sin(theta);

    const Vec3 v1 = (r * c);
    const Vec3 v2 = (a.cross(r) * s);
    const Vec3 v3 = (a * r.dot(a) * (1 - c));

    return (v1 + v2 + v3);
  }

  Vec3 get_xyz(const nc::ParamMap& params, const nc::MachineState& state) {
    Vec3 xyz;
    auto param_it = params.find(nc::Param::X);
    const bool is_absolute_mode = (state.position_mode() == nc::MachineState::Absolute);
    if (param_it == params.end()) {
      xyz.x() = (is_absolute_mode) ? (state.x()) : (0.0);
    } else {
      xyz.x() = param_it->second;
    }
    param_it = params.find(nc::Param::Y);
    if (param_it == params.end()) {
      xyz.y() = (is_absolute_mode) ? (state.y()) : (0.0);
    } else {
      xyz.y() = param_it->second;
    }
    param_it = params.find(nc::Param::Z);
    if (param_it == params.end()) {
      xyz.z() = (is_absolute_mode) ? (state.z()) : (0.0);
    } else {
      xyz.z() = param_it->second;
    }
    return xyz;
  }

  Vec3 get_ijk(const nc::ParamMap& params) {
    Vec3 ijk;
    auto param_it = params.find(nc::Param::I);
    if (param_it == params.end()) {
      ijk.x() = 0.0;
    } else {
      ijk.x() = param_it->second;
    }
    param_it = params.find(nc::Param::J);
    if (param_it == params.end()) {
      ijk.y() = 0.0;
    } else {
      ijk.y() = param_it->second;
    }
    param_it = params.find(nc::Param::K);
    if (param_it == params.end()) {
      ijk.z() = 0.0;
    } else {
      ijk.z() = param_it->second;
    }
    return ijk;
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