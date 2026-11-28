# libnc -- src\ncrotate\CMakeLists.txt
# Author: Will Marshall
# Created: 11/27/2026, 9:12:50 PM

add_executable(ncrotate
  "main.cpp"
  $<TARGET_OBJECTS:libncapi_objs>
)
target_compile_definitions(ncrotate
  PRIVATE
    "LIBNC_STATIC"
)
target_include_directories(ncrotate PRIVATE ${LIBNC_INCLUDE})

install(
  TARGETS ncrotate
  RUNTIME DESTINATION bin
)