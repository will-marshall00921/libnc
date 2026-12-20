// libnc -- src\api\tests\test_translate_program.cpp
// Author: Will Marshall
// Created: 12/17/2026, 6:06:43 PM

#include <nc/utility.hpp>
#include <iostream>
#include <cmath>

bool within_a_millionth(double x1, double x2) noexcept {
  return (std::abs(x1 - x2) < 1e-6);
}

int main(int argc, char** argv) {
  const std::string input_fpath = "test_program.nc";
  const double input_dx = 5.0;
  const double input_dy = -5.0;
  const double input_dz = 0.0;
  nc::Program expected_output = {
    nc::Block(nc::Code::NullCode, {{nc::Param::InlineComment, nc::Param::DoubleOrComment("full line CAD-style comment")}}),
    nc::Block(nc::Code::NullCode, {}, nc::Block::G91_FLAG | nc::Block::G21_FLAG),
    nc::Block(nc::Code::G0, {{nc::Param::InlineComment, nc::Param::DoubleOrComment("an inline comment")}, {nc::Param::X, 0.0}, {nc::Param::Y, 0.0}}),
    nc::Block(nc::Code::NullCode, {}, nc::Block::G21_FLAG | nc::Block::G90_FLAG),
    nc::Block(nc::Code::G1, {{nc::Param::X, 0.3 + input_dx}, {nc::Param::Y, 0. + input_dy}, {nc::Param::F, 100.}}),
    nc::Block(nc::Code::M3, {{nc::Param::S, 1000.}}),
    nc::Block(nc::Code::G2, {{nc::Param::X, 0. + input_dx}, {nc::Param::Y, 0. + input_dy}, {nc::Param::I, -0.3}, {nc::Param::J, 0.}}),
    nc::Block(nc::Code::G1, {{nc::Param::X, -0.6 + input_dx}, {nc::Param::Y, 0. + input_dy}}),
    nc::Block(nc::Code::M5, {}),
    nc::Block(nc::Code::G0, {{nc::Param::X, 0.3 + input_dx}, {nc::Param::Y, 0.3 + input_dy}}),
    nc::Block(nc::Code::M3, {{nc::Param::S, 1000.}}),
    nc::Block(nc::Code::G1, {{nc::Param::X, 0. + input_dx}, {nc::Param::Y, -0.6 + input_dy}}),
    nc::Block(nc::Code::M5, {}),
    nc::Block(nc::Code::G0, {{nc::Param::X, 0.}, {nc::Param::Y, 0.}}, nc::Block::G53_FLAG),
    nc::Block(nc::Code::M30, {})
  };
  expected_output[1].line_end_comment() = "some comment";
  nc::Program observed_output;
  try {
    observed_output = nc::translate_program(nc::read_program(input_fpath), input_dx, input_dy, input_dz);
  } catch (const std::exception& e) {
    std::cerr << "Caught exception: " << e.what() << "\n\n";
    return 1;
  }
  if (observed_output.empty()) {
    std::cerr << "Unexpected empty output!\n\n";
    return 1;
  }
  if (observed_output.size() != expected_output.size()) {
    std::cerr << "Output differs in size than expected!\n\n";
    return 1;
  }
  auto expected_it = expected_output.begin();
  auto observed_it = observed_output.begin();
  int line_number = 1;
  while ((expected_it != expected_output.end()) && (observed_it != observed_output.end())) {
    const nc::ParamMap& expected_param_map = expected_it->params();
    const nc::ParamMap& observed_param_map = observed_it->params();
    auto expected_param_it = expected_param_map.begin();
    auto observed_param_it = observed_param_map.begin();
    if (expected_it->code() != observed_it->code()) {
      std::cerr << "Block code changed!\n"
                << "At line: " << line_number << "\n"
                << "Expected Code: " << expected_it->code() << "\n"
                << "Observed Code: " << observed_it->code() << "\n\n";
      return 1;
    }
    const std::string expected_modal_str = expected_it->modal_str();
    const std::string observed_modal_str = observed_it->modal_str();
    if (expected_modal_str.compare(observed_modal_str) != 0) {
      std::cerr << "Modal flags changed!\n"
                << "At line: " << line_number << "\n"
                << "Expected Modal String: " << expected_modal_str << "\n"
                << "Observed Modal String: " << observed_modal_str << "\n\n";
      return 1;
    }
    while ((expected_param_it != expected_param_map.end()) && (observed_param_it != observed_param_map.end())) {
      if (expected_param_it->first != observed_param_it->first) {
        std::cerr << "Parameter order changed or unexpected parameter found!\n"
                  << "At line " << line_number << "\n"
                  << "Expected Parameter: " << expected_param_it->first << "\n"
                  << "Observed Parameter: " << observed_param_it->first << "\n\n";
        return 1;
      }
      const auto& expected_param_val = expected_param_it->second;
      const auto& observed_param_val = observed_param_it->second;
      const bool expected_param_is_comment = expected_param_val.contains_comment();
      const bool observed_param_is_comment = observed_param_val.contains_comment();
      // NOTE: The earlier check for matching param codes ensures both must be comments simultaneously...
      if (expected_param_is_comment && observed_param_is_comment) {
        const std::string expected_comment = expected_param_val.comment();
        const std::string observed_comment = observed_param_val.comment();
        if (expected_comment.compare(observed_comment) != 0) {
          std::cerr << "Unexpected comment change!\n"
                    << "At line " << line_number << "\n"
                    << "Expected Comment: " << expected_comment << "\n"
                    << "Observed Comment: " << observed_comment << "\n\n";
          return 1;
        }
      } else {
        if (!within_a_millionth(static_cast<const double&>(expected_param_val), static_cast<const double&>(observed_param_val))) {
          std::cerr << "Value differs from expected!\n"
                    << "At line " << line_number << "\n"
                    << "Expected Value: " << static_cast<const double&>(expected_param_val) << "\n"
                    << "Observed Value: " << static_cast<const double&>(observed_param_val) << "\n\n";
          return 1;
        }
      }
      ++expected_param_it;
      ++observed_param_it;
    }
    ++observed_it;
    ++expected_it;
    ++line_number;
  }
  return 0;
}