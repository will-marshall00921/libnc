# libnc -- src\ncutil\rotateutility\CMakeLists.txt
# Author: Will Marshall
# Created: 12/21/2026, 6:44:15 PM

qt_add_library(ncutil_rotateutility
  STATIC
  rotateutility.cpp
)

qt_wrap_cpp(ncutil_rotateutility
  rotateutility.hpp
  rotateutility.cpp
)

qt_add_ui(ncutil_rotateutility
  SOURCES rotateutility.ui
  OPTIONS "--no-autoconnection"
)

target_include_directories(ncutil_rotateutility
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_rotateutility
  PUBLIC
    Qt6::Core
    Qt6::Widgets
    libncapi
    ncutil_programmanager
)