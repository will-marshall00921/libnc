// libnc -- src\api\tests\test_code_init_and_check.cpp
// Author: Will Marshall
// Created: 11/22/2026, 5:33:56 PM

#include <nc/code.hpp>
#include <iostream>
#include <stdexcept>

#define ACCEPTABLE_CODES \
  X(nc::Code::G0, g, 0) \
  X(nc::Code::G1, g, 1) \
  X(nc::Code::G2, g, 2) \
  X(nc::Code::G3, g, 3) \
  X(nc::Code::G4, g, 4) \
  X(nc::Code::G10, g, 10) \
  X(nc::Code::G17, g, 17) \
  X(nc::Code::G18, g, 18) \
  X(nc::Code::G19, g, 19) \
  X(nc::Code::G20, g, 20) \
  X(nc::Code::G21, g, 21) \
  X(nc::Code::G28, g, 28) \
  X(nc::Code::G30, g, 30) \
  X(nc::Code::G30P1, g, 30p1) \
  X(nc::Code::G38P2, g, 38p2) \
  X(nc::Code::G38P3, g, 38p3) \
  X(nc::Code::G38P4, g, 38p4) \
  X(nc::Code::G38P5, g, 38p5) \
  X(nc::Code::G40, g, 40) \
  X(nc::Code::G43P1, g, 43p1) \
  X(nc::Code::G49, g, 49) \
  X(nc::Code::G53, g, 53) \
  X(nc::Code::G54, g, 54) \
  X(nc::Code::G55, g, 55) \
  X(nc::Code::G56, g, 56) \
  X(nc::Code::G57, g, 57) \
  X(nc::Code::G58, g, 58) \
  X(nc::Code::G59, g, 59) \
  X(nc::Code::G61, g, 61) \
  X(nc::Code::G80, g, 80) \
  X(nc::Code::G90, g, 90) \
  X(nc::Code::G91, g, 91) \
  X(nc::Code::G91P1, g, 91p1) \
  X(nc::Code::G92, g, 92) \
  X(nc::Code::G92P1, g, 92p1) \
  X(nc::Code::G93, g, 93) \
  X(nc::Code::G94, g, 94) \
  X(nc::Code::M0, m, 0) \
  X(nc::Code::M1, m, 1) \
  X(nc::Code::M2, m, 2) \
  X(nc::Code::M3, m, 3) \
  X(nc::Code::M4, m, 4) \
  X(nc::Code::M5, m, 5) \
  X(nc::Code::M8, m, 8) \
  X(nc::Code::M9, m, 9) \
  X(nc::Code::M30, m, 30)

int main(int argc, char** argv) {
  const char input_lg_ch = 'g';
  const char input_ug_ch = 'G';
  const char input_lm_ch = 'm';
  const char input_um_ch = 'M';
  const char input_bad_ch = '$';
  const double input_0_val = 0.;
  const double input_1_val = 1.;
  const double input_2_val = 2.;
  const double input_3_val = 3.;
  const double input_4_val = 4.;
  const double input_5_val = 5.;
  const double input_8_val = 8.;
  const double input_9_val = 9.;
  const double input_10_val = 10.;
  const double input_17_val = 17.;
  const double input_18_val = 18.;
  const double input_19_val = 19.;
  const double input_20_val = 20.;
  const double input_21_val = 21.;
  const double input_28_val = 28.;
  const double input_28p1_val = 28.1;
  const double input_30_val = 30.;
  const double input_30p1_val = 30.1;
  const double input_38p2_val = 38.2;
  const double input_38p3_val = 38.3;
  const double input_38p4_val = 38.4;
  const double input_38p5_val = 38.5;
  const double input_40_val = 40.;
  const double input_43p1_val = 43.1;
  const double input_49_val = 49.;
  const double input_53_val = 53.;
  const double input_54_val = 54.;
  const double input_55_val = 55.;
  const double input_56_val = 56.;
  const double input_57_val = 57.;
  const double input_58_val = 58.;
  const double input_59_val = 59.;
  const double input_61_val = 61.;
  const double input_80_val = 80.;
  const double input_90_val = 90.;
  const double input_91_val = 91.;
  const double input_91p1_val = 91.1;
  const double input_92_val = 92.;
  const double input_92p1_val = 92.1;
  const double input_93_val = 93.;
  const double input_94_val = 94.;
  const double input_bad_val = 101.1;

  #define X(c, chname, valname) \
    { \
      const nc::Code expected_output(c); \
      try { \
        nc::Code observed_output = nc::Code::init_and_check( \
          input_l##chname##_ch , input_##valname##_val \
        ); \
        if (expected_output != observed_output) { \
          std::cerr << "For Inputs:\n" \
                    << "\t(" << input_l##chname##_ch << ", " << input_##valname##_val << ")\n" \
                    << "Expected Output: " << expected_output << "\n" \
                    << "Observed Output: " << observed_output << "\n\n"; \
          return 1; \
        } \
      } catch (const std::exception& e) { \
        std::cerr << "For Inputs:\n" \
                  << "\t(" << input_l##chname##_ch << ", " << input_##valname##_val << ")\n" \
                  << "Encountered Error: " << e.what() << "\n\n"; \
        return 2; \
      } \
      try { \
        nc::Code observed_output = nc::Code::init_and_check( \
          input_u##chname##_ch , input_##valname##_val \
        ); \
        if (expected_output != observed_output) { \
          std::cerr << "For Inputs:\n" \
                    << "\t(" << input_u##chname##_ch << ", " << input_##valname##_val << ")\n" \
                    << "Expected Output: " << expected_output << "\n" \
                    << "Observed Output: " << observed_output << "\n\n"; \
          return 1; \
        } \
      } catch (const std::exception& e) { \
        std::cerr << "For Inputs:\n" \
                  << "\t(" << input_u##chname##_ch << ", " << input_##valname##_val << ")\n" \
                  << "Encountered Error: " << e.what() << "\n\n"; \
        return 2; \
      } \
    }
  ACCEPTABLE_CODES
  #undef X

  try {
    nc::Code nonsense_code = nc::Code::init_and_check(input_bad_ch, input_bad_val);
    std::cerr << "For Inputs:\n"
              << "\t(" << input_bad_ch << ", " << input_bad_val << ")\n"
              << "Expected std::invalid_argument...\n"
              << "Observed Code: " << nonsense_code << "\n\n";
    return 3;
  } catch (const std::invalid_argument& e) {}
  try {
    nc::Code nonsense_code = nc::Code::init_and_check(input_bad_ch, input_0_val);
    std::cerr << "For Inputs:\n"
              << "\t(" << input_bad_ch << ", " << input_0_val << ")\n"
              << "Expected std::invalid_argument...\n"
              << "Observed Code: " << nonsense_code << "\n\n";
    return 3;
  } catch (const std::invalid_argument& e) {}
  try {
    nc::Code nonsense_code = nc::Code::init_and_check(input_ug_ch, input_bad_val);
    std::cerr << "For Inputs:\n"
              << "\t(" << input_ug_ch << ", " << input_bad_val << ")\n"
              << "Expected std::invalid_argument...\n"
              << "Observed Code: " << nonsense_code << "\n\n";
    return 3;
  } catch (const std::invalid_argument& e) {}

  return 0;
}