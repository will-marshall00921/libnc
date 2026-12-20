# libnc -- src\ncutil\filemanager\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:30:40 PM

qt_add_library(ncutil_filemanager
  STATIC
  filemanager.cpp
)

qt_wrap_cpp(ncutil_filemanager
  filemanager.hpp
  filemanager.cpp
)

target_include_directories(ncutil_filemanager
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)

target_link_libraries(ncutil_filemanager
  PUBLIC
    Qt6::Core
    libncapi
)