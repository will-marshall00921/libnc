# libnc -- src\docs\CMakeLists.txt
# Author: Will Marshall
# Created: 12/7/2026, 6:19:56 PM

set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/docs")
set(DOXYGEN_FILE_PATTERNS *.hpp *.md)
set(DOXYGEN_GENERATE_TREEVIEW YES)
set(DOXYGEN_DISABLE_INDEX NO)
set(DOXYGEN_FULL_SIDEBAR YES)
set(DOXYGEN_USE_MDFILE_AS_MAINPAGE "README.md")

doxygen_add_docs(
  libncdocs
  "${LIBNC_INCLUDE}"
  "${LIBNC_README_PATH}"
  ALL
  COMMENT "Building libnc documentation"
)

install(
  DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/docs/"
  TYPE DOC 
)