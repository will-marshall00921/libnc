// libnc -- src\ncutil\mainwindow.hpp
// Author: Will Marshall
// Created: 12/5/2026, 8:59:25 PM

#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <filemanager.hpp>
#include <viewmanager.hpp>
#include <infopanel.hpp>
#include <programmanager.hpp>
#include <consoledockwidget.hpp>

#include <QtWidgets/QMainWindow>
#include <QtCore/QSettings>
#include <QtCore/QMap>

#include <cstddef>
#include <vector>

namespace Ui {
  class MainWindow;
}

class MainWindow : public QMainWindow {
  Q_OBJECT

  Ui::MainWindow* ui;
  FileManager* m_file_manager;
  ViewManager* m_view_manager;
  QSettings m_settings;
  QMap<QString, InfoPanel*> m_info_panels;
  std::size_t m_panels_shown;

  ProgramManager* m_program_manager;

  ConsoleDockWidget* m_console;

  public:
    MainWindow();

    ~MainWindow() noexcept;

  private slots:
    void onActionExit();
    void onActionOpen();
    void onActionCloseFiles();
    void onActionSave();
    void onActionSaveAs();
    void onActionInspector(bool checked);
    void onActionZoomIn();
    void onActionZoomOut();
    void onActionZoomFit();
    void onActionMerge();
    void onActionTranslate();
    void onActionRotate();
    void onActionMirror();
    void onManualInspectorClosed(bool visible);
    void onActionConsole(bool checked);
    void onManualConsoleClosed(bool visible);
    void onActionCoolingBreaks();

    void onFileManagerFileLoaded(QString friendly_name, QString, nc::Program);
    void onFileManagerFileError(QString message);

    void createInfoPanel(QString friendly_name, QString fpath, const nc::Program& prog);
    void removeInfoPanel(const QString& friendly_name);
    void resetShownPanels();

    void closeFile(const QString& friendly_name);

  private:
    void connectActions();
    void connectStatusBar();
    void connectFileManager();
    void connectConsole();

    void initializeSettings();

};

#endif // MAINWINDOW_HPP