// libnc -- src\api\tests\test_param_init_and_check.cpp
// Author: Will Marshall
// Created: 11/22/2026, 6:07:35 PM

#include <nc/param.hpp>
#include <iostream>
#include <stdexcept>

#define ACCEPTABLE_PARAMS \
  X(nc::Param::X, x) \
  X(nc::Param::Y, y) \
  X(nc::Param::Z, z) \
  X(nc::Param::I, i) \
  X(nc::Param::J, j) \
  X(nc::Param::K, k) \
  X(nc::Param::L, l) \
  X(nc::Param::N, n) \
  X(nc::Param::R, r) \
  X(nc::Param::P, p) \
  X(nc::Param::T, t) \
  X(nc::Param::F, f) \
  X(nc::Param::S, s)

int main(int argc, char** argv) {
  const char input_lx_ch = 'x';
  const char input_ux_ch = 'X';
  const char input_ly_ch = 'y';
  const char input_uy_ch = 'Y';
  const char input_lz_ch = 'z';
  const char input_uz_ch = 'Z';
  const char input_li_ch = 'i';
  const char input_ui_ch = 'I';
  const char input_lj_ch = 'j';
  const char input_uj_ch = 'J';
  const char input_lk_ch = 'k';
  const char input_uk_ch = 'K';
  const char input_ll_ch = 'l';
  const char input_ul_ch = 'L';
  const char input_ln_ch = 'n';
  const char input_un_ch = 'N';
  const char input_lr_ch = 'r';
  const char input_ur_ch = 'R';
  const char input_lp_ch = 'p';
  const char input_up_ch = 'P';
  const char input_lt_ch = 't';
  const char input_ut_ch = 'T';
  const char input_lf_ch = 'f';
  const char input_uf_ch = 'F';
  const char input_ls_ch = 's';
  const char input_us_ch = 'S';
  const char input_bad_ch = '=';

  #define X(p, chname) \
    { \
      const nc::Param expected_output(p); \
      try { \
        const nc::Param observed_output = nc::Param::init_and_check( \
          input_l##chname##_ch \
        ); \
        if (expected_output != observed_output) { \
          std::cerr << "For Input: " << input_l##chname##_ch << "\n" \
                    << "Expected Output: " << expected_output << "\n" \
                    << "Observed Output: " << observed_output << "\n\n"; \
          return 1; \
        } \
      } catch (const std::exception& e) { \
        std::cerr << "For Input: " << input_l##chname##_ch << "\n" \
                  << "Encountered exception: " << e.what() << "\n\n"; \
        return 2; \
      } \
      try { \
        const nc::Param observed_output = nc::Param::init_and_check( \
          input_u##chname##_ch \
        ); \
        if (expected_output != observed_output) { \
          std::cerr << "For Input: " << input_u##chname##_ch << "\n" \
                    << "Expected Output: " << expected_output << "\n" \
                    << "Observed Output: " << observed_output << "\n\n"; \
          return 1; \
        } \
      } catch (const std::exception& e) { \
        std::cerr << "For Input: " << input_u##chname##_ch << "\n" \
                  << "Encountered exception: " << e.what() << "\n\n"; \
        return 2; \
      } \
    }
  ACCEPTABLE_PARAMS
  #undef X

  try {
    const nc::Param nonsense_param = nc::Param::init_and_check(input_bad_ch);
    std::cerr << "For Input: " << input_bad_ch << "\n"
              << "Expected std::invalid_argument...\n"
              << "Observed Output: " << nonsense_param << "\n\n";
    return 3;
  } catch (const std::invalid_argument& e) {}

  return 0;
}