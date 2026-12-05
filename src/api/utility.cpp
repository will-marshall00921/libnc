// libnc -- src\api\utility.cpp
// Author: Will Marshall
// Created: 11/22/2026, 4:18:03 PM

#include <nc/utility.hpp>
#include <stdexcept>
#include <fstream>
#include <sstream>

bool is_comment_or_blank_line(const std::string& s) {
  const std::string ignored_chars = " \f\n\r\t\v";
  auto first_checked_pos = s.find_first_not_of(ignored_chars);
  if (first_checked_pos == std::string::npos) {
    return true;
  }
  const char check_char = s[first_checked_pos];
  if ((check_char == ';') || (check_char == '(')) {
    return true;
  }
  return false;
}

nc::Program nc::read_program(const std::string& fpath) {
  std::ifstream file(fpath, std::ios_base::in);
  if (!file.is_open()) {
    throw std::runtime_error(std::string("Failed to open file: ").append(fpath));
  }

  nc::Program program;
  std::string line_read;
  int line_number = 1;
  while (std::getline(file, line_read)) {
    if (is_comment_or_blank_line(line_read)) {
      ++line_number;
      continue;
    }
    try {
      nc::Block block_parsed = nc::Block::parse(line_read);
      program.push_back(block_parsed);
    } catch (const std::exception& e) {
      std::stringstream err_msg;
      err_msg << "Encountered parsing error on line:\n"
              << "[" << line_number << "] | " << line_read << "\n"
              << "\t->" << e.what();
      throw std::runtime_error(err_msg.str());
    }
    ++line_number;
  }

  return program;
}

bool nc::write_program(const std::string& fpath, const Program& prog) noexcept {
  std::ofstream file(fpath, std::ios_base::out);
  if (!file.is_open()) {
    return false;
  }

  for (const nc::Block& block : prog) {
    const std::string block_modal_commands = block.modal_str();
    if (!block_modal_commands.empty()) {
      file << block_modal_commands << "\n";
    }
    const std::string block_command = block.as_str();
    if (!block_command.empty()) { file << block.as_str() << "\n"; }
  }

  return true;
}