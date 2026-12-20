# libnc -- src\ncutil\viewmanager\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:37:42 PM

qt_add_library(ncutil_viewmanager
  STATIC
  viewmanager.cpp
  viewmanager.drawnprogram.cpp
)

qt_wrap_cpp(ncutil_viewmanager
  viewmanager.hpp
  viewmanager.cpp
  viewmanager.drawnprogram.cpp
)

target_include_directories(ncutil_viewmanager
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_viewmanager
  PUBLIC
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
    libncapi
)