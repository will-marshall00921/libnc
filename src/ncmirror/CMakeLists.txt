# libnc -- src\ncmirror\CMakeLists.txt
# Author: Will Marshall
# Created: 12/26/2026, 8:09:01 PM

add_executable(ncmirror
  main.cpp
  $<TARGET_OBJECTS:libncapi_objs>
)
target_compile_definitions(ncmirror
  PRIVATE
    "LIBNC_STATIC"
)
target_include_directories(ncmirror PRIVATE ${LIBNC_INCLUDE})

install(
  TARGETS ncmirror
  RUNTIME DESTINATION bin
)