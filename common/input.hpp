#pragma once

#include <cassert>
#include <charconv>
#include <concepts>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>
#include <source_location>
#include <string_view>
#include <system_error>

// Opens argv[1] if given, otherwise input.txt next to the calling source file.
// The default argument is evaluated at the call site, so `loc` is the caller's
// location (e.g. dayXX/main.cpp), not this header's.
inline std::ifstream open_input(
    int argc,
    char *argv[],
    std::source_location loc = std::source_location::current()
) {
  std::filesystem::path path{
      argc >= 2
          ? std::filesystem::path{argv[1]}
          : std::filesystem::path{loc.file_name()}.parent_path() / "input.txt"
  };

  std::ifstream file{path};
  if (!file) {
    std::cerr << "Couldn't open file: " << path.string() << std::endl;
    exit(1);
  }
  return file;
}

inline auto split_sv(std::string_view s, char delim) {
  return s | std::views::split(delim) | std::views::transform([](auto r) {
           return std::string_view{r.begin(), r.end()};
         });
}

template <std::integral Num> inline Num parse_int(std::string_view s) {
  if (s.starts_with('+')) {
    s.remove_prefix(1);
  }

  Num n{};
  const char *end{s.data() + s.size()};
  [[maybe_unused]] auto [ptr, ec] = std::from_chars(s.data(), end, n);
  assert(ec == std::errc{} && ptr == end);
  return n;
}
