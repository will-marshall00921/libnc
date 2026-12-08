// libnc -- code.hpp
// Author: Will Marshall
// Created: 11/19/2026, 4:35:20 PM

#ifndef LIBNC_CODE_HPP
#define LIBNC_CODE_HPP

/** @file code.hpp
 * Contains the nc::Code class definition and related methods.
 */

#include <ostream>
#include <unordered_map>

#ifndef LIBNC_EXPORT
  #if (defined(_WIN32) || defined(__MINGW32__)) && (defined(LIBNC_BUILD)) && (!defined(LIBNC_STATIC))
    #define LIBNC_EXPORT __declspec(dllexport)
  #elif (defined(_WIN32) || defined(__MINGW32__)) && (!defined(LIBNC_STATIC))
    #define LIBNC_EXPORT __declspec(dllimport)
  #else
    #define LIBNC_EXPORT
  #endif
#endif // LIBNC_EXPORT

namespace nc {
  /**
   * Represents a control code of GRBL G-Code, such as G0 or M30.
   */
  class LIBNC_EXPORT Code {
    public:
      /**
       * The type of code
       */
      enum Type {
        NullCode = 0, ///< An empty code type, not physically represented by G-Code.
        G0, ///< Rapid position
        G1, ///< Linear motion
        G2, ///< Clockwise arc motion
        G3, ///< Counter-clockwise arc motion
        G4, ///< Pause execution
        G10, ///< Sets the offset for a saved work origin
        G17, ///< Sets the arc plane to the X-Y plane
        G18, ///< Sets the arc plane to the X-Z plane
        G19, ///< Sets the arc plane to the Y-Z plane
        G20, ///< Sets the system units to inches
        G21, ///< Sets the system units to millimeters
        G28, ///< Move to safe position
        G28P1, ///< Set the safe position
        G30, ///< Go to a saved position
        G30P1, ///< Set a saved position
        G38P2, ///< Probe towards the work surface with an error on failure
        G38P3, ///< Probe towards the work surface with no error on failure
        G38P4, ///< Probe away from the work surface with an error on failure
        G38P5, ///< Probe away from the work surface with no error on failure
        G40, ///< Disable cutter compensation
        G43P1, ///< Sets a dynamic tool offset
        G49, ///< Clears the tool length offset
        G53, ///< Indicates positions use absolute machine coordinates
        G54, ///< Activates the G54 origin
        G55, ///< Activates the G55 origin
        G56, ///< Activates the G56 origin
        G57, ///< Activates the G57 origin
        G58, ///< Activates the G58 origin
        G59, ///< Activates the G59 origin
        G61, ///< Sets path mode to exact path mode
        G80, ///< Canned cycle cancel
        G90, ///< Indicates positions are relative to the origin
        G91, ///< Indicates positions are relative to the current position
        G91P1, ///< Sets arcs to incremental mode
        G92, ///< Defines the current position coordinates
        G92P1, ///< Reset work offsets
        G93, ///< Indicates motion mode is reverse time motion
        G94, ///< Indicates motion mode is speed
        M0, ///< Pause
        M1, ///< Pause if the stop switch is on
        M2, ///< End of program
        M3, ///< Start the spindle clockwise/enable the laser in constant power mode
        M4, ///< Start the spindle counter-clockwise/enable the laser in dynamic power mode
        M5, ///< Disable the spindle/laser
        M8, ///< Enable coolant
        M9, ///< Disable coolant
        M30, ///< End of program
      };

    private:
      Type m_type;

    public:
      /**
       * Default constructor
       */
      inline explicit Code() noexcept : m_type { NullCode } {}
      /**
       * Initializing constructor
       * @param tp The type to initialize with
       */
      inline constexpr Code(Type tp) noexcept : m_type { tp } {}
      /**
       * Copy constructor
       * @param other The instance to copy
       */
      inline constexpr Code(const Code& other) noexcept : m_type { other.m_type } {}
      /**
       * Move constructor
       * @param other The instance to move
       */
      inline Code(Code&& other) noexcept = default;

      /**
       * Destructor
       */
      ~Code() noexcept = default;

      /**
       * Copy assignment operator
       * @param other The instance to copy
       * @returns *this
       */
      inline Code& operator = (const Code& other) noexcept = default;
      /**
       * Move assignment operator
       * @param other The instance to move
       * @returns *this
       */
      inline Code& operator = (Code&& other) noexcept = default;

      /**
       * Equality comparison operator
       * @param other The instance to compare against
       * @returns True if the codes contain identical types, otherwise false
       */
      inline constexpr bool operator == (const Code& other) const noexcept { return (m_type == other.m_type); }
      /**
       * Inequality comparison operator
       * @param other The instance to compare against
       * @returns True if the codes contain different types, otherwise false
       */
      inline constexpr bool operator != (const Code& other) const noexcept { return (m_type != other.m_type); }

      /**
       * Access the contained type
       * @returns A read-only reference to the contained type
       */
      inline const Type& type() const noexcept { return m_type; }

      /**
       * Get an ID representing the contained code type
       * @returns An integer unique to the contained code type
       */
      inline constexpr int id() const noexcept { return static_cast<int>(m_type); }

      /**
       * Initializes from a character and number, checking for valid inputs
       * @param c The character, 'G', or 'M'
       * @param x The control value, i.e. 0., 92.1, 5., etc.
       * @exception Throws std::invalid_argument if the given inputs do not result in a valid code.
       */
      static Code init_and_check(char c, double x);
  };

  /**
   * Stream output operator
   * @param os The output stream
   * @param c The nc::Code to insert in the stream
   * @returns os
   */
  LIBNC_EXPORT std::ostream& operator << (std::ostream& os, Code c) noexcept;
}

/**
 * Hash specialization for the nc::Code class
 */
template <>
struct std::hash<nc::Code> {
  /**
   * Hash the code data into a unique integer representation
   * @param p The code to hash
   * @returns An std::size_t unique to the type contained by the code
   */
  std::size_t operator () (const nc::Code& p) const noexcept {
    return static_cast<std::size_t>(p.id());
  }
};

#endif // LIBNC_CODE_HPP