# libnc -- src\ncutil\translateutility\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 8:06:48 PM

qt_add_library(ncutil_translateutility
  STATIC
  translateutility.cpp
)

qt_wrap_cpp(ncutil_translateutility
  translateutility.hpp
  translateutility.cpp
)

qt_add_ui(ncutil_translateutility
  SOURCES
    translateutility.ui
  OPTIONS "--no-autoconnection"
)

target_include_directories(ncutil_translateutility
  PUBLIC 
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_translateutility
  PUBLIC 
    Qt6::Core
    Qt6::Widgets
    libncapi
    ncutil_programmanager
)