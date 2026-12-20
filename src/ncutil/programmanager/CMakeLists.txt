# libnc -- src\ncutil\programmanager\CMakeLists.txt
# Author: Will Marshall
# Created: 12/19/2026, 7:40:43 PM

qt_wrap_cpp(NCUTIL_PROGRAMMANAGER_MOC_SOURCES
  programmanager.hpp
)

add_library(ncutil_programmanager STATIC "${NCUTIL_PROGRAMMANAGER_MOC_SOURCES}")

target_link_libraries(ncutil_programmanager
  PUBLIC
    Qt6::Core
    libncapi
)

target_include_directories(ncutil_programmanager
  PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}"
)