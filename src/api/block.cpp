// libnc -- block.cpp
// Author: Will Marshall
// Created: 11/20/2026, 6:26:25 PM

#include <nc/block.hpp>
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <sstream>
#include <iomanip>

void nc::Block::set_flag(int flag) noexcept {
  m_flags |= flag;
}

void nc::Block::unset_flag(int flag) noexcept {
  m_flags ^= flag;
}

bool nc::Block::is_flag(int flag) const noexcept {
  return ((m_flags&flag) == flag);
}

nc::Block::Block(
  nc::Code _code,
  const nc::ParamMap& _params,
  int flags
) : m_code { _code }
  , m_params { _params }
  , m_flags { flags } {}

std::string& strip_all_space_chars(std::string& s) {
  s.erase(
    std::remove_if(
      s.begin(), s.end(),
      [](unsigned char c) { return (std::isspace(c) != 0); }
    ),
    s.end()
  );
  return s;
}

bool try_parse_code(std::string::const_iterator& it, const std::string::const_iterator& end, nc::Code& out, bool& it_moved) {
  if (it == end) { it_moved = false; return false; }
  const char it_char = (*it);
  char code_char;
  switch (it_char) {
    case 'g':
    case 'G':
    case 'm':
    case 'M':
      code_char = it_char;
      break;
    default:
      it_moved = false;
      return false;
  }
  if ((++it) == end) { it_moved = true; return false; }
  it_moved = true;
  if (!static_cast<bool>(std::isdigit(static_cast<unsigned char>(*it)))) {
    it_moved = true;
    return false;
  }
  const std::string::const_iterator digit_start = it;
  std::string::const_iterator digit_end = (it + 1);
  while ((++it) != end) {
    if ((std::isdigit(static_cast<unsigned char>(*it)) == 0) && ((*it) != '.')) {
      digit_end = it;
      break;
    }
  }
  if (it == end) { digit_end = end; }
  double parsed_value;
  try {
    parsed_value = std::stod(std::string(digit_start, digit_end));
  } catch (...) {
    return false; // NOTE: Returns false but moves the iterator as the value was read
  }
  try {
    out = nc::Code::init_and_check(code_char, parsed_value);
  } catch (...) {
    return false;
  }
  return true;
}

bool try_parse_param(std::string::const_iterator& it, const std::string::const_iterator& end, nc::ParamMapEntry& out, bool& it_moved) {
  if (it == end) { it_moved = false; return false; }
  const char it_char = (*it);
  try {
    out.first = nc::Param::init_and_check(it_char);
  } catch (...) {
    it_moved = false;
    return false;
  }
  if (!out.first.contains_comment()) {
    bool negate_needed = false;
    if ((it + 1) == end) { it_moved = false; return false; }
    if ((*(++it)) == '-') { negate_needed = true; ++it; }
    it_moved = true;
    if (it == end) { return false; }
    if (!std::isdigit(static_cast<unsigned char>(*it))) {
      return false;
    }
    const std::string::const_iterator digit_start = it;
    std::string::const_iterator digit_end = (it + 1);
    while ((++it) != end) {
      if ((!std::isdigit(static_cast<unsigned char>(*it))) && ((*it) != '.')) {
        digit_end = it;
        break;
      }
    }
    if (it == end) { digit_end = end; }
    try {
      out.second = std::stod(std::string(digit_start, digit_end));
      if (negate_needed) { out.second *= -1.; }
    } catch (...) {
      return false;
    }
  } else { // contains comment
    if ((it + 1) == end) { it_moved = false; return false; }
    const auto comment_start = (++it);
    std::string::const_iterator comment_end = comment_start;
    it_moved = true;
    bool comment_end_found = false;
    while ((++it) != end) {
      if ((*it) == ')') {
        comment_end = (it++);
        comment_end_found = true;
        break;
      }
    }
    if ((it == end) && (!comment_end_found)) { comment_end = end; }
    out.second = nc::Param::DoubleOrComment(
      std::string(comment_start, comment_end)
    );
  }
  return true;
}

