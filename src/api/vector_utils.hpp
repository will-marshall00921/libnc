// libnc -- src\api\vector_utils.hpp
// Author: Will Marshall
// Created: 12/21/2026, 7:58:12 PM

#ifndef LIBNC_VECTOR_UTILS_HPP
#define LIBNC_VECTOR_UTILS_HPP

namespace nc::_ {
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
}

#endif // LIBNC_VECTOR_UTILS_HPP