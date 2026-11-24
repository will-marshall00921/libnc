// libnc -- code.cpp
// Author: Will Marshall
// Created: 11/20/2026, 6:48:51 PM

#include <nc/code.hpp>
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

nc::Code nc::Code::init_and_check(char c, double x) {
  if (!std::isalpha(c)) {
    throw std::invalid_argument("Control character must be an alphabetic character!");    
  }
  const long long int scaled_x = std::llround(x * 10.);
  if (std::islower(c)) { c = static_cast<char>(std::toupper(static_cast<unsigned char>(c))); }
  std::stringstream err_ss;
  switch (c) {
    case 'G':
      switch (scaled_x) {
        case 0: return G0;
        case 10: return G1;
        case 20: return G2;
        case 30: return G3;
        case 40: return G4;
        case 100: return G10;
        case 170: return G17;
        case 180: return G18;
        case 190: return G19;
        case 200: return G20;
        case 210: return G21;
        case 280: return G28;
        case 281: return G28P1;
        case 300: return G30;
        case 301: return G30P1;
        case 382: return G38P2;
        case 383: return G38P3;
        case 384: return G38P4;
        case 385: return G38P5;
        case 400: return G40;
        case 431: return G43P1;
        case 490: return G49;
        case 530: return G53;
        case 540: return G54;
        case 550: return G55;
        case 560: return G56;
        case 570: return G57;
        case 580: return G58;
        case 590: return G59;
        case 610: return G61;
        case 800: return G80;
        case 900: return G90;
        case 910: return G91;
        case 911: return G91P1;
        case 920: return G92;
        case 921: return G92P1;
        case 930: return G93;
        case 940: return G94;
        default:
          err_ss << "Invalid control value: " << std::fixed << std::setprecision(1)
                 << x << " for control character '" << c << "'!";
          throw std::invalid_argument(err_ss.str());
      }
    case 'M':
      switch (scaled_x) {
        case 0: return M0;
        case 10: return M1;
        case 20: return M2;
        case 30: return M3;
        case 40: return M4;
        case 50: return M5;
        case 80: return M8;
        case 90: return M9;
        case 300: return M30;
        default:
          err_ss << "Invalid control value: " << std::fixed << std::setprecision(1)
                 << x << " for control character '" << c << "'!";
          throw std::invalid_argument(err_ss.str());
      }
    default:
      err_ss << "Invalid control character: '" << c << "'!";
      throw std::invalid_argument(err_ss.str());
  }
}

std::ostream& nc::operator << (std::ostream& os, nc::Code c) noexcept {
  switch (c.type()) {
    case nc::Code::G0: return (os << "G0");
    case nc::Code::G1: return (os << "G1");
    case nc::Code::G2: return (os << "G2");
    case nc::Code::G3: return (os << "G3");
    case nc::Code::G4: return (os << "G4");
    case nc::Code::G10: return (os << "G10");
    case nc::Code::G17: return (os << "G17");
    case nc::Code::G18: return (os << "G18");
    case nc::Code::G19: return (os << "G19");
    case nc::Code::G20: return (os << "G20");
    case nc::Code::G21: return (os << "G21");
    case nc::Code::G28: return (os << "G28");
    case nc::Code::G28P1: return (os << "G28.1");
    case nc::Code::G30: return (os << "G30");
    case nc::Code::G30P1: return (os << "G30.1");
    case nc::Code::G38P2: return (os << "G38.2");
    case nc::Code::G38P3: return (os << "G38.3");
    case nc::Code::G38P4: return (os << "G38.4");
    case nc::Code::G38P5: return (os << "G38.5");
    case nc::Code::G40: return (os << "G40");
    case nc::Code::G43P1: return (os << "G43.1");
    case nc::Code::G49: return (os << "G49");
    case nc::Code::G53: return (os << "G53");
    case nc::Code::G54: return (os << "G54");
    case nc::Code::G55: return (os << "G55");
    case nc::Code::G56: return (os << "G56");
    case nc::Code::G57: return (os << "G57");
    case nc::Code::G58: return (os << "G58");
    case nc::Code::G59: return (os << "G59");
    case nc::Code::G61: return (os << "G61");
    case nc::Code::G80: return (os << "G80");
    case nc::Code::G90: return (os << "G90");
    case nc::Code::G91: return (os << "G91");
    case nc::Code::G91P1: return (os << "G91.1");
    case nc::Code::G92: return (os << "G92");
    case nc::Code::G92P1: return (os << "G92.1");
    case nc::Code::G93: return (os << "G93");
    case nc::Code::G94: return (os << "G94");
    case nc::Code::M0: return (os << "M0");
    case nc::Code::M1: return (os << "M1");
    case nc::Code::M2: return (os << "M2");
    case nc::Code::M3: return (os << "M3");
    case nc::Code::M4: return (os << "M4");
    case nc::Code::M5: return (os << "M5");
    case nc::Code::M8: return (os << "M8");
    case nc::Code::M9: return (os << "M9");
    case nc::Code::M30: return (os << "M30");
    case nc::Code::NullCode:
    default:
      return os;
  }
}