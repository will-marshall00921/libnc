// libnc -- src\ncutil\rotateutility\rotateutility.hpp
// Author: Will Marshall
// Created: 12/21/2026, 4:59:08 PM

#ifndef ROTATEUTILITY_HPP
#define ROTATEUTILITY_HPP

#include <QtWidgets/QDialog>
#include <QtCore/QString>

#include "programmanager.hpp"

#include <nc/utility.hpp>

namespace Ui {
  class RotateUtility;
}

class RotateUtility : public QDialog {
  Q_OBJECT

  Ui::RotateUtility* ui;

  QString m_target_name;
  double m_axis_position[2];
  double m_angle;
  bool m_should_rotate_copy;
  QString m_output_name;

  const ProgramManager* m_program_manager;
  const QStringList m_possible_entries_cache;

  public:
    RotateUtility(
      const ProgramManager* manager,
      const QString& selected,
      QWidget* parent = nullptr
    );

    ~RotateUtility() noexcept;

  signals:
    void programCreated(QString friendly_name, QString, const nc::Program& prog);
    void requestProgramClose(QString friendly_name);
    void statusMessage(QString msg, int timeout);
    void consoleMessage(QString message);

  private slots:
    void onTargetComboBoxCurrentTextChanged(const QString& text);
    void onAxisXPositionSpinBoxValueChanged(double x);
    void onAxisXPositionResetButtonClicked();
    void onAxisYPositionSpinBoxValueChanged(double y);
    void onAxisYPositionResetButtonClicked();
    void onAngleSpinBoxValueChanged(double a);
    void onAngleResetButtonClicked();
    void onNegative180AngleButtonClicked();
    void onNegative90AngleButtonClicked();
    void onPositive90AngleButtonClicked();
    void onPositive180AngleButtonClicked();
    void onRotateCopyCheckBoxToggled(bool checked);
    void onOutputNameLineEditTextEdited(const QString& text);
    void onButtonBoxAccepted();

  private:
    void doRotation();
};

#endif // ROTATEUTILITY_HPP