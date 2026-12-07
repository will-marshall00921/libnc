# libnc -- src\ncutil\CMakeLists.txt
# Author: Will Marshall
# Created: 12/5/2026, 9:16:09 PM

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_add_executable(ncutil
  main.cpp
  mainwindow.cpp
  filemanager.cpp
)
qt_wrap_cpp(ncutil
  main.cpp
  mainwindow.hpp
  mainwindow.cpp
  filemanager.hpp
  filemanager.cpp
)
qt_wrap_ui(ncutil mainwindow.ui OPTIONS "--no-autoconnection")