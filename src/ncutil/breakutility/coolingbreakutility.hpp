// libnc -- src\ncutil\breakutility\coolingbreakutility.hpp
// Author: Will Marshall
// Created: 12/23/2026, 7:16:27 PM

#ifndef COOLINGBREAKUTILITY_HPP
#define COOLINGBREAKUTILITY_HPP

#include <QtWidgets/QDialog>
#include <QtCore/QTime>

#include <programmanager.hpp>

#include <nc/utility.hpp>

namespace Ui {
  class CoolingBreaksUtility;
}

class CoolingBreaksUtility : public QDialog {
  Q_OBJECT 

  Ui::CoolingBreaksUtility* ui;

  QString m_target_name;
  QString m_output_name;

  const ProgramManager* m_program_manager;

  int m_break_interval_s;
  int m_break_length_s;
  
  bool m_create_copy;

  public:
    CoolingBreaksUtility(
      const ProgramManager* manager,
      const QString& selected,
      QWidget* parent = nullptr
    );

    ~CoolingBreaksUtility() noexcept;

  signals:
    void programCreated(
      QString friendly_name,
      QString,
      const nc::Program& program
    );

    void requestProgramClose(QString friendly_name);

    void statusMessage(QString message, int timeout);

    void consoleMessage(QString message);

  private:
    void doBreakInsertion();

  private slots:
    void onTargetComboBoxCurrentTextChanged(const QString& text);

    void onIntervalTimeEditTimeChanged(const QTime& time);
    void onIntervalResetButtonClicked();
    
    void onBreakLengthTimeEditTimeChanged(const QTime& time);
    void onBreakLengthResetButtonClicked();

    void onCreateCopyCheckBoxToggled(bool checked);

    void onOutputNameLineEditTextEdited(const QString& text);

    void onButtonBoxAccepted();
};

#endif // COOLINGBREAKUTILITY_HPP