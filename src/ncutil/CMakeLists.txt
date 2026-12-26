# libnc -- src\ncutil\CMakeLists.txt
# Author: Will Marshall
# Created: 12/5/2026, 9:16:09 PM

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_subdirectory(
  "filemanager"
  "${CMAKE_CURRENT_BINARY_DIR}/filemanager"
)

add_subdirectory(
  "viewmanager"
  "${CMAKE_CURRENT_BINARY_DIR}/viewmanager"
)

add_subdirectory(
  "infopanel"
  "${CMAKE_CURRENT_BINARY_DIR}/infopanel"
)

add_subdirectory(
  "programmanager"
  "${CMAKE_CURRENT_BINARY_DIR}/programmanager"
)

add_subdirectory(
  "mergeutility"
  "${CMAKE_CURRENT_BINARY_DIR}/mergeutility"
)

add_subdirectory(
  "translateutility"
  "${CMAKE_CURRENT_BINARY_DIR}/translateutility"
)

add_subdirectory(
  "rotateutility"
  "${CMAKE_CURRENT_BINARY_DIR}/rotateutility"
)

add_subdirectory(
  "mirrorutility"
  "${CMAKE_CURRENT_BINARY_DIR}/mirrorutility"
)

add_subdirectory(
  "consoledockwidget"
  "${CMAKE_CURRENT_BINARY_DIR}/consoledockwidget"
)

add_subdirectory(
  "breakutility"
  "${CMAKE_CURRENT_BINARY_DIR}/breakutility"
)

qt_add_resources(RESOURCE_SOURCES ncutil_icons.qrc)
qt_add_executable(ncutil
  main.cpp
  mainwindow.cpp
  ${RESOURCE_SOURCES}
)
qt_wrap_cpp(ncutil
  mainwindow.hpp
  mainwindow.cpp
)
qt_add_ui(ncutil
  SOURCES
    mainwindow.ui
  OPTIONS "--no-autoconnection"
)
target_include_directories(ncutil PRIVATE ${LIBNC_INCLUDE})
target_link_libraries(ncutil 
  PRIVATE 
    Qt6::Core Qt6::Widgets Qt6::Gui 
    libncapi
    ncutil_filemanager
    ncutil_infopanel
    ncutil_mergeutility
    ncutil_programmanager
    ncutil_translateutility
    ncutil_viewmanager
    ncutil_rotateutility
    ncutil_mirrorutility
    ncutil_console
    ncutil_breakutility
)
target_compile_options(ncutil PRIVATE "-g")
# TODO: Cleanup from debugging
# set_target_properties(ncutil
#   PROPERTIES
#     WIN32_EXECUTABLE TRUE
# )
qt_generate_deploy_script(
  OUTPUT_SCRIPT DEPLOY_NCUTIL_SCRIPT
  TARGET ncutil
  CONTENT "
    qt_deploy_runtime_dependencies(
        BIN_DIR \"${CMAKE_INSTALL_PREFIX}/ncutil\"
        LIB_DIR \"${CMAKE_INSTALL_PREFIX}/ncutil\"
        PLUGINS_DIR \"${CMAKE_INSTALL_PREFIX}/ncutil\"
        EXECUTABLE \"${CMAKE_INSTALL_PREFIX}/ncutil/$<TARGET_FILE_NAME:ncutil>\"
        GENERATE_QT_CONF
    )
  "
)
install(
  TARGETS ncutil
  RUNTIME DESTINATION "ncutil"
)
install(
  SCRIPT ${DEPLOY_NCUTIL_SCRIPT}
  WORKING_DIRECTORY "${CMAKE_INSTALL_PREFIX}/ncutil"
)
install(
  FILES $<TARGET_RUNTIME_DLLS:ncutil>
  DESTINATION "ncutil"
)