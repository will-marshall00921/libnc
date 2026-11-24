// libnc -- code.hpp
// Author: Will Marshall
// Created: 11/19/2026, 4:35:20 PM

#ifndef LIBNC_CODE_HPP
#define LIBNC_CODE_HPP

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

  class LIBNC_EXPORT Code {
    public:
      enum Type {
        NullCode = 0,
        G0,
        G1,
        G2,
        G3,
        G4,
        G10,
        G17,
        G18,
        G19,
        G20,
        G21,
        G28,
        G28P1,
        G30,
        G30P1,
        G38P2,
        G38P3,
        G38P4,
        G38P5,
        G40,
        G43P1,
        G49,
        G53,
        G54,
        G55,
        G56,
        G57,
        G58,
        G59,
        G61,
        G80,
        G90,
        G91,
        G91P1,
        G92,
        G92P1,
        G93,
        G94,
        M0,
        M1,
        M2,
        M3,
        M4,
        M5,
        M8,
        M9,
        M30,
      };

    private:
      Type m_type;

    public:
      inline explicit Code() noexcept : m_type { NullCode } {}
      inline constexpr Code(Type tp) noexcept : m_type { tp } {}
      inline constexpr Code(const Code& other) noexcept : m_type { other.m_type } {}
      inline Code(Code&& other) noexcept = default;

      ~Code() noexcept = default;

      inline Code& operator = (const Code& other) noexcept = default;
      inline Code& operator = (Code&& other) noexcept = default;

      inline constexpr bool operator == (const Code& other) const noexcept { return (m_type == other.m_type); }
      inline constexpr bool operator != (const Code& other) const noexcept { return (m_type != other.m_type); }

      inline const Type& type() const noexcept { return m_type; }

      inline constexpr int id() const noexcept { return static_cast<int>(m_type); }

      static Code init_and_check(char c, double x);
  };

  LIBNC_EXPORT std::ostream& operator << (std::ostream& os, Code c) noexcept;
}

template <>
struct std::hash<nc::Code> {
  std::size_t operator () (const nc::Code& p) const noexcept {
    return static_cast<std::size_t>(p.id());
  }
};

#endif // LIBNC_CODE_HPP