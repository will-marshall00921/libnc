// libnc -- src\ncutil\filemanager.hpp
// Author: Will Marshall
// Created: 12/5/2026, 9:49:13 PM

#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include <QtCore/QObject>
#include <QtCore/QMap>
#include <QtCore/QThread>
#include <QtWidgets/QMainWindow>

#include <nc/utility.hpp>

class FileManager : public QObject {
  Q_OBJECT
  QThread* m_thread;
  QMainWindow* m_parent_window;

  public:
    FileManager(QMainWindow* parent_window);

    ~FileManager() noexcept;

  public slots:
    void loadFile(QString filepath);
  
  signals:
    void fileLoaded(QString friendly_name, QString filepath, nc::Program program);
    void statusMessage(QString message, int timeout);
    void fileError(QString message);
    void consoleMessage(QString message);
};

#endif // FILEMANAGER_HPP