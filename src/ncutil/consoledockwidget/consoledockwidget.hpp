// libnc -- src\ncutil\consoledockwidget\consoledockwidget.hpp
// Author: Will Marshall
// Created: 12/22/2026, 3:35:54 PM

#ifndef LIBNC_CONSOLEDOCKWIDGET_HPP
#define LIBNC_CONSOLEDOCKWIDGET_HPP

#include <QtWidgets/QDockWidget>

namespace Ui {
  class ConsoleDockWidget;
}

class ConsoleDockWidget : public QDockWidget {
  Q_OBJECT

  Ui::ConsoleDockWidget* ui;

  public:
    ConsoleDockWidget(QWidget* parent = nullptr);

    ~ConsoleDockWidget() noexcept;

  public slots:
    void showMessageAtBottom(const QString& msg);
};

#endif // LIBNC_CONSOLEDOCKWIDGET_HPP