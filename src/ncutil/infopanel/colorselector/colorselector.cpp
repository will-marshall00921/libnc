// libnc -- src\ncutil\colorselector.cpp
// Author: Will Marshall
// Created: 12/13/2026, 6:50:03 PM

#include "colorselector.hpp"
#include "ui_colorselector.h"

ColorSelector::ColorSelector(
  const QString& name,
  int r, int g, int b, 
  QWidget* parent
) : QWidget(parent)
  , m_set_rgb { r, g, b }
  , ui { new Ui::ColorSelector }
  {
  ui->setupUi(this);
  updateColorDisplay(r, g, b);
  ui->rSpinBox->setValue(r);
  ui->gSpinBox->setValue(g);
  ui->bSpinBox->setValue(b);
  ui->nameLabel->setText(name + ":");
  for (QSpinBox* spin_box : { ui->rSpinBox, ui->gSpinBox, ui->bSpinBox }) {
    connect(
      spin_box,
      &QSpinBox::valueChanged,
      this,
      &onSpinBoxValueChanged
    );
  }
  connect(
    ui->resetButton,
    &QToolButton::clicked,
    this,
    &onResetButtonClicked
  );
  connect(
    ui->setButton,
    &QToolButton::clicked,
    this,
    &onSetButtonClicked
  );
}

ColorSelector::~ColorSelector() noexcept {
  if (ui != nullptr) { delete ui; }
}

void ColorSelector::updateColor(int r, int g, int b) {
  bool color_changed = false;
  if (m_set_rgb[0] != r) {
    m_set_rgb[0] = r;
    color_changed = true;
  }
  if (m_set_rgb[1] != g) {
    m_set_rgb[1] = g;
    color_changed = true;
  }
  if (m_set_rgb[2] != b) {
    m_set_rgb[2] = b;
    color_changed = true;
  }
  if (color_changed) {
    updateColorDisplay(m_set_rgb[0], m_set_rgb[1], m_set_rgb[2]);
    emit colorChanged(m_set_rgb[0], m_set_rgb[1], m_set_rgb[2]);
  }
}

void ColorSelector::onSpinBoxValueChanged(int) {
  updateColorDisplay(
    ui->rSpinBox->value(),
    ui->gSpinBox->value(),
    ui->bSpinBox->value()
  );
}

void ColorSelector::onResetButtonClicked() {
  {
    QSignalBlocker r_blocker(ui->rSpinBox);
    ui->rSpinBox->setValue(m_set_rgb[0]);
  }
  {
    QSignalBlocker g_blocker(ui->gSpinBox);
    ui->gSpinBox->setValue(m_set_rgb[1]);
  }
  {
    QSignalBlocker b_blocker(ui->bSpinBox);
    ui->bSpinBox->setValue(m_set_rgb[2]);
  }
  updateColorDisplay(m_set_rgb[0], m_set_rgb[1], m_set_rgb[2]);
}

void ColorSelector::onSetButtonClicked() {
  int& r_val = m_set_rgb[0];
  int& g_val = m_set_rgb[1];
  int& b_val = m_set_rgb[2];
  r_val = ui->rSpinBox->value();
  g_val = ui->gSpinBox->value();
  b_val = ui->bSpinBox->value();
  emit colorChanged(r_val, g_val, b_val);
}

void ColorSelector::updateColorDisplay(int r, int g, int b) {
  QString style_str = "background-color: rgb(";
  style_str.append(QString::number(r))
    .append(",")
    .append(QString::number(g))
    .append(",")
    .append(QString::number(b))
    .append(");");
  ui->colorDisplay->setStyleSheet(style_str);
}