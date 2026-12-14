// libnc -- param.hpp
// Author: Will Marshall
// Created: 11/19/2026, 4:50:05 PM

#ifndef LIBNC_PARAM_HPP
#define LIBNC_PARAM_HPP

/** @file param.hpp
 * Defines the nc::Param class and related methods
 */

#include <ostream>
#include <string>
#include <unordered_map>
#include <utility>

#ifndef LIBNC_EXPORT
  #if (defined(_WIN32) || defined(__MINGW32__)) && (defined(LIBNC_BUILD)) && (!defined(LIBNC_STATIC))
    #define LIBNC_EXPORT __declspec(dllexport)
  #elif (defined(_WIN32) || defined(__MINGW32__)) && (!defined(LIBNC_STATIC))
    #define LIBNC_EXPORT __declspec(dllimport)
  #else
    #define LIBNC_EXPORT
  #endif
#endif // LIBNC_EXPORT

namespace nc {
  /**
   * Represents a parameter within a GRBL G-Code block
   */
  class LIBNC_EXPORT Param {
    public:
      /**
       * The parameter type
       */
      enum Type {
        X = 'X', ///< A x-position parameter
        Y = 'Y', ///< A y-position parameter
        Z = 'Z', ///< A z-position parameter
        I = 'I', ///< A x-offset parameter
        J = 'J', ///< A y-offset parameter
        K = 'K', ///< A z-offset parameter
        L = 'L', ///< Loop cycle count/G10 flag parameter
        N = 'N', ///< Line number parameter
        R = 'R', ///< Arc radius parameter
        P = 'P', ///< General use parameter
        T = 'T', ///< Tool selection parameter
        F = 'F', ///< Feed rate parameter, modal
        S = 'S', ///< Spindle speed/laser power parameter, modal
        InlineComment = '(', ///< Inline comments represented as a parameter
      };

      /**
       * A basic container for either a double value or an inline comment
       */
      class DoubleOrComment {
        double m_double_val;
        bool m_contains_comment;
        std::string m_comment_str;

        public:
          /**
           * Double initializing constructor
           * @param x The double value to initialize with
           */
          inline DoubleOrComment(double x) noexcept : m_double_val { x }
                                                    , m_contains_comment { false }
                                                    , m_comment_str() {}
          
          /**
           * Comment initializing constructor
           * @param s
           */
          inline explicit DoubleOrComment(const std::string& s) : m_double_val { 0.0 }
                                                                , m_contains_comment { true }
                                                                , m_comment_str(s) {}
          
          /**
           * Copy constructor
           * @param other The instance to copy
           */
          DoubleOrComment(const DoubleOrComment& other) = default;
          /**
           * Move constructor
           * @param other The instance to move
           */
          DoubleOrComment(DoubleOrComment&& other) noexcept = default;

          /**
           * Destructor
           */
          ~DoubleOrComment() noexcept = default;

          /**
           * Copy assignment operator
           * @param other The instance to copy
           * @returns *this
           */
          DoubleOrComment& operator = (const DoubleOrComment& other) = default;
          /**
           * Move assignment operator
           * @param other The instance to move
           * @returns *this
           */
          DoubleOrComment& operator = (DoubleOrComment&& other) noexcept = default;

          /**
           * Cast to double reference
           * @returns A reference to the contained double value
           */
          operator double&() noexcept { return m_double_val; }
          /**
           * Cast to const double reference
           * @returns A non-modifiable reference to the contained double value
           */
          operator const double&() const noexcept { return m_double_val; }

          DoubleOrComment& operator *= (double rhs) noexcept {
            m_double_val *= rhs;
            return (*this);
          }

          DoubleOrComment& operator += (double rhs) noexcept {
            m_double_val += rhs;
            return (*this);
          }

          DoubleOrComment& operator -= (double rhs) noexcept {
            m_double_val -= rhs;
            return (*this);
          }

