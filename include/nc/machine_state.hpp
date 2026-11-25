// libnc -- include\nc\machine_state.hpp
// Author: Will Marshall
// Created: 11/22/2026, 4:06:18 PM

#ifndef LIBNC_MACHINE_STATE_HPP
#define LIBNC_MACHINE_STATE_HPP

#ifndef LIBNC_EXPORT
  #if (defined(_WIN32) || defined(__MINGW32__)) && (defined(LIBNC_BUILD)) && (!defined(LIBNC_STATIC))
    #define LIBNC_EXPORT __declspec(dllexport)
  #elif (defined(_WIN32) || defined(__MINGW32__)) && (!defined(LIBNC_STATIC))
    #define LIBNC_EXPORT __declspec(dllimport)
  #else
    #define LIBNC_EXPORT
  #endif
#endif // LIBNC_EXPORT

#include <nc/block.hpp>

namespace nc {
  class LIBNC_EXPORT MachineState {
    public:
      enum UnitsMode {
        Millimeters = 0,
        Inches,
      };

      enum PositionMode {
        Absolute = 0,
        Relative,
      };

      enum ArcMode {
        XY = 0,
        XZ,
        YZ,
      };

    private:
      double m_position[3];
      double m_feed_rate;
      double m_spindle_speed;
      int m_spindle_status;
      UnitsMode m_units_mode;
      PositionMode m_position_mode;
      ArcMode m_arc_mode;

      bool m_warn_mode;

    public:
      static constexpr int SPINDLE_DISABLED = 0;
      static constexpr int SPINDLE_CW = 1;
      static constexpr int SPINDLE_CCW = (1 << 1);
      
      static constexpr int LASER_DISABLED = 0;
      static constexpr int LASER_CONSTANT_POWER = 1;
      static constexpr int LASER_DYNAMIC_POWER = (1 << 1);

      MachineState() noexcept;
      MachineState(const MachineState& other) noexcept = default;
      MachineState(MachineState&& other) noexcept = default;
      MachineState(
        double _x, double _y, double _z,
        double _fr, double _ss,
        UnitsMode _um, PositionMode _pm
      ) noexcept;

      ~MachineState() noexcept = default;

      MachineState& operator = (const MachineState& other) noexcept = default;
      MachineState& operator = (MachineState&& other) noexcept = default;

      inline double x() const noexcept { return m_position[0]; }
      double x(double _x) noexcept;

      inline double y() const noexcept { return m_position[1]; }
      double y(double _y) noexcept;

      inline double z() const noexcept { return m_position[2]; }
      double z(double _z) noexcept;

      inline double feed_rate() const noexcept { return m_feed_rate; }
      double feed_rate(double _fr) noexcept;

      inline double spindle_speed() const noexcept { return m_spindle_speed; }
      double spindle_speed(double _ss) noexcept;

      inline int spindle_status() const noexcept { return m_spindle_status; }
      int spindle_status(int _status) noexcept;

      inline UnitsMode units_mode() const noexcept { return m_units_mode; }
      UnitsMode units_mode(UnitsMode _um) noexcept;

      inline PositionMode position_mode() const noexcept { return m_position_mode; }
      PositionMode position_mode(PositionMode _pm) noexcept;

      inline ArcMode arc_mode() const noexcept { return m_arc_mode; }
      ArcMode arc_mode(ArcMode _am) noexcept;

      MachineState& operator << (const nc::Block& block) noexcept;

      inline bool warnings_disabled() const noexcept { return m_warn_mode; }
      inline void disable_warnings() noexcept { m_warn_mode = true; }
      inline void enable_warnings() noexcept { m_warn_mode = false; }

      class WarningBlocker {
        MachineState* m_parent;
        const bool m_cached_warn_mode;

        public:
          WarningBlocker(MachineState* parent)
            : m_parent { parent }
            , m_cached_warn_mode { (parent) ? parent->warnings_disabled() : false } {
            if (m_parent) {
              m_parent->disable_warnings();
            }
          }

          ~WarningBlocker() noexcept {
            if (m_parent && (!m_cached_warn_mode)) {
              m_parent->enable_warnings();
            }
            m_parent = nullptr;
          }

          WarningBlocker() = delete;
          WarningBlocker(const WarningBlocker&) = delete;
          WarningBlocker(WarningBlocker&&) = delete;
      };
  };
}

#endif // LIBNC_MACHINE_STATE_HPP