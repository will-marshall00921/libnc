// libnc -- block.hpp
// Author: Will Marshall
// Created: 11/19/2026, 4:31:01 PM

#ifndef LIBNC_BLOCK_HPP
#define LIBNC_BLOCK_HPP

#include <nc/code.hpp>
#include <nc/param.hpp>

#include <string>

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
  class LIBNC_EXPORT Block {
    Code m_code;
    ParamMap m_params;

    int m_flags;

    protected:
      // ==== Flag Methods ====

      void set_flag(int flag) noexcept;
      
      void unset_flag(int flag) noexcept;
      
      bool is_flag(int flag) const noexcept;

    public:
      // ==== Flags ====

      static constexpr int NO_FLAGS = 0;
      static constexpr int G53_FLAG = 1;
      static constexpr int G20_FLAG = (1 << 1);
      static constexpr int G21_FLAG = (1 << 2);
      static constexpr int G90_FLAG = (1 << 3);
      static constexpr int G91_FLAG = (1 << 4);
      static constexpr int G17_FLAG = (1 << 5);
      static constexpr int G18_FLAG = (1 << 6);
      static constexpr int G19_FLAG = (1 << 7);

      // ==== Constructors/Destructors/Assigment ====

      Block(Code _code, const ParamMap& _params, int flags = 0);
      Block(const Block& other) = default;
      Block(Block&& other) noexcept = default;

      ~Block() noexcept = default;

      Block& operator = (const Block& other) = default;
      Block& operator = (Block&& other) noexcept = default;

      // ==== Flag Shorthands ====

      inline void set_g53() noexcept { set_flag(G53_FLAG); }
      inline void unset_g53() noexcept { unset_flag(G53_FLAG); }
      inline bool is_g53() const noexcept { return is_flag(G53_FLAG); }

      inline void set_g20() noexcept { set_flag(G20_FLAG); }
      inline void unset_g20() noexcept { unset_flag(G20_FLAG); }
      inline bool is_g20() const noexcept { return is_flag(G20_FLAG); }

      inline void set_g21() noexcept { set_flag(G21_FLAG); }
      inline void unset_g21() noexcept { unset_flag(G21_FLAG); }
      inline bool is_g21() const noexcept { return (is_flag(G21_FLAG)); }

      inline void set_g91() noexcept { set_flag(G91_FLAG); }
      inline void unset_g91() noexcept { unset_flag(G91_FLAG); }
      inline bool is_g91() const noexcept { return is_flag(G91_FLAG); }

      inline void set_g90() noexcept { set_flag(G90_FLAG); }
      inline void unset_g90() noexcept { unset_flag(G90_FLAG); }
      inline bool is_g90() const noexcept { return (is_flag(G90_FLAG)); }

      inline void set_g17() noexcept { set_flag(G17_FLAG); }
      inline void unset_g17() noexcept { unset_flag(G17_FLAG); }
      inline bool is_g17() const noexcept { return (is_flag(G17_FLAG)); }

      inline void set_g18() noexcept { set_flag(G18_FLAG); }
      inline void unset_g18() noexcept { unset_flag(G18_FLAG); }
      inline bool is_g18() const noexcept { return is_flag(G18_FLAG); }

      inline void set_g19() noexcept { set_flag(G19_FLAG); }
      inline void unset_g19() noexcept { unset_flag(G19_FLAG); }
      inline bool is_g19() const noexcept { return is_flag(G19_FLAG); }

      // ==== Parameter Access

      inline const ParamMap& params() const noexcept { return m_params; }
      inline ParamMap& params() noexcept { return m_params; }

      inline const Code& code() const noexcept { return m_code; }
      inline Code& code() noexcept { return m_code; }

      // ==== Utility ====

      static Block parse(std::string s);

      std::string as_str() const noexcept;

      std::string modal_str() const noexcept;

      Block() = delete;
  };
}

#endif // LIBNC_BLOCK_HPP