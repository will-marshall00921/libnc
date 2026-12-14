// libnc -- block.hpp
// Author: Will Marshall
// Created: 11/19/2026, 4:31:01 PM

#ifndef LIBNC_BLOCK_HPP
#define LIBNC_BLOCK_HPP

/** @file block.hpp
 * Contains the nc::Block class definition and related methods.
 */

#include <nc/code.hpp>
#include <nc/param.hpp>

#include <string>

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
   * Represents a block of GRBL G-Code
   */
  class LIBNC_EXPORT Block {
    Code m_code;
    ParamMap m_params;

    int m_flags;

    std::string m_line_end_comment;

    protected:
      // ==== Flag Methods ====

      void set_flag(int flag) noexcept;
      
      void unset_flag(int flag) noexcept;
      
      bool is_flag(int flag) const noexcept;

    public:
      // ==== Flags ====
      /**
       * Indicates no flags are present in the block.
       */
      static constexpr int NO_FLAGS = 0;
      /**
       * Indicates movement commands use absolute machine coordinates.
       */
      static constexpr int G53_FLAG = 1;
      /**
       * Indicates the system units should be switched to inches.
       */
      static constexpr int G20_FLAG = (1 << 1);
      /**
       * Indicates the system units should be switches to millimeters.
       */
      static constexpr int G21_FLAG = (1 << 2);
      /**
       * Indicates coordinates are relative to the active work origin.
       */
      static constexpr int G90_FLAG = (1 << 3);
      /**
       * Indicates coordinates are relative to the current position.
       */
      static constexpr int G91_FLAG = (1 << 4);
      /**
       * Indicates the arc plane should be switched to the X-Y plane.
       */
      static constexpr int G17_FLAG = (1 << 5);
      /**
       * Indicates the arc plane should be switched to the X-Z plane.
       */
      static constexpr int G18_FLAG = (1 << 6);
      /**
       * Indicates the arc plane should be switched to the Y-Z plane.
       */
      static constexpr int G19_FLAG = (1 << 7);

      // ==== Constructors/Destructors/Assigment ====

      /**
       * Initializing constructor
       * @param _code The code to initialize with.
       * @param _params The parameters to initialize with.
       * @param flags The flags to initialize with.
       */
      Block(Code _code, const ParamMap& _params, int flags = 0);
      /**
       * Copy constructor
       * @param other The instance to copy
       */
      Block(const Block& other) = default;
      /**
       * Move constructor
       * @param other The instance to move
       */
      Block(Block&& other) noexcept = default;

      /**
       * Destructor
       */
      ~Block() noexcept = default;

      /**
       * Copy assignment operator
       * @param other The instance to copy
       * @returns *this
       */
      Block& operator = (const Block& other) = default;
      /**
       * Move assignment operator
       * @param other The instance to move
       * @returns *this
       */
      Block& operator = (Block&& other) noexcept = default;

      // ==== Flag Shorthands ====

      /**
       * Activate the G53 flag
       */
      inline void set_g53() noexcept { set_flag(G53_FLAG); }
      /**
       * Deactivate the G53 flag, if active
       */
      inline void unset_g53() noexcept { unset_flag(G53_FLAG); }
      /**
       * Check for an active G53 flag
       * @returns true if the G53 flag is active, false otherwise
       */
      inline bool is_g53() const noexcept { return is_flag(G53_FLAG); }

      /**
       * Activate the G20 flag
       */
      inline void set_g20() noexcept { set_flag(G20_FLAG); }
      /**
       * Deactivate the G20 flag, if active
       */
      inline void unset_g20() noexcept { unset_flag(G20_FLAG); }
      /**
       * Check for an active G20 flag
       * @returns true if the G20 flag is active, false otherwise
       */
      inline bool is_g20() const noexcept { return is_flag(G20_FLAG); }

      /**
       * Activate the G21 flag
       */
      inline void set_g21() noexcept { set_flag(G21_FLAG); }
      /**
       * Deactivate the G21 flag, if active
       */
      inline void unset_g21() noexcept { unset_flag(G21_FLAG); }
      /**
       * Check for an active G21 flag
       * @returns true if the G21 flag is active, false otherwise
       */
      inline bool is_g21() const noexcept { return (is_flag(G21_FLAG)); }

      /**
       * Activate the G91 flag
       */
      inline void set_g91() noexcept { set_flag(G91_FLAG); }
      /**
       * Deactivate the G91 flag, if active
       */
      inline void unset_g91() noexcept { unset_flag(G91_FLAG); }
      /**
       * Check for an active G91 flag
       * @returns true if the G91 flag is active, false otherwise
       */
      inline bool is_g91() const noexcept { return is_flag(G91_FLAG); }

      /**
       * Activate the G90 flag
       */
      inline void set_g90() noexcept { set_flag(G90_FLAG); }
      /**
       * Deactivate the G90 flag, if active
       */
      inline void unset_g90() noexcept { unset_flag(G90_FLAG); }
      /**
       * Check for an active G90 flag
       * @returns true if the G90 flag is active, false otherwise
       */
      inline bool is_g90() const noexcept { return (is_flag(G90_FLAG)); }

      /**
       * Activate the G17 flag
       */
      inline void set_g17() noexcept { set_flag(G17_FLAG); }
      /**
       * Deactivate the G17 flag, if active
       */
      inline void unset_g17() noexcept { unset_flag(G17_FLAG); }
      /**
       * Check for an active G17 flag
       * @returns true if the G17 flag is active, false otherwise
       */
      inline bool is_g17() const noexcept { return (is_flag(G17_FLAG)); }

      /**
       * Activate the G18 flag
       */
      inline void set_g18() noexcept { set_flag(G18_FLAG); }
      /**
       * Deactivate the G18 flag, if active
       */
      inline void unset_g18() noexcept { unset_flag(G18_FLAG); }
      /**
       * Check for an active G18 flags
       * @returns true if the G18 flag is active, false otherwise
       */
      inline bool is_g18() const noexcept { return is_flag(G18_FLAG); }

      /**
       * Activate the G19 flag
       */
      inline void set_g19() noexcept { set_flag(G19_FLAG); }
      /**
       * Deactivate the G19 flag, if active
       */
      inline void unset_g19() noexcept { unset_flag(G19_FLAG); }
      /**
       * Check for an active G19 flag
       * @returns true if the G19 flag is active, false otherwise
       */
      inline bool is_g19() const noexcept { return is_flag(G19_FLAG); }

      // ==== Parameter Access

      /**
       * Read the contained parameters
       * @returns A read-only reference to the contained parameter map
       */
      inline const ParamMap& params() const noexcept { return m_params; }
      /**
       * Read or write to the contained parameters
       * @returns A modifiable reference to the contained parameter map
       */
      inline ParamMap& params() noexcept { return m_params; }

      /**
       * Read the contained code
       * @returns A read-only reference to the contained code
       */
      inline const Code& code() const noexcept { return m_code; }
      /**
       * Read or write to the contained code
       * @returns A modifiable reference to the contained code
       */
      inline Code& code() noexcept { return m_code; }

      // ==== Utility ====

      /**
       * Parse a block from a string
       * @param s The string containing the line of G-Code
       * @returns The block parsed from the string
       * @exception Throws std::invalid_argument if the string fails to parse
       */
      static Block parse(std::string s);

      /**
       * Translate the contained data to a string of G-Code
       * @returns The string representing the contained G-Code. Returns an empty string if no parameters are present and the block contains a Null code.
       */
      std::string as_str() const noexcept;

      /**
       * Translate the modal state changes contained to a string of G-Code
       * @returns The string representing the contained modal state changes, if present. Returns an empty string if no modal changes are contained.
       */
      std::string modal_str() const noexcept;

      /**
       * Read the contained line end comment
       * @returns A read-only reference to the contained line end comment string
       */
      inline const std::string& line_end_comment() const noexcept { return m_line_end_comment; }

      /**
       * Read or write to the contained line end comment
       * @returns A reference to the contained line end comment string
       */
      inline std::string& line_end_comment() noexcept { return m_line_end_comment; }

      Block() = delete;
  };
}

#endif // LIBNC_BLOCK_HPP