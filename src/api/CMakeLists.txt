# libnc -- src\api\CMakeLists.txt
# Author: Will Marshall
# Created: 11/23/2026, 4:12:45 PM

add_library(libncapi_objs
  OBJECT
  "block.cpp"
  "code.cpp"
  "machine_state.cpp"
  "param.cpp"
  "program_merger.cpp"
  "utility.cpp"
)
target_include_directories(libncapi_objs PUBLIC ${LIBNC_INCLUDE})
target_compile_definitions(libncapi_objs PRIVATE "LIBNC_STATIC")

set_target_properties(libncapi_objs PROPERTIES POSITION_INDEPENDENT_CODE ON)

if (${LIBNC_STATIC})
  add_library(libncapi
    STATIC
    $<TARGET_OBJECTS:libncapi_objs>
  )
  target_compile_definitions(libncapi PUBLIC "LIBNC_STATIC")
else()
  add_library(libncapi
    SHARED
    $<TARGET_OBJECTS:libncapi_objs>
  )
  target_compile_definitions(libncapi PUBLIC "LIBNC_BUILD")
endif()
set_target_properties(libncapi
  PROPERTIES
  OUTPUT_NAME "libncapi"
  PREFIX ""
  IMPORT_PREFIX ""
  IMPORT_SUFFIX "${CMAKE_STATIC_LIBRARY_SUFFIX}"
)
target_include_directories(libncapi PUBLIC ${LIBNC_INCLUDE})

include(GNUInstallDirs)

install(
  TARGETS libncapi
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)