// libnc -- include\nc\machine_state.hpp
// Author: Will Marshall
// Created: 11/22/2026, 4:06:18 PM

#ifndef LIBNC_MACHINE_STATE_HPP
#define LIBNC_MACHINE_STATE_HPP

/** @file machine_state.hpp
 * Defines the nc::MachineState utility class for tracking machine position and spindle state within a program.
 */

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
  /**
   * Basic utility for tracking the machine position and spindle state while parsing a program.
   */
  class LIBNC_EXPORT MachineState {
    public:
      /**
       * The mode for system units
       */
      enum UnitsMode {
        Millimeters = 0, ///< Millimeters units, represented by G21
        Inches, ///< Inches units, represented by G20
      };

      /**
       * The mode for coordinate positions
       */
      enum PositionMode {
        Absolute = 0, ///< Absolute position relative to work origin, represented by G90
        Relative, ///< Relative to current position, represented by G91
      };

      /**
       * The mode for arcs
       */
      enum ArcMode {
        XY = 0, ///< Arcs lie in the X-Y plane, represented by G17
        XZ, ///< Arcs lie in the X-Z plane, represented by G18
        YZ, ///< Arcs lie in the Y-Z plane, represented by G19
      };

    private:
      double m_position[3];
      double m_feed_rate;
      double m_spindle_speed;
      int m_spindle_status;
      UnitsMode m_units_mode;
      PositionMode m_position_mode;
      ArcMode m_arc_mode;
      double m_estimated_spindle_time;

      bool m_warn_mode;

    public:
      /**
       * Flag representing a disabled spindle state
       */
      static constexpr int SPINDLE_DISABLED = 0;
      /**
       * Flag representing a clockwise active spindle state
       */
      static constexpr int SPINDLE_CW = 1;
      /**
       * Flag representing a counter-clockwise active spindle state
       */
      static constexpr int SPINDLE_CCW = (1 << 1);
      
      /**
       * Flag representing a disabled laser state
       */
      static constexpr int LASER_DISABLED = 0;
      /**
       * Flag representing a constant power active laser state
       */
      static constexpr int LASER_CONSTANT_POWER = 1;
      /**
       * Flag representing a dynamic power active laser state
       */
      static constexpr int LASER_DYNAMIC_POWER = (1 << 1);

      /**
       * Default constructor
       */
      MachineState() noexcept;
      /**
       * Copy constructor
       * @param other The instance to copy
       */
      MachineState(const MachineState& other) noexcept = default;
      /**
       * Move constructor
       * @param other The instance to move
       */
      MachineState(MachineState&& other) noexcept = default;
      /**
       * Initializing constructor
       * @param _x The x-position to initialize with
       * @param _y The y-position to initialize with
       * @param _z The z-position to initialize with
       * @param _fr The feed-rate to initialize with
       * @param _ss The spindle-speed/laser power to initialize with
       * @param _um The units mode to initialize with
       * @param _pm The position mode to initialize with
       */
      MachineState(
        double _x, double _y, double _z,
        double _fr, double _ss,
        UnitsMode _um, PositionMode _pm
      ) noexcept;

      /**
       * Deconstructor
       */
      ~MachineState() noexcept = default;

      /**
       * Copy assignment operator
       * @param other The instance to copy
       * @returns *this
       */
      MachineState& operator = (const MachineState& other) noexcept = default;
      /**
       * Move assignment operator
       * @param other The instance to move
       * @returns *this
       */
      MachineState& operator = (MachineState&& other) noexcept = default;

      /**
       * Read the stored x-position
       * @returns The value of the current x-position
       */
      inline double x() const noexcept { return m_position[0]; }
      /**
       * Update the stored x-position
       * @param _x The updated x-position value
       * @returns The previously stored value
       */
      double x(double _x) noexcept;

      /**
       * Read the stored y-position
       * @returns The value of the current y-position
       */
      inline double y() const noexcept { return m_position[1]; }
      /**
       * Update the stored y-position
       * @param _y The updated y-position value
       * @returns The previously stored value
       */
      double y(double _y) noexcept;

      /**
       * Read the stored z-position
       * @returns The value of the current z-position
       */
      inline double z() const noexcept { return m_position[2]; }
      /**
       * Update the stored z-position
       * @param _z The updated z-position value
       * @returns The previously stored value
       */
      double z(double _z) noexcept;

      /**
       * Read the stored feed rate
       * @returns The value of the current feed rate
       */
      inline double feed_rate() const noexcept { return m_feed_rate; }
      /**
       * Update the stored feed rate
       * @param _fr The updated feed rate value
       * @returns The previously stored value
       */
      double feed_rate(double _fr) noexcept;

      /**
       * Read the stored spindle speed/laser power
       * @returns The value of the current spindle speed/laser power
       */
      inline double spindle_speed() const noexcept { return m_spindle_speed; }
      /**
       * Update the stored spindle speed/laser power
       * @param _ss The updated spindle speed/laser power value
       * @returns The previously stored value
       */
      double spindle_speed(double _ss) noexcept;

      /**
       * Read the stored spindle state
       * @returns The value of the current stored spindle state
       */
      inline int spindle_status() const noexcept { return m_spindle_status; }
      /**
       * Update the stored spindle state
       * @param _status The updated spindle state
       * @returns The previously stored value
       */
      int spindle_status(int _status) noexcept;

      /**
       * Read the stored units mode
       * @returns The value of the currently stored units mode
       */
      inline UnitsMode units_mode() const noexcept { return m_units_mode; }
      /**
       * Update the stored units mode
       * @param _um The updated units mode
       * @returns The previously stored units mode
       */
      UnitsMode units_mode(UnitsMode _um) noexcept;

      /**
       * Read the stored position mode
       * @returns The value of the currently stored position mode
       */
      inline PositionMode position_mode() const noexcept { return m_position_mode; }
      /**
       * Update the stored position mode
       * @param _pm The updated position mode
       * @returns The previously stored position mode
       */
      PositionMode position_mode(PositionMode _pm) noexcept;

      /**
       * Read the stored arc mode
       * @returns The value of the currently stored arc mode
       */
      inline ArcMode arc_mode() const noexcept { return m_arc_mode; }
      /**
       * Update the stored arc mode
       * @param _am The updated arc mode
       * @returns The previously stored arc mode
       */
      ArcMode arc_mode(ArcMode _am) noexcept;

      /**
       * Insertion operator
       * @param block The block to update the machine state from
       * @returns *this
       */
      MachineState& operator << (const nc::Block& block) noexcept;

      /**
       * Check if std::cerr warnings are disabled when parsing
       * @returns True if warnings are disabled, false otherwise
       */
      inline bool warnings_disabled() const noexcept { return m_warn_mode; }
      /**
       * Disable std::cerr warnings when parsing
       */
      inline void disable_warnings() noexcept { m_warn_mode = true; }
      /**
       * Enable std::cerr warnings when parsing
       */
      inline void enable_warnings() noexcept { m_warn_mode = false; }

      /**
       * Get the estimated elapsed time of continuous active spindle in seconds
       * @returns The estimated elapsed time in integer seconds
       * @exception Throws std::overflow_error if the resulting integer seconds is too large to represent as an integer type.
       */
      int estimated_spindle_time() const;

      /**
       * Reset the internal spindle time counter to zero
       */
      void reset_spindle_time() noexcept { m_estimated_spindle_time = 0.0; }

      /**
       * RAIC utility to temporarily block std::cerr output from a nc::MachineState
       */
      class WarningBlocker {
        MachineState* m_parent;
        const bool m_cached_warn_mode;

        public:
          /**
           * Constructor
           * @param parent The machine state to block
           */
          WarningBlocker(MachineState* parent)
            : m_parent { parent }
            , m_cached_warn_mode { (parent) ? parent->warnings_disabled() : false } {
            if (m_parent) {
              m_parent->disable_warnings();
            }
          }

          /**
           * Deconstructor
           */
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