nc::Block nc::Block::parse(std::string s) {
  // NOTE: Strips newlines
  auto loc = s.find_last_not_of("\r\n");
  if (loc != s.npos) {
    s.erase(s.begin() + loc + 1, s.end());
  }
  std::string::const_iterator it = s.begin();
  const std::string::const_iterator end = s.end();
  bool read_attempted = false;

  std::unordered_map<nc::Code, bool> codes_parsed;
  nc::ParamMap params_parsed;
  std::string comment;

  while (it != end) {
    const char it_char = (*it);
    // NOTE: Skips space characters between parsing
    if (std::isspace(static_cast<unsigned char>(it_char)) != 0) {
      ++it;
      continue; 
    }
    if (it_char == ';') {
      (++it);
      while ((it != end) && (std::isspace(static_cast<unsigned char>(*it)) != 0)) {
        ++it;
      }
      const std::string::const_iterator comment_start = it;
      comment = std::string(comment_start, end);
      it = end;
      continue;
    }
    nc::Code code_buf = nc::Code(); // NOTE: Initializes a dummy code instance
    nc::ParamMapEntry param_buf(nc::Param(nc::Param::X), 0.0); // NOTE: Initializes a dummy param instance
    if (try_parse_code(it, end, code_buf, read_attempted)) {
      auto existing_iter = codes_parsed.find(code_buf);
      if (existing_iter != codes_parsed.end()) {
        throw std::invalid_argument(std::string("Invalid GRBL line containing duplicate command: ").append(s));
      }
      codes_parsed.insert_or_assign(code_buf, true);
      continue;
    }
    if (read_attempted) {
      throw std::invalid_argument(std::string("Encountered invalid GRBL line: ").append(s));
    }
    if (try_parse_param(it, end, param_buf, read_attempted)) {
      auto existing_iter = params_parsed.find(param_buf.first);
      if (existing_iter != params_parsed.end()) {
        throw std::invalid_argument(std::string("Invalid GRBL line containing duplicate parameter: ").append(s));
      }
      params_parsed.insert_or_assign(param_buf.first, param_buf.second);
      continue;
    }
    if (read_attempted) {
      throw std::invalid_argument(std::string("Encountered invalid GRBL parameter: ").append(s));
    }
    throw std::invalid_argument(std::string("Encountered invalid GRBL control character in line: ").append(s));
  }

  // if (codes_parsed.empty()) {
  //   throw std::invalid_argument(std::string("No commands encountered in line: ").append(s));
  // }

  int block_flags = NO_FLAGS;
  auto flag_it = codes_parsed.find(nc::Code(nc::Code::G53));
  if (flag_it != codes_parsed.end()) {
    block_flags |= G53_FLAG;
    codes_parsed.erase(flag_it);
  }
  flag_it = codes_parsed.find(nc::Code(nc::Code::G20));
  if (flag_it != codes_parsed.end()) {
    block_flags |= G20_FLAG;
    codes_parsed.erase(flag_it);
  }
  flag_it = codes_parsed.find(nc::Code(nc::Code::G21));
  if (flag_it != codes_parsed.end()) {
    block_flags |= G21_FLAG;
    codes_parsed.erase(flag_it);
  }
  flag_it = codes_parsed.find(nc::Code(nc::Code::G90));
  if (flag_it != codes_parsed.end()) {
    block_flags |= G90_FLAG;
    codes_parsed.erase(flag_it);
  }
  flag_it = codes_parsed.find(nc::Code(nc::Code::G91));
  if (flag_it != codes_parsed.end()) {
    block_flags |= G91_FLAG;
    codes_parsed.erase(flag_it);
  }
  const bool no_codes_left = codes_parsed.empty();
  const nc::Code parsed_code_type = (no_codes_left) ? (nc::Code::NullCode) : ((*codes_parsed.begin()).first);
  // if (no_codes_left && (!params_parsed.empty())) {
  //   throw std::invalid_argument(std::string("Parameters present with no command in line: ").append(s));
  // } else if (codes_parsed.size() > 1) {
  //   throw std::invalid_argument(std::string("Multiple commands present in line: ").append(s));
  // }
  if (codes_parsed.size() > 1) {
    throw std::invalid_argument(std::string("Multiple commands present in line: ").append(s));
  }

  nc::Block ret(parsed_code_type, params_parsed, block_flags);
  if (!comment.empty()) {
    ret.line_end_comment() = comment;
  }
  return ret;
}

std::string nc::Block::as_str() const noexcept {
  std::stringstream ss;
  ss << m_code;
  if (is_g53()) {
    ss << " " << nc::Code(nc::Code::G53);
  }
  for (const nc::ParamMapEntry& param : m_params) {
    ss << " " << param.first << std::fixed << param.second;
  }
  if (!m_line_end_comment.empty()) {
    ss << "; " << m_line_end_comment;
  }
  return ss.str();
}

std::string nc::Block::modal_str() const noexcept {
  
  std::stringstream ss;
  bool is_starting_code = true;
  if (is_g20()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code(nc::Code::G20);
    is_starting_code = false;
  } else if (is_g21()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code(nc::Code::G21);
    is_starting_code = false;
  }
  if (is_g91()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code(nc::Code::G91);
    is_starting_code = false;
  } else if (is_g90()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code(nc::Code::G90);
    is_starting_code = false;
  }
  if (is_g17()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code::G17;
  } else if (is_g18()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code::G18;
  } else if (is_g19()) {
    if (!is_starting_code) { ss << " "; }
    ss << nc::Code::G19;
  }
  return ss.str();
}