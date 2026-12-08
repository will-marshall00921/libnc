// libnc -- src\ncutil\filemanager.cpp
// Author: Will Marshall
// Created: 12/5/2026, 9:59:54 PM

#include "filemanager.hpp"

#include <QtWidgets/QMessageBox>
#include <QtCore/QFileInfo>

#include <stdexcept>

FileManager::FileManager(QMainWindow* parent_window) : QObject(nullptr)
                                                     , m_thread { new QThread }
                                                     , m_parent_window { parent_window }
                                                     {
  moveToThread(m_thread);
  m_thread->start();
}

FileManager::~FileManager() noexcept {
  if (m_thread) {
    if (m_thread->isRunning()) {
      m_thread->quit();
      m_thread->wait();
    }
    delete m_thread;
  }
}

void FileManager::loadFile(QString filepath) {
  emit statusMessage(QString("Reading file: ").append(filepath), 0);
  nc::Program program;
  try {
    program = nc::read_program(filepath.toStdString());
  } catch (const std::exception& e) {
    QMessageBox::critical(
      m_parent_window,
      "File Error",
      QString("Failed to load file: ").append(e.what())
    );
    emit statusMessage(QString("Failed to load file: ").append(filepath), 0);
    return;
  }
  QFileInfo info(filepath);
  emit fileLoaded(
    info.baseName(),
    info.absolutePath(),
    program
  );
  emit statusMessage(
    QString("File '").append(filepath)
      .append("' loaded successfully!"), 
    5000
  );
}