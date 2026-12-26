# libnc -- src\ncutil\breakutility\CMakeLists.txt
# Author: Will Marshall
# Created: 12/25/2026, 9:10:17 PM

qt_add_library(ncutil_breakutility
  STATIC
  coolingbreakutility.cpp
)

qt_wrap_cpp(ncutil_breakutility
  coolingbreakutility.hpp
  coolingbreakutility.cpp
)

qt_add_ui(ncutil_breakutility
  SOURCES coolingbreakutility.ui
  OPTIONS "--no-autoconnection"
)

target_link_libraries(ncutil_breakutility
  PUBLIC
    Qt6::Core
    Qt6::Widgets
    libncapi
    ncutil_programmanager
)

target_include_directories(ncutil_breakutility
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)