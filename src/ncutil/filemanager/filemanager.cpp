// libnc -- src\ncutil\filemanager.cpp
// Author: Will Marshall
// Created: 12/5/2026, 9:59:54 PM

#include "filemanager.hpp"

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
  QString message = QString("Reading file: ").append(filepath);
  emit statusMessage(message, 0);
  emit consoleMessage(message);
  nc::Program program;
  try {
    program = nc::read_program(filepath.toStdString());
  } catch (const std::exception& e) {
    message = QString("Failed to load file '").append(filepath).append("'");
    const QString verbose_message = (message + QString(": ").append(e.what()));
    emit fileError(verbose_message);
    emit statusMessage(message, 30000);
    emit consoleMessage(verbose_message);
    return;
  }
  message = QString("File '").append(filepath).append("' read successfully!");
  emit consoleMessage(message);
  QFileInfo info(filepath);
  emit fileLoaded(
    info.baseName(),
    info.absolutePath(),
    program
  );
  emit statusMessage(
    message, 
    30000
  );
}