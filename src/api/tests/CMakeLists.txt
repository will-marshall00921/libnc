# libnc -- src\api\tests\CMakeLists.txt
# Author: Will Marshall
# Created: 11/23/2026, 4:21:21 PM

macro(create_test TEST_NAME)
  add_executable("test_${TEST_NAME}"
    "test_${TEST_NAME}.cpp"
    $<TARGET_OBJECTS:libncapi_objs>
  )
  target_include_directories(test_${TEST_NAME} PRIVATE "${LIBNC_INCLUDE}")
  add_test(NAME test_${TEST_NAME} COMMAND "test_${TEST_NAME}")
  target_compile_definitions(test_${TEST_NAME} PRIVATE "LIBNC_STATIC")
endmacro()

create_test(param_init_and_check)
create_test(code_init_and_check)
create_test(block_parse)
create_test(read_program)
create_test(translate_program)
add_custom_command(
  TARGET test_read_program POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/test_program.nc"
          "${CMAKE_CURRENT_BINARY_DIR}/test_program.nc"
)