// libnc -- src\ncutil\mainwindow.cpp
// Author: Will Marshall
// Created: 12/5/2026, 9:23:49 PM

#include "mainwindow.hpp"
#include "ui_mainwindow.h"

#include <QtWidgets/QApplication>
#include <QtCore/QMetaObject>
#include <QtWidgets/QFileDialog>
#include <QtCore/QStandardPaths>
#include <QtCore/QFileInfo>
#include <QtCore/QSignalBlocker>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QListWidget>

MainWindow::MainWindow() : QMainWindow(nullptr)
                         , ui { new Ui::MainWindow }
                         , m_file_manager { new FileManager(this) }
                         , m_view_manager { new ViewManager }
                         , m_settings("WMAudio", "ncutil", this)
                         {
  this->initializeSettings();
  ui->setupUi(this);
  m_view_manager->assignView(ui->graphicsView);
  this->connectActions();
  this->connectStatusBar();
  this->connectFileManager();
  this->connectFileManagerToViewManager();
  connect(
    ui->fileListWidget,
    &QListWidget::itemSelectionChanged,
    this,
    [&]() {
      QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();
      if (selections.isEmpty()) { 
        resetShownPanels();
        return; 
      }
      if (m_panels_shown > 0) { resetShownPanels(); }
      QVBoxLayout* inspector_layout = static_cast<QVBoxLayout*>(ui->inspectorScrollAreaContentsWidget->layout());
      for (QListWidgetItem* selection : selections) {
        auto it = m_info_panels.find(selection->text());
        if (it != m_info_panels.end()) {
          inspector_layout->insertWidget(1, *it);
          (*it)->show();
        }
      }
    }
  );
}

MainWindow::~MainWindow() noexcept {
  if (ui) {
    delete ui;
  }
}

void MainWindow::onActionExit() {
  QApplication::exit();
}

void MainWindow::onActionOpen() {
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
  QFileInfo file_info(target_path);
  m_settings.setValue("RecentOpenDirectory", file_info.absolutePath());
}

void MainWindow::onActionCloseFiles() {
  auto selections = ui->fileListWidget->selectedItems();
  for (auto selection : selections) {
    const QString selection_text = selection->text();
    closeFile(selection_text);
  }
}

void MainWindow::onActionSave() {}

void MainWindow::onActionSaveAs() {}

void MainWindow::onActionInspector(bool checked) {
  QSignalBlocker visibility_state_blocker(*ui->inspectorDockWidget);
  ui->inspectorDockWidget->setVisible(checked);
}

void MainWindow::onActionZoomIn() {
  m_view_manager->zoomInStep();
}

void MainWindow::onActionZoomOut() {
  m_view_manager->zoomOutStep();
}

void MainWindow::onActionZoomFit() {
  m_view_manager->fitView();
}

void MainWindow::onManualInspectorClosed(bool visible) {
  if (visible) { return; }
  QSignalBlocker check_state_blocker(ui->actionInspector);
  ui->actionInspector->setChecked(false);
}

void MainWindow::onFileManagerFileLoaded(QString friendly_name, QString fpath, const nc::Program& prog) {
  QString final_friendly_name = friendly_name;
  int copy_count = 0;
  while (m_info_panels.contains(final_friendly_name)) { 
    final_friendly_name = (
      friendly_name 
      + QString("_").append(QString::number(++copy_count))
    ); 
  }
  ui->fileListWidget->addItem(final_friendly_name);
  createInfoPanel(final_friendly_name, fpath, prog);
}

void MainWindow::createInfoPanel(QString friendly_name, QString fpath, const nc::Program& prog) {
  InfoPanel* info_panel = new InfoPanel(this);
  info_panel->addInspectorValue(QString("Filepath"), fpath);
  info_panel->addInspectorValue(QString("Name"), friendly_name);
  info_panel->addInspectorValue(QString("Line Count"), prog.size());
  m_info_panels.insert(friendly_name, info_panel);
  connect(
    info_panel,
    &InfoPanel::rapidColorChanged,
    m_view_manager,
    [&, friendly_name](int r, int g, int b) {
      m_view_manager->updateRapidColor(friendly_name, QColor(r, g, b));
    }
  );
  connect(
    info_panel,
    &InfoPanel::cutColorChanged,
    m_view_manager,
    [&, friendly_name](int r, int g, int b) {
      m_view_manager->updateCutColor(friendly_name, QColor(r, g, b));
    }
  );
}

void MainWindow::removeInfoPanel(const QString& friendly_name) {
  QVBoxLayout* vboxlayout = static_cast<QVBoxLayout*>(ui->inspectorContentsWidget->layout());
  InfoPanel* info_panel = m_info_panels.take(friendly_name);
  if ((info_panel == static_cast<InfoPanel*>(0)) || (info_panel == nullptr)) {
    return;
  }
  vboxlayout->removeWidget(info_panel);
  delete info_panel;
}

void MainWindow::resetShownPanels() {
  QVBoxLayout* vboxlayout = static_cast<QVBoxLayout*>(ui->inspectorContentsWidget->layout());
  for (auto [key, value] : m_info_panels.asKeyValueRange()) {
    vboxlayout->removeWidget(value);
    value->hide();
  }
}

void MainWindow::closeFile(const QString& friendly_name) {
  QList<QListWidgetItem*> found_items = ui->fileListWidget->findItems(friendly_name, Qt::MatchExactly);
  if (!found_items.isEmpty()) { 
    QListWidgetItem* found_item = found_items.front();
    int item_index = ui->fileListWidget->indexFromItem(found_item).row();
    found_item = ui->fileListWidget->takeItem(item_index);
    delete found_item;
  }
  m_view_manager->closeProgram(friendly_name);
  removeInfoPanel(friendly_name);
}

void MainWindow::connectActions() {
  #define ACTIONS \
    X(Exit)       \
    X(Open)       \
    X(CloseFiles) \
    X(Save)       \
    X(SaveAs)     \
    X(ZoomIn)     \
    X(ZoomOut)    \
    X(ZoomFit)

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

  connect(
    ui->inspectorDockWidget,
    &QDockWidget::visibilityChanged,
    this,
    &onManualInspectorClosed
  );
}

void MainWindow::connectStatusBar() {
  #define STATUS_EMITTING_OBJECTS   \
    X(FileManager, m_file_manager)  \
    X(ViewManager, m_view_manager)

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

void MainWindow::connectFileManager() {
  connect(
    m_file_manager,
    FileManager::fileLoaded,
    this,
    &onFileManagerFileLoaded
  );
}

void MainWindow::connectFileManagerToViewManager() {
  connect(
    m_file_manager,
    &FileManager::fileLoaded,
    m_view_manager,
    [this](QString friendly_name, QString fpath, const nc::Program& program) {
      // NOTE: Removing this to temporarily allow more than one program to display
      // 
      // m_view_manager->clearProgram();
      
      m_view_manager->loadProgram(friendly_name, fpath, program);
    },
    Qt::QueuedConnection
  );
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