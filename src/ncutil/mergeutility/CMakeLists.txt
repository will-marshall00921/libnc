# libnc -- src\ncutil\mergeutility\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:53:08 PM

add_subdirectory(
  "fileinputwidget"
  "${CMAKE_CURRENT_BINARY_DIR}/fileinputwidget"
)

qt_add_library(ncutil_mergeutility
  STATIC
  mergeutility.cpp
)

qt_wrap_cpp(ncutil_mergeutility
  mergeutility.hpp
  mergeutility.cpp
)

qt_add_ui(ncutil_mergeutility
  SOURCES
    mergeutility.ui
  OPTIONS "--no-autoconnection"
)

target_link_libraries(ncutil_mergeutility
  PUBLIC
    Qt6::Core
    Qt6::Widgets
    libncapi
    ncutil_programmanager
    ncutil_fileinputwidget
)

target_include_directories(ncutil_mergeutility
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)