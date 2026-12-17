// libnc -- src\ncutil\main.cpp
// Author: Will Marshall
// Created: 12/6/2026, 9:27:42 PM

#include <QtWidgets/QApplication>
#include "mainwindow.hpp"

int main(int argc, char** argv) {
  QApplication a(argc, argv);
  MainWindow w;
  w.show();
  return a.exec();
}