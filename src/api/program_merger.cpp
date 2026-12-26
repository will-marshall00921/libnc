// libnc -- src\api\program_merger.cpp
// Author: Will Marshall
// Created: 12/14/2026, 6:58:26 PM

#include <nc/program_merger.hpp>

nc::ProgramMerger::ProgramMerger() noexcept : m_entries() {}

nc::ProgramMerger& nc::ProgramMerger::removeEntry(std::size_t index) noexcept {
  if (index >= m_entries.size()) { return (*this); }
  m_entries.erase(m_entries.begin() + index);
  return (*this);
}

nc::ProgramMerger& nc::ProgramMerger::append(
  const nc::Program& prog,
  std::size_t n
) {
  if (n == 0) { n = 1; } // NOTE: Does not allow count values of zero
  m_entries.push_back(
    std::move(nc::ProgramMerger::MergeEntry(prog, n))
  );
  return (*this);
}

nc::Program nc::ProgramMerger::merge() const {
  nc::Program ret;
  std::size_t total_lines = 0;
  // TODO: Determine if its faster to iterate through twice, or just allow it to realloc when necessary
  for (const nc::ProgramMerger::MergeEntry& entry : m_entries) {
    nc::Code entry_final_code = entry.program.back().code();
    while ((entry_final_code == nc::Code::M30) || (entry_final_code == nc::Code::M2)) {
      entry.program.erase(std::prev(entry.program.end()));
      entry_final_code = entry.program.back().code();
    }
    total_lines += (
      entry.program.size() * entry.count
    );
  }
  ret.reserve(total_lines);
  for (const nc::ProgramMerger::MergeEntry& entry : m_entries) {
    for (unsigned int n = 0 ; n < entry.count ; ++n) {
      ret.insert(ret.end(), entry.program.begin(), entry.program.end());
    }
  }
  ret.push_back(
    nc::Block(nc::Code::M30, {})
  );
  return ret;
}