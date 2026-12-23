// libnc -- src\ncutil\mirrorutility\mirrorutility.hpp
// Author: Will Marshall
// Created: 12/21/2026, 8:52:41 PM

#ifndef MIRRORUTILITY_HPP
#define MIRRORUTILITY_HPP

#include <QtWidgets/QDialog>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include "programmanager.hpp"

#include <nc/utility.hpp>

namespace Ui {
  class MirrorUtility;
}

class MirrorUtility : public QDialog {
  Q_OBJECT

  Ui::MirrorUtility* ui;
  
  QString m_target_name;
  double m_reference_position[2];
  double m_angle;
  bool m_should_mirror_copy;
  QString m_output_name;

  const ProgramManager* m_program_manager;
  const QStringList m_possible_entries_cache;

  public:
    MirrorUtility(
      const ProgramManager* manager,
      const QString& selected,
      QWidget* parent = nullptr
    );

    ~MirrorUtility() noexcept;

  signals:
    void programCreated(QString friendly_name, QString, const nc::Program& prog);
    void requestProgramClose(QString friendly_name);
    void statusMessage(QString msg, int timeout);
    void consoleMessage(QString message);

  private slots:
    void onTargetComboBoxCurrentTextChanged(const QString& text);
    void onReferenceXPositionSpinBoxValueChanged(double x);
    void onReferenceXPositionResetButtonClicked();
    void onReferenceYPositionSpinBoxValueChanged(double y);
    void onReferenceYPositionResetButtonClicked();
    void onPlaneNormalAngleSpinBoxValueChanged(double a);
    void onPlaneXZButtonClicked();
    void onPlaneYZButtonClicked();
    void onMirrorCopyCheckBoxToggled(bool checked);
    void onOutputNameLineEditTextEdited(const QString& text);
    void onButtonBoxAccepted();

  private:
    void doMirror();
};

#endif // MIRRORUTILITY_HPP