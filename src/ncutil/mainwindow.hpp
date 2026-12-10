// libnc -- src\ncutil\mainwindow.hpp
// Author: Will Marshall
// Created: 12/5/2026, 8:59:25 PM

#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include "filemanager.hpp"
#include "viewmanager.hpp"

#include <QtWidgets/QMainWindow>
#include <QtCore/QSettings>

namespace Ui {
  class MainWindow;
}

class MainWindow : public QMainWindow {
  Q_OBJECT

  Ui::MainWindow* ui;
  FileManager* m_file_manager;
  ViewManager* m_view_manager;
  QSettings m_settings;

  public:
    MainWindow();

    ~MainWindow() noexcept;

  private slots:
    void onActionClose();
    void onActionOpen();
    void onActionSave();
    void onActionSaveAs();
    void onActionInspector(bool checked);
    void onManualInspectorClosed(bool visible);

    void onFileManagerFileLoaded(QString friendly_name, QString, nc::Program);

  private:
    void connectActions();
    void connectStatusBar();
    void connectFileManager();
    void connectFileManagerToViewManager();

    void initializeSettings();

};

#endif // MAINWINDOW_HPP