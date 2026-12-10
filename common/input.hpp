#pragma once

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <source_location>

// Opens argv[1] if given, otherwise input.txt next to the calling source file.
// The default argument is evaluated at the call site, so `loc` is the caller's
// location (e.g. dayXX/main.cpp), not this header's.
inline std::ifstream
open_input(int argc, char *argv[],
           std::source_location loc = std::source_location::current()) {
  std::filesystem::path path{
      argc >= 2 ? std::filesystem::path{argv[1]}
                : std::filesystem::path{loc.file_name()}.parent_path() /
                      "input.txt"};

  std::ifstream file{path};
  if (!file) {
    std::cerr << "Couldn't open file: " << path.string() << std::endl;
    exit(1);
  }
  return file;
}
