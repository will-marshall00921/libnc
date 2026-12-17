// libnc -- src\ncutil\programmanager.hpp
// Author: Will Marshall
// Created: 12/16/2026, 6:51:16 PM

#ifndef PROGRAMMANAGER_HPP
#define PROGRAMMANAGER_HPP

#include <QtCore/QString>
#include <QtCore/QObject>
#include <QtCore/QStringList>

#include <vector>
#include <cstddef>
#include <string>

#include <nc/utility.hpp>

class ProgramManager : public QObject {
  Q_OBJECT

  public:
    struct ProgramEntry {
      std::string friendly_name;
      nc::Program program;
    };

  private:
    std::vector<ProgramEntry> m_entries;

  public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    inline ProgramManager(QObject* parent = nullptr) : QObject(parent) {}

    inline std::size_t index_of_entry(const QString& friendly_name) const noexcept {
      std::size_t index = 0;
      for (; index < m_entries.size() ; ++index) {
        const auto& entry = m_entries[index];
        if (entry.friendly_name.compare(friendly_name.toStdString()) == 0) { return index; }
      }
      return (index = npos);
    }

    inline const ProgramEntry& get_entry(std::size_t entry_index) const noexcept {
      static const ProgramEntry empty_entry{};
      return ((entry_index >= m_entries.size()) ? (empty_entry) : (m_entries[entry_index]));
    }

    inline bool contains_entry(const QString& friendly_name) const noexcept {
      for (const auto& entry : m_entries) {
        if (entry.friendly_name.compare(friendly_name.toStdString()) == 0) { return true; }
      }
      return false;
    }

    QStringList entry_list() const noexcept {
      QStringList ret;
      for (const auto& entry : m_entries) {
        ret.append(QString::fromStdString(entry.friendly_name));
      }
      return ret;
    }

  public slots:
    inline void addEntry(const QString& friendly_name, const nc::Program& program) {
      m_entries.push_back(
        {
          friendly_name.toStdString(),
          program
        }
      );
    }
    inline void removeEntry(const QString& friendly_name) {
      const auto entry_index = index_of_entry(friendly_name);
      if (entry_index == npos) { return; }
      m_entries.erase(m_entries.begin() + entry_index);
    }
    inline void removeEntryAt(std::size_t entry_index) {
      if (entry_index >= m_entries.size()) { return; }
      m_entries.erase(m_entries.begin() + entry_index);
    }
};

#endif // PROGRAMMANAGER_HPP