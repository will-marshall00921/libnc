# libnc -- src\ncutil\infopanel\inspectorvalue\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:20:16 PM

qt_add_library(ncutil_inspectorvalue
  STATIC
  inspectorvalue.cpp
)

qt_wrap_cpp(ncutil_inspectorvalue
  inspectorvalue.hpp
  inspectorvalue.cpp
)

qt_add_ui(ncutil_inspectorvalue
  SOURCES
    inspectorvalue.ui
)

target_include_directories(ncutil_inspectorvalue
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_inspectorvalue
  PUBLIC
    Qt6::Core
    Qt6::Widgets
)