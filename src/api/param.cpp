// libnc -- param.cpp
// Author: Will Marshall
// Created: 11/22/2026, 2:54:33 PM

#include <nc/param.hpp>
#include <stdexcept>
#include <cctype>
#include <string>

nc::Param nc::Param::init_and_check(char tp) {
  if (std::islower(static_cast<unsigned char>(tp))) { 
    tp = static_cast<char>(std::toupper(static_cast<unsigned char>(tp))); 
  }
  nc::Param::Type param_type;
  switch (tp) {
    case 'X':
    case 'Y':
    case 'Z':
    case 'I':
    case 'J':
    case 'K':
    case 'L':
    case 'N':
    case 'R':
    case 'P':
    case 'T':
    case 'F':
    case 'S':
    case '(':
      param_type = static_cast<nc::Param::Type>(tp);
      break;
    default:
      throw std::invalid_argument(
        std::string("Invalid parameter control character: '").append(tp, 1)
          .append("'!")
      );
  }
  return nc::Param(param_type);
}