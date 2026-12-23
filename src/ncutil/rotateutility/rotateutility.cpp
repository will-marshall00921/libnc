// libnc -- src\ncutil\rotateutility\rotateutility.cpp
// Author: Will Marshall
// Created: 12/21/2026, 5:06:26 PM

#include "rotateutility.hpp"
#include "ui_rotateutility.h"

RotateUtility::RotateUtility(
  const ProgramManager* manager,
  const QString& selected,
  QWidget* parent
) : QDialog(parent)
  , ui { new Ui::RotateUtility }
  , m_axis_position { 0.0, 0.0 }
  , m_angle { 0.0 }
  , m_should_rotate_copy { false } 
  , m_program_manager { manager } 
  , m_possible_entries_cache { (manager == nullptr) ? (QStringList()) : (manager->entry_list()) } {
  ui->setupUi(this);
  ui->targetComboBox->addItems(m_possible_entries_cache);
  if (m_target_name.isEmpty()) {
    m_target_name = ui->targetComboBox->currentText();
  } else {
    ui->targetComboBox->setCurrentText(m_target_name);
  }
  #define DSB_VAL_CHANGED QDoubleSpinBox::valueChanged
  #define TB_CLICK QToolButton::clicked
  #define PB_CLICK QPushButton::clicked
  #define INTERNAL_CONNECTIONS \
    X(TargetComboBoxCurrentTextChanged, targetComboBox, QComboBox::currentTextChanged)\
    X(AxisXPositionSpinBoxValueChanged, axisXPositionSpinBox, DSB_VAL_CHANGED) \
    X(AxisYPositionSpinBoxValueChanged, axisYPositionSpinBox, DSB_VAL_CHANGED) \
    X(AxisXPositionResetButtonClicked, axisXPositionResetButton, TB_CLICK)     \
    X(AxisYPositionResetButtonClicked, axisYPositionResetButton, TB_CLICK)     \
    X(AngleSpinBoxValueChanged, angleSpinBox, DSB_VAL_CHANGED)                 \
    X(AngleResetButtonClicked, angleResetButton, TB_CLICK)                     \
    X(Negative180AngleButtonClicked, negative180AngleButton, PB_CLICK)         \
    X(Negative90AngleButtonClicked, negative90AngleButton, PB_CLICK)           \
    X(Positive90AngleButtonClicked, positive90AngleButton, PB_CLICK)           \
    X(Positive180AngleButtonClicked, positive180AngleButton, PB_CLICK)         \
    X(RotateCopyCheckBoxToggled, rotateCopyCheckBox, QCheckBox::toggled)       \
    X(OutputNameLineEditTextEdited, outputNameLineEdit, QLineEdit::textEdited) \
    X(ButtonBoxAccepted, buttonBox, QDialogButtonBox::accepted)
  #define X(slot_base, tgt_obj, sig)                                           \
    connect(                                                                   \
      ui->tgt_obj ,                                                          \
      &sig ,                                                                 \
      this,                                                                    \
      &RotateUtility::on##slot_base                                            \
    );
  INTERNAL_CONNECTIONS
  #undef X
}

RotateUtility::~RotateUtility() noexcept {
  if (ui) {
    delete ui;
  }
}

#define INTERNAL_SETTERS_FROM_UI                                               \
  X(TargetComboBoxCurrentTextChanged, const QString&, text, m_target_name)     \
  X(AxisXPositionSpinBoxValueChanged, double, x, m_axis_position[0])           \
  X(AxisYPositionSpinBoxValueChanged, double, y, m_axis_position[1])           \
  X(AngleSpinBoxValueChanged, double, a, m_angle)                              \
  X(OutputNameLineEditTextEdited, const QString&, text, m_output_name)
#define X(slot_base, params, arg, storage)                                     \
  void RotateUtility::on##slot_base(params arg) {                              \
    storage = arg;                                                             \
  }
INTERNAL_SETTERS_FROM_UI
#undef X

#define INTERNAL_RESETTERS                                                     \
  X(AxisXPosition, axisXPosition, m_axis_position[0]) \
  X(AxisYPosition, axisYPosition, m_axis_position[1]) \
  X(Angle, angle, m_angle)
#define X(slot_base, ui_obj, storage)                                          \
  void RotateUtility::on##slot_base##ResetButtonClicked() {                    \
    QSignalBlocker ui_blocker(ui->ui_obj##SpinBox);                          \
    ui->ui_obj##SpinBox->setValue(0.0);                                      \
    storage = 0.0;                                                             \
  }
INTERNAL_RESETTERS
#undef X

#define INTERNAL_ANGLE_BUTTONS                                                 \
  X(Negative180, -180.0)                                                       \
  X(Negative90, -90.0)                                                         \
  X(Positive90, 90.0)                                                          \
  X(Positive180, 180.0)
#define X(slot_base, angle)                                                    \
  void RotateUtility::on##slot_base##AngleButtonClicked() {                    \
    QSignalBlocker ui_blocker(ui->angleSpinBox);                               \
    ui->angleSpinBox->setValue(angle);                                         \
    m_angle = angle;                                                           \
  }
INTERNAL_ANGLE_BUTTONS
#undef X

void RotateUtility::onRotateCopyCheckBoxToggled(bool checked) {
  m_should_rotate_copy = checked;
  ui->outputNameLabel->setEnabled(checked);
  ui->outputNameLineEdit->setEnabled(checked);
  if ((!checked) && (!ui->outputNameLineEdit->text().isEmpty())) {
    QSignalBlocker line_edit_blocker(ui->outputNameLineEdit);
    ui->outputNameLineEdit->setText(QString(""));
    m_output_name.clear();
  }
}

void RotateUtility::onButtonBoxAccepted() {
  doRotation();
  this->close();
}

void RotateUtility::doRotation() {
  if ((!m_program_manager) || (!m_program_manager->contains_entry(m_target_name))) { return; }
  const auto target_entry = m_program_manager->get_entry(
    m_program_manager->index_of_entry(m_target_name)
  );
  QString message("Starting rotation operation on '");
  message.append(m_target_name).append("'...");
  emit consoleMessage(message);
  const nc::Program rotated = nc::rotate_program(
    target_entry.program,
    m_angle,
    m_axis_position[0], m_axis_position[1], 0.0,
    0.0, 0.0, 1.0
  );
  message = QString("Rotation operation completed successfully!");
  emit consoleMessage(message);
  if (!m_should_rotate_copy) {
    emit requestProgramClose(m_target_name);
    m_output_name = m_target_name;
  } else if (m_output_name.isEmpty()) {
    // TODO: Prevent the user from even getting to here without an output name when necessary
    return; 
  }
  emit programCreated(m_output_name, QString(""), rotated);
  message = "Rotation complete! (";
  message.append(QString::number(m_angle))
    .append(" deg, [")
    .append(QString::number(m_axis_position[0]))
    .append(", ")
    .append(QString::number(m_axis_position[1]))
    .append("]), ")
    .append(QString::number(rotated.size()))
    .append(" lines!");
  emit statusMessage(message, 30000);
}