# libnc -- src\nctranslate\CMakeLists.txt
# Author: Will Marshall
# Created: 11/24/2026, 6:28:33 PM

add_executable(nctranslate
  "main.cpp"
  $<TARGET_OBJECTS:libncapi_objs>
)
target_compile_definitions(nctranslate PRIVATE "LIBNC_STATIC")
target_include_directories(nctranslate PRIVATE "${LIBNC_INCLUDE}")

install(
  TARGETS nctranslate
  RUNTIME DESTINATION bin
)