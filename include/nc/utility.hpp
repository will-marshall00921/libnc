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

  /**
   * Rotate a program about a given axis of symmetry
   * @param prog The progam to rotate
   * @param theta The angle to rotate by in degrees, counter-clockwise is positive following the right-hand-rule.
   * @param x0 The x-position of the axis origin. The default is 0.
   * @param y0 The y-position of the axis origin. The default is 0.
   * @param z0 The z-position of the axis origin. The default is 0.
   * @param u The x-component of the axis direction. The default is 0.
   * @param v The y-component of the axis direction. The default is 0.
   * @param w The z-component of the axis direction. The default is 1.
   * @returns The rotated program.
   * @exception Throws std::invalid_argument if the given direction has a length of zero.
   * @details The default argument version with only program and angle parameters simply rotates by theta about the z-axis.
   */
  LIBNC_EXPORT Program rotate_program(
    nc::Program prog,
    double theta,
    double x0 = 0.0, double y0 = 0.0, double z0 = 0.0,
    double u = 0.0, double v = 0.0, double w = 1.0
  );

  /**
   * Mirror a program over a given plane
   * @param prog The program to mirror
   * @param nx The x-component of the plane normal vector. The default is 1.
   * @param ny The y-component of the plane normal vector. The default is 0.
   * @param nz The z-component of the plane normal vector. The default is 0.
   * @param x0 The x-position of the reference point in the plane. The default is 0.
   * @param y0 The y-position of the reference point in the plane. The default is 0.
   * @param z0 The z-position of the reference point in the plane. The default is 0.
   * @returns The mirrored program
   * @exception Throws std::invalid_argument if the given normal vector has a length of zero.
   * @details The default argument version with only a given program mirrors over the Y-Z plane.
   */
  LIBNC_EXPORT Program mirror_program(
    nc::Program prog,
    double nx = 1.0, double ny = 0.0, double nz = 0.0,
    double x0 = 0.0, double y0 = 0.0, double z0 = 0.0
  );
}

#endif // LIBNC_UTILITY_HPP