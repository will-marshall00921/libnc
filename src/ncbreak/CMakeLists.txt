# libnc -- src\ncbreak\CMakeLists.txt
# Author: Will Marshall
# Created: 12/7/2026, 5:08:17 PM

add_executable(ncbreak
  "main.cpp"
  $<TARGET_OBJECTS:libncapi_objs>
)
target_compile_definitions(ncbreak
  PRIVATE
    "LIBNC_STATIC"
)
target_include_directories(ncbreak PRIVATE "${LIBNC_INCLUDE}")

install(
  TARGETS ncbreak
  RUNTIME DESTINATION bin
)