          DoubleOrComment& operator /= (double rhs) noexcept {
            m_double_val /= rhs;
            return (*this);
          }

          inline bool contains_comment() const noexcept { return m_contains_comment; }
          inline std::string comment() const noexcept { return m_comment_str; }
          inline std::string comment(const std::string& s) {
            auto old_s = m_comment_str;
            m_contains_comment = true;
            m_comment_str = s;
            return old_s;
          }
      };

    private: 
      Type m_type;

    public:
      /**
       * Initializing constructor
       * @param tp The type to initialize with
       */
      inline constexpr Param(Type tp) noexcept : m_type { tp } {}
      /**
       * Copy constructor
       * @param other The instance to copy
       */
      inline constexpr Param(const Param& other) noexcept : m_type { other.m_type } {}
      /**
       * Move constructor
       * @param other The instance to move
       */
      inline Param(Param&& other) noexcept = default;

      /**
       * Destructor
       */
      inline ~Param() noexcept = default;

      /**
       * Copy assignment operator
       * @param other The instance to copy
       * @returns *this
       */
      inline Param& operator = (const Param& other) noexcept = default;
      /**
       * Move assignment operator
       * @param other The instance to move
       * @returns *this
       */
      inline Param& operator = (Param&& other) noexcept = default;

      /**
       * Read the stored type
       * @returns The value of the stored type
       */
      inline const Type& type() const noexcept { return m_type; }

      /**
       * Equality comparison operator
       * @param other The instance to compare against
       * @returns True if both instances contain the same type, false otherwise
       */
      inline constexpr bool operator == (const Param& other) const noexcept { return (m_type == other.m_type); }
      /**
       * Inequality comparison operator
       * @param other The instance to compare against
       * @returns True if the two instances contain different types, false otherwise
       */
      inline constexpr bool operator != (const Param& other) const noexcept { return (m_type != other.m_type); }

      /**
       * Initialize from a character and check for a valid parameter
       * @param tp The character representing the desired type
       * @returns The parameter represented by the given character
       * @exception Throws std::invalid_argument if the given character does not result in a valid parameter
       */
      static Param init_and_check(char tp);

      bool contains_comment() const noexcept { return m_type == InlineComment; }
  };

  /**
   * Stream insertion operator
   * @param os The output stream
   * @param p The nc::Param to insert in the stream
   * @returns os
   */
  inline std::ostream& operator << (std::ostream& os, Param p) noexcept { return (os << static_cast<char>(p.type())); }

  inline std::ostream& operator << (std::ostream& os, Param::DoubleOrComment x) noexcept {
    return (
      (x.contains_comment()) ? (os << x.comment() << ")") : (os << static_cast<const double&>(x))
    );
  }

  /**
   * Alias for a map using nc::Param as the key type and Param::DoubleOrComment as the value type
   */
  using ParamMap = std::unordered_map<Param, Param::DoubleOrComment>;
  /**
   * Alias for a std::pair containing a nc::Param and a double/comment value
   */
  using ParamMapEntry = std::pair<Param, Param::DoubleOrComment>;

  inline double operator + (Param::DoubleOrComment lhs, double rhs) {
    return (lhs += rhs);
  }

  inline double operator - (Param::DoubleOrComment lhs, double rhs) {
    return (lhs -= rhs);
  }

  inline double operator * (Param::DoubleOrComment lhs, double rhs) {
    return (lhs *= rhs);
  }

  inline double operator / (Param::DoubleOrComment lhs, double rhs) {
    return (lhs /= rhs);
  }
}

/**
 * Hash specialization for the nc::Param class
 */
template <>
struct std::hash<nc::Param> {
  /**
   * Hash the param data into a unique integer representation
   * @param p The parameter to hash
   * @returns A std::size_t unique to the parameters stored type
   */
  std::size_t operator () (const nc::Param& p) const noexcept {
    return static_cast<std::size_t>(static_cast<char>(p.type()));
  }
};

#endif // LIBNC_PARAM_HPP