// libnc -- src\ncutil\mainwindow.cpp
// Author: Will Marshall
// Created: 12/5/2026, 9:23:49 PM

#include "mainwindow.hpp"
#include "ui_mainwindow.h"
#include "mergeutility.hpp"
#include "translateutility.hpp"
#include "rotateutility.hpp"
#include "mirrorutility.hpp"
#include "coolingbreakutility.hpp"

#include <QtWidgets/QApplication>
#include <QtCore/QMetaObject>
#include <QtWidgets/QFileDialog>
#include <QtCore/QStandardPaths>
#include <QtCore/QFileInfo>
#include <QtCore/QSignalBlocker>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QListWidget>
#include <QtCore/QDir>
#include <QtWidgets/QMessageBox>

MainWindow::MainWindow() : QMainWindow(nullptr)
                         , ui { new Ui::MainWindow }
                         , m_file_manager { new FileManager(this) }
                         , m_view_manager { new ViewManager }
                         , m_settings("WMAudio", "ncutil", this)
                         , m_program_manager { new ProgramManager(this) }
                         , m_console { new ConsoleDockWidget(this) }
                         {
  ui->setupUi(this);
  this->initializeSettings();
  m_view_manager->assignView(ui->graphicsView);
  m_console->setAllowedAreas(Qt::BottomDockWidgetArea);
  m_console->setFeatures(QDockWidget::DockWidgetClosable);
  this->setCorner(Qt::BottomLeftCorner, Qt::LeftDockWidgetArea);
  this->addDockWidget(Qt::BottomDockWidgetArea, m_console);
  this->connectActions();
  this->connectStatusBar();
  this->connectFileManager();
  this->connectConsole();
  m_console->showMessageAtBottom(QString("Welcome to ncutil!"));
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
  if (m_program_manager != nullptr) {
    delete m_program_manager;
  }
  if (m_file_manager != nullptr) {
    delete m_file_manager;
  }
  if (m_view_manager != nullptr) {
    delete m_view_manager;
  }
  if (ui) {
    // NOTE: Since all the InfoPanels are owned by the ui at this stage, no need to explicitly delete them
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

void MainWindow::onActionSave() {
  QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();
  if (selections.isEmpty()) { return; }
  for (auto item : selections) {
    const QString& selection_text = item->text();
    const QString selected_file = selection_text + QString(".nc");
    QDir save_dir(m_settings.value("RecentOpenDirectory").toString());
    const QString save_path = save_dir.filePath(selected_file);
    if (
      nc::write_program(
        save_path.toStdString(), 
        m_program_manager->get_entry(m_program_manager->index_of_entry(selection_text)).program
      )
    ) {
      QString message = "Wrote file: '";
      message.append(save_path)
        .append("'!");
      ui->statusBar->showMessage(message, 10000);
    }
  }
}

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

#define CONNECT_UTILITY(utility_ptr, utility_class)                             \
  connect(                                                                      \
    utility_ptr,                                                                \
    &utility_class::programCreated,                                             \
    this,                                                                       \
    &MainWindow::onFileManagerFileLoaded                                        \
  );                                                                            \
  connect(                                                                      \
    utility_ptr,                                                                \
    &utility_class::requestProgramClose,                                        \
    this,                                                                       \
    &MainWindow::closeFile                                                      \
  );                                                                            \
  connect(                                                                      \
    utility_ptr,                                                                \
    &utility_class::statusMessage,                                              \
    ui->statusBar,                                                              \
    &QStatusBar::showMessage                                                    \
  );                                                                            \
  connect(                                                                      \
    utility_ptr,                                                                \
    &utility_class::consoleMessage,                                             \
    m_console,                                                                  \
    &ConsoleDockWidget::showMessageAtBottom                                     \
  )

void MainWindow::onActionMerge() {
  QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();
  MergeUtility* merge_utility = nullptr;
  if (selections.isEmpty()) { 
    merge_utility = new MergeUtility(
      m_program_manager,
      {},
      this
    );
  } else {
    std::vector<MergeUtility::GuiMergeEntry> inputs(selections.size(), MergeUtility::GuiMergeEntry());
    for (int i = 0 ; i < selections.size() ; ++i) {
      auto& input = inputs[i];
      input.friendly_name = selections[i]->text();
    }
    merge_utility = new MergeUtility(
      m_program_manager,
      inputs,
      this
    );
  }
  merge_utility->setAttribute(Qt::WA_DeleteOnClose);
  merge_utility->setModal(true);
  CONNECT_UTILITY(merge_utility, MergeUtility);
  merge_utility->open();
}

#define SIMPLE_UTILITY_ACTIONS                                                  \
  X(Translate)                                                                  \
  X(Rotate)                                                                     \
  X(Mirror)                                                                     \
  X(CoolingBreaks)
#define X(action_name_base)                                                     \
  void MainWindow::onAction##action_name_base() {                               \
    QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();   \
    action_name_base##Utility* utility_ptr = new action_name_base##Utility(     \
      m_program_manager,                                                        \
      (selections.isEmpty()) ? ("") : (selections.back()->text()),              \
      this                                                                      \
    );                                                                          \
    utility_ptr->setAttribute(Qt::WA_DeleteOnClose);                            \
    utility_ptr->setModal(true);                                                \
    CONNECT_UTILITY(utility_ptr, action_name_base##Utility);                    \
    utility_ptr->open();                                                        \
  }
SIMPLE_UTILITY_ACTIONS
#undef X

// void MainWindow::onActionTranslate() {
//   QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();
//   TranslateUtility* translate_utility = new TranslateUtility(
//     m_program_manager,
//     (selections.isEmpty()) ? ("") : (selections.back()->text()),
//     this
//   );
//   translate_utility->setAttribute(Qt::WA_DeleteOnClose);
//   translate_utility->setModal(true);
//   connect(
//     translate_utility,
//     &TranslateUtility::programCreated,
//     this,
//     &onFileManagerFileLoaded
//   );
//   connect(
//     translate_utility,
//     &TranslateUtility::requestProgramClose,
//     this,
//     &closeFile
//   );
//   connect(
//     translate_utility,
//     &TranslateUtility::statusMessage,
//     ui->statusBar,
//     &QStatusBar::showMessage
//   );
//   translate_utility->open();
// }

// void MainWindow::onActionRotate() {
//   QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();
//   RotateUtility* rotate_utility = new RotateUtility(
//     m_program_manager,
//     (selections.isEmpty()) ? ("") : (selections.back()->text()),
//     this
//   );
//   rotate_utility->setAttribute(Qt::WA_DeleteOnClose);
//   rotate_utility->setModal(true);
//   connect(
//     rotate_utility,
//     &RotateUtility::programCreated,
//     this,
//     &onFileManagerFileLoaded
//   );
//   connect(
//     rotate_utility,
//     &RotateUtility::requestProgramClose,
//     this,
//     &closeFile
//   );
//   connect(
//     rotate_utility,
//     &RotateUtility::statusMessage,
//     ui->statusBar,
//     &QStatusBar::showMessage
//   );
//   rotate_utility->open();
// }

// void MainWindow::onActionMirror() {
//   QList<QListWidgetItem*> selections = ui->fileListWidget->selectedItems();
//   MirrorUtility* mirror_utility = new MirrorUtility(
//     m_program_manager,
//     (selections.isEmpty()) ? ("") : (selections.back()->text()),
//     this
//   );
//   mirror_utility->setAttribute(Qt::WA_DeleteOnClose);
//   mirror_utility->setModal(true);
//   connect(
//     mirror_utility,
//     &MirrorUtility::programCreated,
//     this,
//     &onFileManagerFileLoaded
//   );
//   connect(
//     mirror_utility,
//     &MirrorUtility::requestProgramClose,
//     this,
//     &closeFile
//   );
//   connect(
//     mirror_utility,
//     &MirrorUtility::statusMessage,
//     ui->statusBar,
//     &QStatusBar::showMessage
//   );
//   mirror_utility->open();
// }

void MainWindow::onManualInspectorClosed(bool visible) {
  if (visible) { return; }
  QSignalBlocker check_state_blocker(ui->actionInspector);
  ui->actionInspector->setChecked(false);
}

void MainWindow::onActionConsole(bool checked) {
  QSignalBlocker visibility_state_blocker(*m_console);
  m_console->setVisible(checked);
}

void MainWindow::onManualConsoleClosed(bool visible) {
  if (visible) { return; }
  QSignalBlocker check_state_blocker(ui->actionConsole);
  ui->actionConsole->setChecked(false);
}

void MainWindow::onFileManagerFileLoaded(QString friendly_name, QString fpath, nc::Program prog) {
  QString final_friendly_name = friendly_name;
  int copy_count = 0;
  while (m_info_panels.contains(final_friendly_name)) { 
    final_friendly_name = (
      friendly_name 
      + QString("_").append(QString::number(++copy_count))
    ); 
  }
  m_program_manager->addEntry(final_friendly_name, prog);
  ui->fileListWidget->addItem(final_friendly_name);
  createInfoPanel(final_friendly_name, fpath, prog);
  m_view_manager->loadProgram(final_friendly_name, fpath, prog);
}

void MainWindow::onFileManagerFileError(QString message) {
  QMessageBox::critical(
    this,
    "File Error",
    message
  );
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
  m_program_manager->removeEntry(friendly_name);
  m_view_manager->closeProgram(friendly_name);
  removeInfoPanel(friendly_name);
}

void MainWindow::connectActions() {
  #define ACTIONS                                                               \
    X(Exit)                                                                     \
    X(Open)                                                                     \
    X(CloseFiles)                                                               \
    X(Save)                                                                     \
    X(SaveAs)                                                                   \
    X(ZoomIn)                                                                   \
    X(ZoomOut)                                                                  \
    X(ZoomFit)                                                                  \
    X(Merge)                                                                    \
    X(Translate)                                                                \
    X(Rotate)                                                                   \
    X(Mirror)                                                                   \
    X(CoolingBreaks)

  #define X(action_name)                                                        \
  connect(                                                                      \
    ui->action##action_name ,                                                   \
    &QAction::triggered,                                                        \
    this,                                                                       \
    &onAction##action_name                                                      \
  );
  
  ACTIONS

  #undef X
  
  #define CHECKABLE_ACTIONS \
    X(Inspector)            \
    X(Console)
  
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
  connect(
    m_console,
    &ConsoleDockWidget::visibilityChanged,
    this,
    &onManualConsoleClosed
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
  connect(
    m_file_manager,
    FileManager::fileError,
    this,
    &onFileManagerFileError
  );
}

void MainWindow::connectConsole() {
  #define CONSOLE_LOG_OBJECTS                                                   \
    X(m_file_manager, FileManager)                                              \
    X(m_view_manager, ViewManager)                                              
  #define X(object_ptr, class)                                                  \
    connect(                                                                    \
      object_ptr,                                                               \
      &class::consoleMessage,                                                   \
      m_console,                                                                \
      &ConsoleDockWidget::showMessageAtBottom                                   \
    );
  CONSOLE_LOG_OBJECTS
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