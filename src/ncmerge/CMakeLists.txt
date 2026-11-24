# libnc -- src\ncmerge\CMakeLists.txt
# Author: Will Marshall
# Created: 11/24/2026, 2:52:46 PM

add_executable(ncmerge
  "main.cpp"
  $<TARGET_OBJECTS:libncapi_objs>
)
target_compile_definitions(ncmerge
  PRIVATE
    "LIBNC_STATIC"
)
target_include_directories(ncmerge PRIVATE "${LIBNC_INCLUDE}")

install(
  TARGETS ncmerge
  RUNTIME DESTINATION bin
)