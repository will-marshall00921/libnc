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
)
qt_wrap_ui(ncutil 
  mainwindow.ui 
  colorselector.ui
  fileinputwidget.ui
  mergeutility.ui
  OPTIONS "--no-autoconnection"
)
qt_wrap_ui(ncutil
  inspectorvalue.ui
)
target_include_directories(ncutil PRIVATE ${LIBNC_INCLUDE})
target_link_libraries(ncutil PRIVATE Qt6::Core Qt6::Widgets Qt6::Gui libncapi)