# libnc -- src\ncutil\infopanel\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:23:32 PM

add_subdirectory(
  "colorselector"
  "${CMAKE_CURRENT_BINARY_DIR}/colorselector"
)

add_subdirectory(
  "inspectorvalue"
  "${CMAKE_CURRENT_BINARY_DIR}/inspectorvalue"
)

qt_add_library(ncutil_infopanel
  STATIC
  infopanel.cpp
)

qt_wrap_cpp(ncutil_infopanel
  infopanel.hpp
  infopanel.cpp
)

target_link_libraries(ncutil_infopanel
  PUBLIC
    Qt6::Core
    Qt6::Widgets
    ncutil_inspectorvalue
    ncutil_colorselector
    ncutil_viewmanager
)

target_include_directories(ncutil_infopanel
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)