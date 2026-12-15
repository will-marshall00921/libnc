// libnc -- include\nc\nc.hpp
// Author: Will Marshall
// Created: 12/7/2026, 6:37:10 PM

#ifndef LIBNC_NC_HPP
#define LIBNC_NC_HPP 

/** @file nc.hpp
 * The main entrypoint for libnc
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

/** @namespace nc
 * The namespace for all of libnc-specific implementations.
 */

#include <nc/code.hpp>
#include <nc/param.hpp>
#include <nc/block.hpp>
#include <nc/machine_state.hpp>
#include <nc/utility.hpp>
#include <nc/program_merger.hpp>