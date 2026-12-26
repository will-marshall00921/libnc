// libnc -- src\ncutil\breakutility\CoolingBreaksUtility.cpp
// Author: Will Marshall
// Created: 12/23/2026, 7:24:46 PM

#include "coolingbreakutility.hpp"
#include "ui_coolingbreakutility.h"

#include <QtCore/QStringList>

#include <nc/machine_state.hpp>

// TODO: Cleanup from debugging
#include <QDebug>

#define DEFAULT_BREAK_INTERVAL_MIN 5
#define DEFAULT_BREAK_INTERVAL_S (DEFAULT_BREAK_INTERVAL_MIN * 60)

#define DEFAULT_BREAK_LENGTH_MIN 1
#define DEFAULT_BREAK_LENGTH_S (DEFAULT_BREAK_INTERVAL_MIN * 60)

CoolingBreaksUtility::CoolingBreaksUtility(
  const ProgramManager* manager,
  const QString& selected,
  QWidget* parent
) : QDialog(parent)
  , ui { new Ui::CoolingBreaksUtility }
  , m_program_manager { manager }
  , m_break_interval_s { DEFAULT_BREAK_INTERVAL_S }
  , m_break_length_s { DEFAULT_BREAK_LENGTH_S }
  , m_create_copy { false } 
  , m_target_name { selected } {
  ui->setupUi(this);
  const QStringList possible_selections = (m_program_manager)
    ? (m_program_manager->entry_list())
    : (QStringList());
  ui->targetComboBox->addItems(possible_selections);
  if (m_target_name.isEmpty()) {
    m_target_name = ui->targetComboBox->currentText();
  } else {
    ui->targetComboBox->setCurrentText(m_target_name);
  }
  #define INTERNAL_UI_CONNECTIONS                                               \
    X(Target, target,, ComboBox, CurrentTextChanged, currentTextChanged)        \
    X(Interval, interval,, TimeEdit, TimeChanged, timeChanged)                  \
    X(IntervalReset, intervalReset, Tool, Button, Clicked, clicked)             \
    X(BreakLength, breakLength,, TimeEdit, TimeChanged, timeChanged)            \
    X(BreakLengthReset, breakLengthReset, Tool, Button, Clicked, clicked)       \
    X(CreateCopy, createCopy,, CheckBox, Toggled, toggled)                      \
    X(OutputName, outputName,, LineEdit, TextEdited, textEdited)                \
    X(ButtonBox, buttonBox, DialogButtonBox,, Accepted, accepted)              
  #define X(                                                                    \
    camel_base_object_name,                                                     \
    pascal_base_object_name,                                                    \
    class_prefix,                                                               \
    class_base_name,                                                            \
    camel_slot_name,                                                            \
    pascal_slot_name                                                            \
  )                                                                             \
    connect(                                                                    \
      ui->pascal_base_object_name##class_base_name,                             \
      &Q##class_prefix##class_base_name::pascal_slot_name,                      \
      this,                                                                     \
      &on##camel_base_object_name##class_base_name##camel_slot_name             \
    );
  INTERNAL_UI_CONNECTIONS
  #undef X
}

CoolingBreaksUtility::~CoolingBreaksUtility() noexcept {
  if (ui) {
    delete ui;
  }
}

