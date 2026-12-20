# libnc -- src\ncutil\CMakeLists.txt
# Author: Will Marshall
# Created: 12/5/2026, 9:16:09 PM

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_add_resources(RESOURCE_SOURCES ncutil_icons.qrc)
qt_add_executable(ncutil
  main.cpp
  mainwindow.cpp
  mainwindow.ui
  filemanager.cpp
  viewmanager.cpp
  viewmanager.drawnprogram.cpp
  infopanel.cpp
  inspectorvalue.cpp
  inspectorvalue.ui
  colorselector.cpp
  colorselector.ui
  fileinputwidget.cpp
  fileinputwidget.ui
  mergeutility.cpp
  mergeutility.ui
  translateutility.cpp
  translateutility.ui
  ${RESOURCE_SOURCES}
)
qt_wrap_cpp(ncutil
  main.cpp
  mainwindow.hpp
  mainwindow.cpp
  filemanager.hpp
  filemanager.cpp
  viewmanager.hpp
  viewmanager.cpp
  viewmanager.drawnprogram.cpp
  infopanel.hpp
  infopanel.cpp
  inspectorvalue.hpp
  inspectorvalue.cpp
  colorselector.hpp
  colorselector.cpp
  fileinputwidget.cpp
  fileinputwidget.hpp
  mergeutility.cpp
  mergeutility.hpp
  programmanager.hpp
  translateutility.cpp
  translateutility.hpp
)
qt_wrap_ui(ncutil 
  mainwindow.ui 
  colorselector.ui
  fileinputwidget.ui
  mergeutility.ui
  translateutility.ui
  OPTIONS "--no-autoconnection"
)
qt_wrap_ui(ncutil
  inspectorvalue.ui
)
target_include_directories(ncutil PRIVATE ${LIBNC_INCLUDE})
target_link_libraries(ncutil PRIVATE Qt6::Core Qt6::Widgets Qt6::Gui libncapi)
target_compile_options(ncutil PRIVATE "-g")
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