// libnc -- include\nc\utility.hpp
// Author: Will Marshall
// Created: 11/22/2026, 3:53:54 PM

#ifndef LIBNC_UTILITY_HPP
#define LIBNC_UTILITY_HPP

#include <vector>
#include <string>
#include <nc/block.hpp>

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
  using Program = std::vector<Block>;

  LIBNC_EXPORT Program read_program(const std::string& fpath);

  LIBNC_EXPORT bool write_program(const std::string& fpath, const Program& prog) noexcept;
}

#endif // LIBNC_UTILITY_HPP