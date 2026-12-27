# libnc -- CMakeLists.txt
# Author: Will Marshall
# Created: 11/23/2026, 4:11:25 PM

cmake_minimum_required(VERSION 3.14)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR 
        "In-source builds are disabled.\n"
        "Please remove CMakeCache.txt and the CMakeFiles directory, then run:\n"
        "  cmake -B build"
    )
endif()

project(libnc VERSION 0.17.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(LIBNC_STATIC "Enable static build of the library API" OFF)
option(LIBNC_TESTS "Enable building the libncapi tests" ON)
option(NCMERGE "Enable building ncmerge" ON)
option(NCTRANSLATE "Enable building nctranslate" ON)
option(NCROTATE "Enable building ncrotate" ON)
option(NCBREAK "Enable building ncbreak" ON)
option(NCMIRROR "Enable building ncmirror" ON)
option(NCUTIL "Enable building the ncutil GUI" ON)
option(LIBNC_DOCS "Enable the libnc Doxygen documentation build" ON)

set(LIBNC_INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_subdirectory("src/api" "${CMAKE_CURRENT_BINARY_DIR}/api")

if (${LIBNC_TESTS})
  enable_testing()
  add_subdirectory("src/api/tests" "${CMAKE_CURRENT_BINARY_DIR}/api/tests")
  message(STATUS "libncapi tests enabled!")
endif()

if (${NCMERGE})
  add_subdirectory("src/ncmerge" "${CMAKE_CURRENT_BINARY_DIR}/ncmerge")
endif()

if (${NCTRANSLATE})
  add_subdirectory("src/nctranslate" "${CMAKE_CURRENT_BINARY_DIR}/nctranslate")
endif()

if (${NCROTATE})
  add_subdirectory("src/ncrotate" "${CMAKE_CURRENT_BINARY_DIR}/ncrotate")
endif()

if (${NCBREAK})
  add_subdirectory("src/ncbreak" "${CMAKE_CURRENT_BINARY_DIR}/ncbreak")
endif()

if (${NCMIRROR})
  add_subdirectory("src/ncmirror" "${CMAKE_CURRENT_BINARY_DIR}/ncmirror")
endif()

if (${NCUTIL})
  add_subdirectory("src/ncutil" "${CMAKE_CURRENT_BINARY_DIR}/ncutil")
endif()

if(${LIBNC_DOCS})
  find_package(Doxygen)
  if (NOT ${Doxygen_FOUND})
    set(LIBNC_DOCS "Enable the libnc Doxygen documentation build" OFF)
  else()
    set(LIBNC_README_PATH "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
    add_subdirectory("src/docs" "${CMAKE_CURRENT_BINARY_DIR}/docs-build")
  endif()
endif()