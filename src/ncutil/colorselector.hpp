// libnc -- src\ncutil\colorselector.hpp
// Author: Will Marshall
// Created: 12/13/2026, 6:46:04 PM

#ifndef COLORSELECTOR_HPP
#define COLORSELECTOR_HPP

#include <QtWidgets/QWidget>
#include <QtCore/QString>

namespace Ui {
  class ColorSelector;
}

class ColorSelector : public QWidget {
  Q_OBJECT

  Ui::ColorSelector* ui;

  int m_set_rgb[3];

  public:
    ColorSelector(
      const QString& name,
      int r, int g, int b, 
      QWidget* parent = nullptr
    );

    ~ColorSelector() noexcept;

  public slots:
    void updateColor(int r, int g, int b);

  signals:
    void colorChanged(int r, int g, int b);

  private slots:
    void onSpinBoxValueChanged(int);
    void onResetButtonClicked();
    void onSetButtonClicked();
    void updateColorDisplay(int r, int g, int b);
};

#endif // COLORSELECTOR_HPP