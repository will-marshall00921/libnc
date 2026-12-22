# libnc -- src\ncutil\mirrorutility\CMakeLists.txt
# Author: Will Marshall
# Created: 12/21/2026, 10:28:10 PM

qt_add_library(ncutil_mirrorutility
  STATIC
  mirrorutility.cpp
)

qt_wrap_cpp(ncutil_mirrorutility
  mirrorutility.hpp
  mirrorutility.cpp
)

qt_add_ui(ncutil_mirrorutility
  SOURCES mirrorutility.ui
  OPTIONS "--no-autoconnection"
)

target_link_libraries(ncutil_mirrorutility
  PUBLIC 
    Qt6::Core
    Qt6::Widgets
    libncapi
    ncutil_programmanager
)

target_include_directories(ncutil_mirrorutility
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)