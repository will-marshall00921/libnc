# libnc -- src\ncutil\consoledockwidget\CMakeLists.txt
# Author: Will Marshall
# Created: 12/22/2026, 5:13:57 PM

qt_add_library(ncutil_console
  STATIC
  consoledockwidget.cpp
)

qt_wrap_cpp(ncutil_console
  consoledockwidget.hpp
  consoledockwidget.cpp
)

qt_add_ui(ncutil_console
  SOURCES consoledockwidget.ui
  OPTIONS "--no-autoconnection"
)

target_link_libraries(ncutil_console
  PUBLIC
    Qt6::Core
    Qt6::Widgets
)

target_include_directories(ncutil_console
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)