// libnc -- src\ncutil\fileinputwidget.hpp
// Author: Will Marshall
// Created: 12/16/2026, 6:36:37 PM

#ifndef FILEINPUTWIDGET_HPP
#define FILEINPUTWIDGET_HPP

#include <QtWidgets/QWidget>
#include <QtCore/QString>

namespace Ui {
  class FileInputWidget;
}

class FileInputWidget : public QWidget {
  Q_OBJECT

  Ui::FileInputWidget* ui;

  QString m_selected_name;
  std::size_t m_repeat_count;

  int m_layout_index;

  public:
    FileInputWidget(
      int layout_position,
      const QStringList& possible_entries,
      QWidget* parent = nullptr
    );

    ~FileInputWidget() noexcept;

    inline void incrementLayoutIndex(int n = 1) { m_layout_index += n; }
    inline void decrementLayoutIndex(int n = 1) { m_layout_index -= n; }

    void setSelectedName(const QString& name);
    void setRepeatCount(std::size_t count);

    inline const QString& selectedName() const noexcept { return m_selected_name; }
    inline const std::size_t& repeatCount() const noexcept { return m_repeat_count; }

  signals:
    void requestRemoval(int layout_position);

  private slots:
    void onInputComboBoxTextChanged(const QString& text) { m_selected_name = text; }
    void onCountSpinBoxValueChanged(int value) { m_repeat_count = value; }
    void onRemoveButtonClicked() { emit requestRemoval(m_layout_index); }
    void onResetCountButtonClicked();
};

#endif // FILEINPUTWIDGET_HPP