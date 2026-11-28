// libnc -- include\nc\utility.hpp
// Author: Will Marshall
// Created: 11/22/2026, 3:53:54 PM

#ifndef LIBNC_UTILITY_HPP
#define LIBNC_UTILITY_HPP

/** @file utility.hpp
 * Declares utility methods for handling GRBL G-Code
 */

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
  /**
   * Alias for a vector containing blocks of G-Code
   */
  using Program = std::vector<Block>;

  /**
   * Read a program from file
   * @param fpath The filepath of the target file
   * @returns The program parsed from the file
   * @exception Throws std::runtime_error if the file could not be opened or if the file contents failed to parse
   */
  LIBNC_EXPORT Program read_program(const std::string& fpath);

  /**
   * Write a program to file
   * @param fpath The filepath to write at
   * @param prog The program to write
   * @returns True on success, false otherwise
   */
  LIBNC_EXPORT bool write_program(const std::string& fpath, const Program& prog) noexcept;
}

#endif // LIBNC_UTILITY_HPP