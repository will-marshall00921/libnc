// libnc -- src\ncutil\mirrorutility\mirrorutility.cpp
// Author: Will Marshall
// Created: 12/21/2026, 9:59:05 PM

#include "mirrorutility.hpp"
#include "ui_mirrorutility.h"

#include <cmath>

MirrorUtility::MirrorUtility(
  const ProgramManager* manager,
  const QString& selected,
  QWidget* parent
) : QDialog(parent)
  , ui { new Ui::MirrorUtility }
  , m_reference_position { 0.0, 0.0 }
  , m_angle { 0.0 }
  , m_should_mirror_copy { false }
  , m_program_manager { manager }
  , m_possible_entries_cache { (manager) ? (manager->entry_list()) : (QStringList()) } {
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
  #define INTERNAL_CONNECTIONS                                                                     \
    X(TargetComboBoxCurrentTextChanged, targetComboBox, QComboBox::currentTextChanged)             \
    X(ReferenceXPositionSpinBoxValueChanged, referenceXPositionSpinBox, DSB_VAL_CHANGED)           \
    X(ReferenceXPositionResetButtonClicked, referenceXPositionResetButton, TB_CLICK)               \
    X(ReferenceYPositionSpinBoxValueChanged, referenceYPositionSpinBox, DSB_VAL_CHANGED)           \
    X(ReferenceYPositionResetButtonClicked, referenceYPositionResetButton, TB_CLICK)               \
    X(PlaneNormalAngleSpinBoxValueChanged, planeNormalAngleSpinBox, DSB_VAL_CHANGED)               \
    X(PlaneXZButtonClicked, planeXZButton, PB_CLICK)                                               \
    X(PlaneYZButtonClicked, planeYZButton, PB_CLICK)                                               \
    X(MirrorCopyCheckBoxToggled, mirrorCopyCheckBox, QCheckBox::toggled)                           \
    X(OutputNameLineEditTextEdited, outputNameLineEdit, QLineEdit::textEdited)                     \
    X(ButtonBoxAccepted, buttonBox, QDialogButtonBox::accepted)
  #define X(slot_base, tgt_obj, sig)                                                               \
    connect(                                                                                       \
      ui->tgt_obj ,                                                                                \
      &sig ,                                                                                       \
      this,                                                                                        \
      &MirrorUtility::on##slot_base                                                                \
    );
  INTERNAL_CONNECTIONS
  #undef X
}

MirrorUtility::~MirrorUtility() noexcept {
  if (ui) {
    delete ui;
  }
}

#define INTERNAL_SETTERS_FROM_UI                                                                   \
  X(TargetComboBoxCurrentTextChanged, const QString&, text, m_target_name)                         \
  X(ReferenceXPositionSpinBoxValueChanged, double, x, m_reference_position[0])                     \
  X(ReferenceYPositionSpinBoxValueChanged, double, y, m_reference_position[1])                     \
  X(PlaneNormalAngleSpinBoxValueChanged, double, a, m_angle)                                       \
  X(OutputNameLineEditTextEdited, const QString&, text, m_output_name)
#define X(slot_base, params, arg, storage)                                     \
  void MirrorUtility::on##slot_base(params arg) {                              \
    storage = arg;                                                             \
  }
INTERNAL_SETTERS_FROM_UI
#undef X

#define INTERNAL_RESETTERS                                                                         \
  X(ReferenceXPosition, referenceXPosition, m_reference_position[0])                               \
  X(ReferenceYPosition, referenceYPosition, m_reference_position[1])
#define X(slot_base, ui_obj, storage)                                                              \
  void MirrorUtility::on##slot_base##ResetButtonClicked() {                                        \
    QSignalBlocker ui_blocker(ui->ui_obj##SpinBox);                                                \
    ui->ui_obj##SpinBox->setValue(0.0);                                                            \
    storage = 0.0;                                                                                 \
  }
INTERNAL_RESETTERS
#undef X

#define INTERNAL_ANGLE_BUTTONS                                                                     \
  X(PlaneXZ, 0.0)                                                                                  \
  X(PlaneYZ, 90.0)
#define X(slot_base, angle)                                                                        \
  void MirrorUtility::on##slot_base##ButtonClicked() {                                             \
    QSignalBlocker ui_blocker(ui->planeNormalAngleSpinBox);                                        \
    ui->planeNormalAngleSpinBox->setValue(angle);                                                  \
    m_angle = angle;                                                                               \
  }
INTERNAL_ANGLE_BUTTONS
#undef X

void MirrorUtility::onMirrorCopyCheckBoxToggled(bool checked) {
  m_should_mirror_copy = checked;
  ui->outputNameLabel->setEnabled(checked);
  ui->outputNameLineEdit->setEnabled(checked);
  if ((!checked) && (!ui->outputNameLineEdit->text().isEmpty())) {
    QSignalBlocker line_edit_blocker(ui->outputNameLineEdit);
    ui->outputNameLineEdit->setText(QString(""));
    m_output_name.clear();
  }
}

void MirrorUtility::onButtonBoxAccepted() {
  doMirror();
  this->close();
}

void MirrorUtility::doMirror() {
  if ((!m_program_manager) || (!m_program_manager->contains_entry(m_target_name))) { return; }
  const auto target_entry = m_program_manager->get_entry(
    m_program_manager->index_of_entry(m_target_name)
  );
  const double normal_angle_radians = (m_angle * 3.141592653589793 / 180.);
  QString message("Starting mirror operation on '");
  message.append(m_target_name).append("'...");
  emit consoleMessage(message);
  const nc::Program mirrored = nc::mirror_program(
    target_entry.program,
    std::cos(normal_angle_radians), std::sin(normal_angle_radians), 0.0,
    m_reference_position[0], m_reference_position[1], 0.0
  );
  message = QString("Mirror operation completed successfully!");
  if (!m_should_mirror_copy) {
    emit requestProgramClose(m_target_name);
    m_output_name = m_target_name;
  } else if (m_output_name.isEmpty()) { 
    // TODO: Prevent the user from even getting to here without an output name when necessary
    return; 
  }
  emit programCreated(m_output_name, QString(""), mirrored);
  message = "Mirror complete! (";
  message.append(QString::number(mirrored.size()))
    .append(")");
  emit statusMessage(message, 30000);
}