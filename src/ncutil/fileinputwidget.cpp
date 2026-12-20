// libnc -- src\ncutil\fileinputwidget.cpp
// Author: Will Marshall
// Created: 12/16/2026, 7:49:37 PM

#include "fileinputwidget.hpp"
#include "ui_fileinputwidget.h"

#include <QtCore/QSignalBlocker>

FileInputWidget::FileInputWidget(
  int layout_position,
  const QStringList& possible_entries,
  QWidget* parent
) : QWidget(parent)
  , ui { new Ui::FileInputWidget }
  , m_repeat_count { 1 }
  , m_layout_index { layout_position } {
  ui->setupUi(this);
  ui->inputComboBox->addItems(possible_entries);
  connect(
    ui->inputComboBox,
    &QComboBox::currentTextChanged,
    this,
    &onInputComboBoxTextChanged
  );
  connect(
    ui->countSpinBox,
    &QSpinBox::valueChanged,
    this,
    &onCountSpinBoxValueChanged
  );
  connect(
    ui->removeButton,
    &QToolButton::clicked,
    this,
    &onRemoveButtonClicked
  );
  connect(
    ui->resetCountButton,
    &QToolButton::clicked,
    this,
    &onResetCountButtonClicked
  );
}

void FileInputWidget::setSelectedName(const QString& name) {
  QSignalBlocker combo_box_blocker(ui->inputComboBox);
  ui->inputComboBox->setCurrentText(name);
  m_selected_name = name;
}

void FileInputWidget::setRepeatCount(std::size_t count) {
  if (count == 0) { ++count; }
  if (count > 255) { count = 255; }
  QSignalBlocker spin_box_blocker(ui->countSpinBox);
  ui->countSpinBox->setValue(count);
  m_repeat_count = count;
}

FileInputWidget::~FileInputWidget() noexcept {
  if (ui != nullptr) {
    delete ui;
  }
}

void FileInputWidget::onResetCountButtonClicked() {
  ui->countSpinBox->setValue(1); // NOTE: Resets value to 1, this will trigger onCountSpinBoxValueChanged so no need to internally set that
}