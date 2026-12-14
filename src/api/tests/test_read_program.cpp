// libnc -- src\api\tests\test_read_program.cpp
// Author: Will Marshall
// Created: 11/23/2026, 5:40:55 PM

#include <nc/utility.hpp>
#include <iostream>
#include <stdexcept>
#include <cmath>

bool within_a_millionth(double x1, double x2) noexcept {
  return (std::abs(x1 - x2) <= 1E-6);
}

int main(int argc, char** argv) {
  const std::string input_fpath = "test_program.nc";
  nc::Program expected_output = {
    nc::Block(nc::Code::NullCode, {{nc::Param::InlineComment, nc::Param::DoubleOrComment("full line CAD-style comment")}}),
    nc::Block(nc::Code::NullCode, {}, nc::Block::G90_FLAG | nc::Block::G21_FLAG),
    nc::Block(nc::Code::G0, {{nc::Param::InlineComment, nc::Param::DoubleOrComment("an inline comment")}, {nc::Param::X, 0.0}, {nc::Param::Y, 0.0}}),
    nc::Block(nc::Code::NullCode, {}, nc::Block::G21_FLAG | nc::Block::G91_FLAG),
    nc::Block(nc::Code::G1, {{nc::Param::X, 0.3}, {nc::Param::Y, 0.}, {nc::Param::F, 100.}}),
    nc::Block(nc::Code::M3, {{nc::Param::S, 1000.}}),
    nc::Block(nc::Code::G2, {{nc::Param::X, 0.}, {nc::Param::Y, 0.}, {nc::Param::I, -0.3}, {nc::Param::J, 0.}}),
    nc::Block(nc::Code::G1, {{nc::Param::X, -0.6}, {nc::Param::Y, 0.}}),
    nc::Block(nc::Code::M5, {}),
    nc::Block(nc::Code::G0, {{nc::Param::X, 0.3}, {nc::Param::Y, 0.3}}),
    nc::Block(nc::Code::M3, {{nc::Param::S, 1000.}}),
    nc::Block(nc::Code::G1, {{nc::Param::X, 0.}, {nc::Param::Y, -0.6}}),
    nc::Block(nc::Code::M5, {}),
    nc::Block(nc::Code::G0, {{nc::Param::X, 0.}, {nc::Param::Y, 0.}}, nc::Block::G53_FLAG),
    nc::Block(nc::Code::M30, {})
  };
  expected_output[1].line_end_comment() = "some comment";

  try {
    const nc::Program observed_output = nc::read_program(input_fpath);
    if (observed_output.empty()) {
      std::cerr << "Unexpected empty output reading from 'test_program.nc'!\n\n";
      return 1;
    }
    if (observed_output.size() != expected_output.size()) {
      std::cerr << "Reading program 'test_program.nc'\n"
                << "Expected " << expected_output.size() << " lines\n"
                << "Observed " << observed_output.size() << " lines\n\n";
      return 1;
    }
    auto expected_it = expected_output.begin();
    auto observed_it = observed_output.begin();
    int line_number = 1;
    while ((expected_it != expected_output.end()) && (observed_it != observed_output.end())) {
      if (expected_it->code() != observed_it->code()) {
        std::cerr << "Reading program 'test_program.nc'\n"
                  << "At line " << line_number << "\n"
                  << "Expected Code: " << expected_it->code() << "\n"
                  << "Observed Code: " << observed_it->code() << "\n"
                  << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
        return 1;
      }
      const bool g53_flags[2] = {expected_it->is_g53(), observed_it->is_g53()};
      if (g53_flags[0] != g53_flags[1]) {
        std::cerr << "Reading program 'test_program.nc'\n"
                  << "At line " << line_number << "\n"
                  << "Expected G53 Flag: " << std::boolalpha << g53_flags[0] << "\n"
                  << "Observed G53 Flag: " << g53_flags[1] << "\n"
                  << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
        return 1;
      }
      const bool g20_flags[2] = {expected_it->is_g20(), observed_it->is_g20()};
      if (g20_flags[0] != g20_flags[1]) {
        std::cerr << "Reading program 'test_program.nc'\n"
                  << "At line " << line_number << "\n"
                  << "Expected G20 Flag: " << std::boolalpha << g20_flags[0] << "\n"
                  << "Observed G20 Flag: " << g20_flags[1] << "\n"
                  << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
        return 1;
      }
      const bool g21_flags[2] = {expected_it->is_g21(), observed_it->is_g21()};
      if (g21_flags[0] != g21_flags[1]) {
        std::cerr << "Reading program 'test_program.nc'\n"
                  << "At line " << line_number << "\n"
                  << "Expected G21 Flag: " << std::boolalpha << g21_flags[0] << "\n"
                  << "Observed G21 Flag: " << g21_flags[1] << "\n"
                  << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
        return 1;
      }
      const bool g91_flags[2] = {expected_it->is_g91(), observed_it->is_g91()};
      if (g91_flags[0] != g91_flags[1]) {
        std::cerr << "Reading program 'test_program.nc'\n"
                  << "At line " << line_number << "\n"
                  << "Expected G91 Flag: " << std::boolalpha << g91_flags[0] << "\n"
                  << "Observed G91 Flag: " << g91_flags[1] << "\n"
                  << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
        return 1;
      }
      const bool g90_flags[2] = {expected_it->is_g90(), observed_it->is_g90()};
      if (g90_flags[0] != g90_flags[1]) {
        std::cerr << "Reading program 'test_program.nc'\n"
                  << "At line " << line_number << "\n"
                  << "Expected G90 Flag: " << std::boolalpha << g90_flags[0] << "\n"
                  << "Observed G90 Flag: " << std::boolalpha << g90_flags[1] << "\n"
                  << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
        return 1;
      }
      const nc::ParamMap& expected_param_map = expected_it->params();
      const nc::ParamMap& observed_param_map = observed_it->params();
      for (const nc::ParamMapEntry& expected_param_entry : expected_param_map) {
        const nc::Param& expected_param = expected_param_entry.first;
        auto observed_param_entry_it = observed_param_map.find(expected_param);
        if (observed_param_entry_it == observed_param_map.end()) {
          std::cerr << "Reading program 'test_program.nc'\n"
                    << "At line " << line_number << "\n"
                    << "Expected parameter '" << expected_param << "' but did not observe one!\n"
                    << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
          return 1;
        }
        if (!within_a_millionth(expected_param_entry.second, observed_param_entry_it->second)) {
          std::cerr << "Reading program 'test_program.nc'\n"
                    << "At line " << line_number << "\n"
                    << "Expected '" << expected_param << "' Value: " << expected_param_entry.second << "\n"
                    << "Observed '" << expected_param << "' Value: " << observed_param_entry_it->second << "\n"
                    << "Parsed Block (no modals): " << observed_it->as_str() << "\n\n";
          return 1;
        }
      }
      for (const nc::ParamMapEntry& observed_param_entry : observed_param_map) {
        const nc::Param& observed_param = observed_param_entry.first;
        auto expected_param_entry_it = expected_param_map.find(observed_param);
        if (expected_param_entry_it == expected_param_map.end()) {
          std::cerr << "Reading program 'test_program.nc'\n"
                    << "At line " << line_number << "\n"
                    << "Encountered unexpected '" << observed_param << "' parameter!\n\n";
          return 1;
        }
      }
      ++observed_it;
      ++expected_it;
      ++line_number;
    }
  } catch (const std::exception& e) {
    std::cerr << "Reading program 'test_program.nc'\n"
              << "Encountered unexpected exception: " << e.what() << "\n\n";
    return -1;
  }
  return 0;
}