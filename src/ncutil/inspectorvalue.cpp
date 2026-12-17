// libnc -- src\ncutil\inspectorvalue.cpp
// Author: Will Marshall
// Created: 12/12/2026, 7:57:28 PM

#include "inspectorvalue.hpp"
#include "ui_inspectorvalue.h"

#include <QtCore/QMetaType>

InspectorValue::InspectorValue(QWidget* parent) : QWidget(parent)
                                                , m_parameter_name()
                                                , m_value()
                                                , ui { new Ui::InspectorValue } {
  ui->setupUi(this);
}

InspectorValue::~InspectorValue() noexcept {
  if (ui != nullptr) { delete ui; } 
}

void InspectorValue::setParameterName(const QString& name) {
  ui->parameterNameLabel->setText((m_parameter_name = name) + ":");
}

void InspectorValue::setParameterValue(QVariant x) {
  m_value = x;
  switch (m_value.metaType().id()) {
    case (QMetaType::Bool):
      ui->parameterValueLabel->setText((m_value.toBool()) ? (QString("true")) : (QString("false")));
      break;
    case (QMetaType::Long):
    case (QMetaType::Short):
    case (QMetaType::Int):
      ui->parameterValueLabel->setText(QString::number(m_value.toInt()));
      break;
    case (QMetaType::LongLong):
      ui->parameterValueLabel->setText(QString::number(m_value.toLongLong()));
      break;
    case (QMetaType::ULong):
    case (QMetaType::UShort):
    case (QMetaType::UInt):
      ui->parameterValueLabel->setText(QString::number(m_value.toUInt()));
      break;
    case (QMetaType::ULongLong):
      ui->parameterValueLabel->setText(QString::number(m_value.toULongLong()));
      break;
    case (QMetaType::Float):
    case (QMetaType::Double):
      ui->parameterValueLabel->setText(QString::number(m_value.toDouble()));
      break;
    case (QMetaType::QString):
      ui->parameterValueLabel->setText(m_value.toString());
      break;
    default:
      break;
  }
}