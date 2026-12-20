# libnc -- src\ncutil\mergeutility\fileinputwidget\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 8:01:07 PM

qt_add_library(ncutil_fileinputwidget
  STATIC
  fileinputwidget.cpp
)

qt_wrap_cpp(ncutil_fileinputwidget
  fileinputwidget.hpp
  fileinputwidget.cpp
)

qt_add_ui(ncutil_fileinputwidget
  SOURCES
    fileinputwidget.ui
)

target_include_directories(ncutil_fileinputwidget
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_fileinputwidget
  PUBLIC
    Qt6::Core
    Qt6::Widgets
)