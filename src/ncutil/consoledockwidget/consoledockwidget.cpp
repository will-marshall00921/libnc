// libnc -- src\ncutil\consoledockwidget\consoledockwidget.cpp
// Author: Will Marshall
// Created: 12/22/2026, 3:43:08 PM

#include "consoledockwidget.hpp"
#include "ui_consoledockwidget.h"

ConsoleDockWidget::ConsoleDockWidget(QWidget* parent) : QDockWidget(parent)
                                                      , ui { new Ui::ConsoleDockWidget } {
  ui->setupUi(this);
}

ConsoleDockWidget::~ConsoleDockWidget() noexcept {
  if (ui) { delete ui; }
}

void ConsoleDockWidget::showMessageAtBottom(const QString& msg) {
  if (msg.isEmpty()) { return; }
  ui->consoleTextEdit->setReadOnly(false);
  ui->consoleTextEdit->appendPlainText(QString("\n> ").append(msg));
  ui->consoleTextEdit->setReadOnly(true);
  ui->consoleTextEdit->ensureCursorVisible();
}