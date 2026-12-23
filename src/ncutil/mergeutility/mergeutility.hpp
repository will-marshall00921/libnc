// libnc -- src\ncutil\mergeutility.hpp
// Author: Will Marshall
// Created: 12/16/2026, 6:18:41 PM

#ifndef MERGEUTILITY_HPP
#define MERGEUTILITY_HPP

#include <QtWidgets/QDialog>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <vector>
#include <cstddef>

#include <fileinputwidget.hpp>
#include <programmanager.hpp>

#include <nc/utility.hpp>

namespace Ui {
  class MergeUtility;
}

class MergeUtility : public QDialog {
  Q_OBJECT

  public:
    struct GuiMergeEntry {
      QString friendly_name;
      std::size_t repeat_count;

      GuiMergeEntry() : friendly_name(), repeat_count { 1 } {}
      GuiMergeEntry(const QString& name, std::size_t count = 1) : friendly_name(name)
                                                                , repeat_count { count }
                                                                {}
    };

  private:
    Ui::MergeUtility* ui;
    bool m_should_close_sources;
    QString m_output_name;
    std::vector<FileInputWidget*> m_input_widgets;
    const ProgramManager* m_program_manager;
    const QStringList m_possible_entries_cache;

  public:
    MergeUtility(
      const ProgramManager* manager,
      const std::vector<GuiMergeEntry>& inputs = {},
      QWidget* parent = nullptr
    );

    ~MergeUtility() noexcept;

  private slots:
    void onAddInputButtonClicked();
    void onCloseSourcesCheckBoxToggled(bool checked);
    void onOutputLineEditTextChanged(const QString& text);
    void onButtonBoxAccepted();
    void onButtonBoxRejected();

    void onFileInputWidgetRequestRemoval(int index);

  signals:
    void programCreated(QString friendly_name, QString, const nc::Program& program);
    void requestProgramClose(QString friendly_name);
    void statusMessage(QString msg, int timeout);
    void consoleMessage(QString message);

  private:
    void mergeSelections();
};

#endif // MERGEUTILITY_HPP