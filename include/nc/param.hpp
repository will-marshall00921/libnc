// libnc -- param.hpp
// Author: Will Marshall
// Created: 11/19/2026, 4:50:05 PM

#include <ostream>
#include <unordered_map>
#include <utility>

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

  class LIBNC_EXPORT Param {
    public:
      enum Type {
        X = 'X',
        Y = 'Y',
        Z = 'Z',
        I = 'I',
        J = 'J',
        K = 'K',
        L = 'L',
        N = 'N',
        R = 'R',
        P = 'P',
        T = 'T',
        F = 'F',
        S = 'S',
      };

    private: 
      Type m_type;

    public:
      inline constexpr Param(Type tp) noexcept : m_type { tp } {}
      inline constexpr Param(const Param& other) noexcept : m_type { other.m_type } {}
      inline Param(Param&& other) noexcept = default;

      inline ~Param() noexcept = default;

      inline Param& operator = (const Param& other) noexcept = default;
      inline Param& operator = (Param&& other) noexcept = default;

      inline const Type& type() const noexcept { return m_type; }

      inline constexpr bool operator == (const Param& other) const noexcept { return (m_type == other.m_type); }
      inline constexpr bool operator != (const Param& other) const noexcept { return (m_type != other.m_type); }

      static Param init_and_check(char tp);
  };

  inline std::ostream& operator << (std::ostream& os, Param p) noexcept { return (os << static_cast<char>(p.type())); }

  using ParamMap = std::unordered_map<Param, double>;
  using ParamMapEntry = std::pair<Param, double>;
}

template <>
struct std::hash<nc::Param> {
  std::size_t operator () (const nc::Param& p) const noexcept {
    return static_cast<std::size_t>(static_cast<char>(p.type()));
  }
};