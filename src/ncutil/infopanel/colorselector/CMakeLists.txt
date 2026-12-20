# libnc -- src\ncutil\colorselector\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:13:39 PM

qt_add_library(ncutil_colorselector
  STATIC
  colorselector.cpp
)

qt_wrap_cpp(ncutil_colorselector
  colorselector.cpp
  colorselector.hpp
)

qt_add_ui(ncutil_colorselector
  SOURCES
    colorselector.ui
  OPTIONS
    "--no-autoconnection"
)

target_include_directories(ncutil_colorselector
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_colorselector
  PUBLIC
    Qt6::Core
    Qt6::Widgets
)