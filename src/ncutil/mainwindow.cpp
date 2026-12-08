// libnc -- src\ncutil\mainwindow.cpp
// Author: Will Marshall
// Created: 12/5/2026, 9:23:49 PM

#include "mainwindow.hpp"
#include "ui_mainwindow.h"

#include <QtWidgets/QApplication>
#include <QtCore/QMetaObject>
#include <QtWidgets/QFileDialog>
#include <QtCore/QStandardPaths>

MainWindow::MainWindow() : QMainWindow(nullptr)
                         , ui { new Ui::MainWindow }
                         , m_file_manager { new FileManager(this) }
                         , m_settings("WMAudio", "ncutil", this)
                         {
  this->initializeSettings();
  ui->setupUi(this);
  this->connectActions();
  this->connectStatusBar();
}

MainWindow::~MainWindow() noexcept {
  if (ui) {
    delete ui;
  }
}

void MainWindow::onActionClose() {
  QApplication::exit();
}

void MainWindow::onActionOpen() {
  // TODO: Continue from here, needs to get filepath to open and then queue the open slot in FileManager
  QString target_path = QFileDialog::getOpenFileName(
    this,
    "Open File",
    m_settings.value("RecentOpenDirectory").toString(),
    QString("GCode (*.nc *.gcode);;All Files (*)")
  );
  if (target_path.isEmpty()) { return; }
  QMetaObject::invokeMethod(
    m_file_manager,
    &FileManager::loadFile,
    Qt::QueuedConnection,
    target_path
  );
}

void MainWindow::onActionSave() {}

void MainWindow::onActionSaveAs() {}

void MainWindow::onActionInspector(bool checked) {
  ui->inspectorDockWidget->setVisible(checked);
}

void MainWindow::connectActions() {
  #define ACTIONS \
    X(Close)      \
    X(Open)       \
    X(Save)       \
    X(SaveAs)     

  #define X(action_name)        \
  connect(                      \
    ui->action##action_name ,   \
    &QAction::triggered,        \
    this,                       \
    &onAction##action_name      \
  );
  
  ACTIONS

  #undef X
  
  #define CHECKABLE_ACTIONS \
    X(Inspector)
  
  #define X(action_name)        \
    connect(                    \
      ui->action##action_name,  \
      &QAction::triggered,      \
      this,                     \
      &onAction##action_name    \
    );

  CHECKABLE_ACTIONS

  #undef X
}

void MainWindow::connectStatusBar() {
  #define STATUS_EMITTING_OBJECTS   \
    X(FileManager, m_file_manager)

  #define X(object_name, instance_pointer)  \
    connect(                                \
      instance_pointer,                     \
      &object_name::statusMessage,          \
      ui->statusBar,                        \
      &QStatusBar::showMessage              \
    );
  
  STATUS_EMITTING_OBJECTS
  
  #undef X
}

void MainWindow::initializeSettings() {
  if (!m_settings.contains("RecentOpenDirectory")) {
    m_settings.setValue("RecentOpenDirectory", QApplication::applicationDirPath());
  }
  if (!m_settings.contains("RecentSaveDirectory")) {
    m_settings.setValue(
      "RecentSaveDirectory", 
      QStandardPaths::writableLocation(QStandardPaths::StandardLocation::DocumentsLocation)
    );
  }
}