// libnc -- src\ncutil\translateutility.cpp
// Author: Will Marshall
// Created: 12/18/2026, 5:58:35 PM

#include "translateutility.hpp"
#include "ui_translateutility.h"

#include <QtCore/QSignalBlocker>

#define DX_INDEX 0
#define DY_INDEX 1
#define DZ_INDEX 2

TranslateUtility::TranslateUtility(
  const ProgramManager* manager,
  const QString& selected,
  QWidget* parent
) : QDialog(parent)
  , ui { new Ui::TranslateUtility }
  , m_target_name { selected }
  , m_offsets { 0.0, 0.0, 0.0 }
  , m_move_copy { false }
  , m_program_manager { manager }
  , m_possible_entries_cache { (manager != nullptr) ? (manager->entry_list()) : (QStringList()) } {
  ui->setupUi(this);
  ui->targetComboBox->addItems(m_possible_entries_cache);
  if (m_target_name.isEmpty()) {
    m_target_name = ui->targetComboBox->currentText();
  } else {
    ui->targetComboBox->setCurrentText(m_target_name);
  }
  connect(
    ui->dXResetButton,
    &QToolButton::clicked,
    this,
    &onDXResetButtonClicked
  );
  connect(
    ui->dXSpinBox,
    &QDoubleSpinBox::valueChanged,
    this,
    &onDXSpinBoxValueChanged
  );
  connect(
    ui->dYResetButton,
    &QToolButton::clicked,
    this,
    &onDYResetButtonClicked
  );
  connect(
    ui->dYSpinBox,
    &QDoubleSpinBox::valueChanged,
    this,
    &onDYSpinBoxValueChanged
  );
  connect(
    ui->dZResetButton,
    &QToolButton::clicked,
    this,
    &onDZResetButtonClicked
  );
  connect(
    ui->dZSpinBox,
    &QDoubleSpinBox::valueChanged,
    this,
    &onDZSpinBoxValueChanged
  );
  connect(
    ui->targetComboBox,
    &QComboBox::currentTextChanged,
    this,
    &onTargetComboBoxCurrentTextChanged
  );
  connect(
    ui->createCopyCheckBox,
    &QCheckBox::toggled,
    this,
    &onCreateCopyCheckBoxToggled
  );
  connect(
    ui->outputNameLineEdit,
    &QLineEdit::textEdited,
    this,
    &onOutputNameLineEditTextEdited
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
    &close
  );
}

TranslateUtility::~TranslateUtility() noexcept {
  if (ui != nullptr) {
    delete ui;
  }
}

void TranslateUtility::onDXResetButtonClicked() {
  QSignalBlocker spin_box_blocker(ui->dXSpinBox);
  ui->dXSpinBox->setValue(0.0);
  m_offsets[DX_INDEX] = 0.0;
}

void TranslateUtility::onDYResetButtonClicked() {
  QSignalBlocker spin_box_blocker(ui->dYSpinBox);
  ui->dYSpinBox->setValue(0.0);
  m_offsets[DY_INDEX] = 0.0;
}

void TranslateUtility::onDZResetButtonClicked() {
  QSignalBlocker spin_box_blocker(ui->dZSpinBox);
  ui->dZSpinBox->setValue(0.0);
  m_offsets[DZ_INDEX] = 0.0;
}

void TranslateUtility::onDXSpinBoxValueChanged(double x) {
  m_offsets[DX_INDEX] = x;
}

void TranslateUtility::onDYSpinBoxValueChanged(double y) {
  m_offsets[DY_INDEX] = y;
}

void TranslateUtility::onDZSpinBoxValueChanged(double z) {
  m_offsets[DZ_INDEX] = z;
}

void TranslateUtility::onTargetComboBoxCurrentTextChanged(const QString& text) {
  m_target_name = text;
}

void TranslateUtility::onCreateCopyCheckBoxToggled(bool checked) {
  m_move_copy = checked;
  ui->outputNameLabel->setEnabled(checked);
  ui->outputNameLineEdit->setEnabled(checked);
  if ((!checked) && (!ui->outputNameLineEdit->text().isEmpty())) {
    QSignalBlocker line_edit_blocker(ui->outputNameLineEdit);
    ui->outputNameLineEdit->setText(QString(""));
    m_output_name.clear();
  }
}

void TranslateUtility::onOutputNameLineEditTextEdited(const QString& text) {
  m_output_name = text;
}

void TranslateUtility::onButtonBoxAccepted() {
  doTranslation();
  close();
}

void TranslateUtility::doTranslation() {
  if (m_program_manager == nullptr) { return; }
  const auto& target_entry = m_program_manager->get_entry(
    m_program_manager->index_of_entry(m_target_name)
  );
  QString message = "Starting translation operator on '";
  message.append(m_target_name).append("'...");
  emit consoleMessage(message);
  nc::Program translated = nc::translate_program(
    target_entry.program, 
    m_offsets[DX_INDEX], 
    m_offsets[DY_INDEX], 
    m_offsets[DZ_INDEX]
  );
  message = "Translation operator completed successfully!";
  emit consoleMessage(message);
  if (!m_move_copy) {
    emit requestProgramClose(m_target_name);
    m_output_name = m_target_name;
  } else if (m_output_name.isEmpty()) { 
    // TODO: Prevent the user from even getting to here without an output name when necessary
    return; 
  }
  emit programCreated(m_output_name, QString(""), translated);
  message = "Translation complete! (";
  message.append(QString::number(m_offsets[DX_INDEX]))
    .append(", ")
    .append(QString::number(m_offsets[DY_INDEX]))
    .append(", ")
    .append(QString::number(m_offsets[DZ_INDEX]))
    .append("), ")
    .append(QString::number(translated.size()))
    .append(" lines!");
  emit statusMessage(message, 30000);
}