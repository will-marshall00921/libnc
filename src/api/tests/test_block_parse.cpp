// libnc -- src\api\tests\test_block_parse.cpp
// Author: Will Marshall
// Created: 11/22/2026, 6:21:10 PM

#include <nc/block.hpp>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char** argv) {
  const std::string input_good_str = "G0 G53 X0 Y0; This is a comment";
  const std::string input_bad_str = "X33 L99\fY325.4!!!!G101.1 G22 ";

  {
    const nc::ParamMap expected_params = {
      {nc::Param::X, 0.0},
      {nc::Param::Y, 0.0}
    };
    const nc::Block expected_output(nc::Code(nc::Code::G0), expected_params, nc::Block::G53_FLAG);
    try {
      const nc::Block observed_output = nc::Block::parse(input_good_str);

      if (!observed_output.is_g53()) {
        std::cerr << "For Input:\n"
                  << "\t" << input_good_str << "\n"
                  << "Expected G53 flag, but did not observe G53 flag\n"
                  << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
        return 1;
      }
      if (observed_output.is_g20()) {
        std::cerr << "For Input:\n"
                  << "\t" << input_good_str << "\n"
                  << "Observed unexpected G20 flag\n"
                  << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
        return 2;
      }
      if (observed_output.is_g21()) {
        std::cerr << "For Input:\n"
                  << "\t" << input_good_str << "\n"
                  << "Observed unexpected G21 flag\n"
                  << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
        return 2;
      }
      if (observed_output.is_g90()) {
        std::cerr << "For Input:\n"
                  << "\t" << input_good_str << "\n"
                  << "Observed unexpected G90 flag\n"
                  << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
        return 2;
      }
      if (observed_output.is_g91()) {
        std::cerr << "For Input:\n"
                  << "\t" << input_good_str << "\n"
                  << "Observed unexpected G91 flag\n"
                  << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
        return 2;
      }

      const nc::ParamMap& observed_params = observed_output.params();
      for (const nc::ParamMapEntry& param : expected_params) {
        const auto observed_it = observed_params.find(param.first);
        if (observed_it == observed_params.end()) {
          std::cerr << "For Input:\n"
                    << "\t" << input_good_str << "\n"
                    << "Expected X parameter but did not observe one\n"
                    << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
          return 3;
        }
        if (param.second != (*observed_it).second) {
          std::cerr << "For Input:\n"
                    << "\t" << input_good_str << "\n"
                    << "Expected " << param.first << " Value: " << param.second << "\n"
                    << "Observed " << param.first << " Value: " << (*observed_it).second << "\n"
                    << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
          return 3;
        }
      }
      for (const nc::ParamMapEntry& obs_param : expected_params) {
        const auto expected_it = expected_params.find(obs_param.first);
        if (expected_it == expected_params.end()) {
          std::cerr << "For Input:\n"
                    << "\t" << input_good_str << "\n"
                    << "Observed Unexpected Parameter: " << obs_param.first << obs_param.second << "\n"
                    << "Parsed Block (no modals): " << observed_output.as_str() << "\n";
          return 4;
        }
      }
    } catch (const std::exception& e) {
      std::cerr << "For Input:\n"
                << "\t" << input_good_str << "\n"
                << "Encountered unexpected exception: " << e.what() << "\n\n";
      return -1;
    }
  }

  try {
    const nc::Block nonsense_block = nc::Block::parse(input_bad_str);
    std::cerr << "For Input:\n"
              << "\t" << input_bad_str << "\n"
              << "Expected std::exception...\n"
              << "Observed Block: " << nonsense_block.as_str() << "\n\n";
    return 5;
  } catch (const std::exception& e) {}

  return 0;
}