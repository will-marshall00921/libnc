// libnc -- include\nc\program_merger.hpp
// Author: Will Marshall
// Created: 12/14/2026, 6:51:04 PM

#ifndef LIBNC_PROGRAM_MERGER_HPP
#define LIBNC_PROGRAM_MERGER_HPP

/** @file program_merger.hpp
 *  Defines the ProgramMerger class for merging GCode programs.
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

#include <nc/utility.hpp>

#include <cstddef>
#include <utility>
#include <vector>

namespace nc {
  /**
   * The program merging utility class, provides a way to combine parsed programs
   */
  class LIBNC_EXPORT ProgramMerger {
    class MergeEntry {
      public:
        mutable nc::Program program;
        std::size_t count = 1;

        MergeEntry(const nc::Program& prog, std::size_t n = 1) : program { prog }
                                                       , count { n } {}
    };

    std::vector<MergeEntry> m_entries;

    public:
      /**
       * Default constructor
       */
      ProgramMerger() noexcept;

      /**
       * Remove an entry
       * @param index The index of the entry to remove
       * @returns *this
       */
      ProgramMerger& removeEntry(std::size_t index) noexcept;
      
      /**
       * Add an entry to the end
       * @param prog The program to add
       * @param n The cycle count for the program to add. The default is 1.
       * @returns *this
       */
      ProgramMerger& append(
        const nc::Program& prog,
        std::size_t n = 1
      );

      /**
       * Merge all entries
       * @returns The merged program
       */
      Program merge() const;
  };
}

#endif // LIBNC_PROGRAM_MERGER_HPP