void CoolingBreaksUtility::doBreakInsertion() {
  if ((!m_program_manager) || (!m_program_manager->contains_entry(m_target_name))) { return; }
  const auto target_entry = m_program_manager->get_entry(
    m_program_manager->index_of_entry(m_target_name)
  );
  QString message("Starting break insertion on '");
  message.append(m_target_name).append("'...");
  emit consoleMessage(message);
  const nc::Program& input_program = target_entry.program;
  nc::Program output_program;
  output_program.reserve(input_program.size());
  nc::MachineState machine_state;
  machine_state.disable_warnings();
  int input_line_num = 0;
  int output_line_num = 0;
  int pause_count = 0;
  const nc::Program pause_code = {
    nc::Block(nc::Code::M5, {}),
    nc::Block(nc::Code::G4, {{nc::Param::P, static_cast<double>(m_break_length_s)}}),
  };
  for (; input_line_num < input_program.size() ; ++input_line_num) {
    const nc::Block& input_block = input_program.at(input_line_num);
    machine_state << input_block;
    output_program.push_back(input_block);
    ++output_line_num;
    if (machine_state.spindle_status() != nc::MachineState::SPINDLE_DISABLED) {
      if (machine_state.estimated_spindle_time() >= m_break_interval_s) {
        output_program.push_back(pause_code[0]);
        output_program.push_back(pause_code[1]);
        nc::Block resume_block(nc::Code::NullCode, {});
        if (machine_state.spindle_status() == nc::MachineState::SPINDLE_CW) {
          resume_block = nc::Block(nc::Code::M3, {{nc::Param::S, machine_state.spindle_speed()}});
        } else {
          resume_block = nc::Block(nc::Code::M4, {{nc::Param::S, machine_state.spindle_speed()}});
        }
        output_program.push_back(resume_block);
        message = "Inserted pause at line [";
        message.append(QString::number(input_line_num)).append(" -> ")
          .append(QString::number(output_line_num)).append("]!");
        emit consoleMessage(message);
        output_line_num += 3;
        ++pause_count;
        machine_state.reset_spindle_time();
      }
    } else { // TODO: Cleanup from debugging
      qDebug() << "Rapid movement at line: " << input_line_num << "->" << output_line_num;
    }
  }
  message = QString("Break insertion completed successfully!");
  emit consoleMessage(message);
  if (!m_create_copy) {
    emit requestProgramClose(m_target_name);
    m_output_name = m_target_name;
  } else if (m_output_name.isEmpty()) {
    // TODO: Prevent the user from even getting to here without an output name when necessary
    return; 
  }
  emit programCreated(m_output_name, QString(""), output_program);
  emit statusMessage(message, 30000);
}

void CoolingBreaksUtility::onTargetComboBoxCurrentTextChanged(const QString& text) {
  m_target_name = text;
}

void update_seconds_from_time(int& seconds, const QTime& time) {
  seconds = time.hour();
  seconds *= 60;
  seconds += time.minute();
  seconds *= 60;
  seconds += time.second();
}

void CoolingBreaksUtility::onIntervalTimeEditTimeChanged(const QTime& time) {
  update_seconds_from_time(m_break_interval_s, time);
}

void CoolingBreaksUtility::onIntervalResetButtonClicked() {
  QSignalBlocker time_edit_blocker(ui->intervalTimeEdit);
  ui->intervalTimeEdit->setTime(QTime(0, DEFAULT_BREAK_INTERVAL_MIN, 0));
  m_break_interval_s = DEFAULT_BREAK_INTERVAL_S;
}

void CoolingBreaksUtility::onBreakLengthTimeEditTimeChanged(const QTime& time) {
  update_seconds_from_time(m_break_length_s, time);
}

void CoolingBreaksUtility::onBreakLengthResetButtonClicked() {
  QSignalBlocker time_edit_blocker(ui->breakLengthTimeEdit);
  ui->breakLengthTimeEdit->setTime(QTime(0, DEFAULT_BREAK_LENGTH_MIN, 0));
  m_break_length_s = DEFAULT_BREAK_LENGTH_S;
}

void CoolingBreaksUtility::onCreateCopyCheckBoxToggled(bool checked) {
  m_create_copy = checked;
  ui->outputNameLabel->setEnabled(checked);
  ui->outputNameLineEdit->setEnabled(checked);
  if ((!checked) && (!ui->outputNameLineEdit->text().isEmpty())) {
    QSignalBlocker line_edit_blocker(ui->outputNameLineEdit);
    ui->outputNameLineEdit->setText(QString(""));
    m_output_name.clear();
  }
}

void CoolingBreaksUtility::onOutputNameLineEditTextEdited(const QString& text) {
  m_output_name = text;
}

void CoolingBreaksUtility::onButtonBoxAccepted() {
  doBreakInsertion();
  this->close();
}