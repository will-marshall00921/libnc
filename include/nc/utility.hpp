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

  /**
   * Perform a linear translation on a program
   * @param prog The program to translate
   * @param dx The x-component of the desired translation.
   * @param dy The y-component of the desired translation.
   * @param dz The z-component of the desired translation.
   * @returns The translated program
   */
  LIBNC_EXPORT Program translate_program(nc::Program prog, double dx, double dy, double dz = 0.0) noexcept;
}

#endif // LIBNC_UTILITY_HPP