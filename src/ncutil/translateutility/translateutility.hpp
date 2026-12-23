// libnc -- src\ncutil\translateutility.hpp
// Author: Will Marshall
// Created: 12/18/2026, 5:46:45 PM

#ifndef TRANSLATEUTILITY_HPP
#define TRANSLATEUTILITY_HPP

#include <QtWidgets/QDialog>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <programmanager.hpp>

#include <nc/utility.hpp>

namespace Ui {
  class TranslateUtility;
}

class TranslateUtility : public QDialog {
  Q_OBJECT

  Ui::TranslateUtility* ui;
  QString m_target_name;
  double m_offsets[3];
  bool m_move_copy;
  QString m_output_name;
  const ProgramManager* m_program_manager;
  const QStringList m_possible_entries_cache;

  public:
    TranslateUtility(
      const ProgramManager* manager,
      const QString& selected,
      QWidget* parent = nullptr
    );

    ~TranslateUtility() noexcept;

  private slots:
    void onDXResetButtonClicked();
    void onDYResetButtonClicked();
    void onDZResetButtonClicked();
    void onDXSpinBoxValueChanged(double x);
    void onDYSpinBoxValueChanged(double y);
    void onDZSpinBoxValueChanged(double z);
    void onTargetComboBoxCurrentTextChanged(const QString& text);
    void onCreateCopyCheckBoxToggled(bool checked);
    void onOutputNameLineEditTextEdited(const QString& text);
    void onButtonBoxAccepted();

  signals:
    void programCreated(QString friendly_name, QString, const nc::Program& program);
    void requestProgramClose(QString friendly_name);
    void statusMessage(QString msg, int timeout);
    void consoleMessage(QString message);

  private:
    void doTranslation();
};

#endif // TRANSLATEUTILITY_HPP