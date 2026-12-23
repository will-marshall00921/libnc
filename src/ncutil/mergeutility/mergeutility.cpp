// libnc -- src\ncutil\mergeutility.cpp
// Author: Will Marshall
// Created: 12/16/2026, 7:57:13 PM

#include "mergeutility.hpp"
#include "ui_mergeutility.h"

#include <nc/program_merger.hpp>

#include <QtWidgets/QVBoxLayout>

MergeUtility::MergeUtility(
  const ProgramManager* manager,
  const std::vector<GuiMergeEntry>& inputs,
  QWidget* parent
) : QDialog(parent)
  , m_program_manager { manager }
  , m_possible_entries_cache { (manager != nullptr) ? (manager->entry_list()) : (QStringList()) }
  , m_should_close_sources { false }
  , ui { new Ui::MergeUtility }
  {
  ui->setupUi(this);
  if (!inputs.empty()) {
    QVBoxLayout* input_layout = qobject_cast<QVBoxLayout*>(ui->inputsScrollArea->widget()->layout());
    m_input_widgets = std::vector<FileInputWidget*>(inputs.size(), nullptr);
    for (int i = (inputs.size() - 1) ; i >= 0 ; --i) {
      const GuiMergeEntry& entry = inputs[i];
      FileInputWidget* entry_widget = new FileInputWidget(
        i,
        m_possible_entries_cache,
        this
      );
      entry_widget->setSelectedName(entry.friendly_name);
      entry_widget->setRepeatCount(entry.repeat_count);
      input_layout->insertWidget(0, entry_widget);
      connect(
        entry_widget,
        &FileInputWidget::requestRemoval,
        this,
        &onFileInputWidgetRequestRemoval
      );
      m_input_widgets[i] = entry_widget;
    }
  }
  connect(
    ui->addInputButton,
    &QToolButton::clicked,
    this,
    &onAddInputButtonClicked
  );
  connect(
    ui->closeSourcesCheckBox,
    &QCheckBox::toggled,
    this,
    &onCloseSourcesCheckBoxToggled
  );
  connect(
    ui->outputLineEdit,
    &QLineEdit::textEdited,
    this,
    &onOutputLineEditTextChanged
  );
  connect(
    ui->buttonBox,
    &QDialogButtonBox::accepted,
    this,
    &onButtonBoxAccepted
  );
  connect(
    ui->buttonBox,
    &QDialogButtonBox::rejected,
    this,
    &onButtonBoxRejected
  );
}

MergeUtility::~MergeUtility() noexcept {
  // NOTE: This handles destroying the FileInputWidgets since they are owned by the ui
  if (ui) { delete ui; }
}

void MergeUtility::onAddInputButtonClicked() {
  QVBoxLayout* input_layout = static_cast<QVBoxLayout*>(ui->inputsScrollArea->widget()->layout());
  const int layout_index = static_cast<int>(m_input_widgets.size());
  FileInputWidget* entry_widget = new FileInputWidget(layout_index, m_possible_entries_cache, this);
  input_layout->insertWidget(layout_index, entry_widget);
  connect(
    entry_widget,
    &FileInputWidget::requestRemoval,
    this,
    &onFileInputWidgetRequestRemoval
  );
  m_input_widgets.push_back(entry_widget);
}

void MergeUtility::onCloseSourcesCheckBoxToggled(bool checked) {
  m_should_close_sources = checked;
}

void MergeUtility::onOutputLineEditTextChanged(const QString& text) {
  m_output_name = text;
}

void MergeUtility::onButtonBoxAccepted() {
  // TODO: Figure out how to make it more clear you can't accept without a output name
  if (ui->outputLineEdit->text().isEmpty()) { 
    QString message("No output name specified! Aborting merge...");
    emit consoleMessage(message);
    return; 
  }
  mergeSelections();
  if (m_should_close_sources) {
    for (auto input_widget : m_input_widgets) {
      if (input_widget == nullptr) { continue; }
      emit requestProgramClose(input_widget->selectedName());
    }
  }
  this->close();
}

void MergeUtility::onButtonBoxRejected() {
  this->close();
}

void MergeUtility::onFileInputWidgetRequestRemoval(int index) {
  if (index >= m_input_widgets.size()) { return; }
  QVBoxLayout* input_layout = static_cast<QVBoxLayout*>(ui->inputsScrollAreaWidgetContents->layout());
  auto removed_item = input_layout->takeAt(index);
  delete removed_item;
  delete m_input_widgets[index];
  m_input_widgets[index] = nullptr;
  m_input_widgets.erase(m_input_widgets.begin() + index);
  for (; index < m_input_widgets.size() ; ++index) {
    m_input_widgets[index]->decrementLayoutIndex();
  }
}

void MergeUtility::mergeSelections() {
  if (m_program_manager == nullptr) { return; }
  nc::ProgramMerger merger;
  const QString output_name = ui->outputLineEdit->text();
  int merged_count = 0;
  int merged_repeated_count = 0;
  QString message("Starting merge...");
  emit consoleMessage(message);
  for (const auto input_widget : m_input_widgets) {
    const QString& input_name = input_widget->selectedName();
    const auto entry_index = m_program_manager->index_of_entry(input_name);
    if (entry_index != ProgramManager::npos) {
      const std::size_t repeat_count = static_cast<std::size_t>(input_widget->repeatCount());
      merger.append(m_program_manager->get_entry(entry_index).program, repeat_count);
      message = QString("Program '")
        .append(input_name)
        .append("' will be repeated ")
        .append(QString::number(repeat_count))
        .append(" time(s)!");
      emit consoleMessage(message);
      ++merged_count;
      if (repeat_count > 1) { merged_repeated_count += (repeat_count - 1); }
    }
  }
  const nc::Program merged = merger.merge();
  message = QString("Merged ")
    .append(QString::number(merged_count))
    .append(" files (")
    .append(QString::number(merged_repeated_count))
    .append(" repeats) -> ")
    .append(output_name);
  emit consoleMessage(message);
  emit statusMessage(message, 30000);
  emit programCreated(output_name, "", merged);
}