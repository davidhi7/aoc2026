#pragma once

#include <cstdlib>
#include <fstream>
#include <iostream>

inline std::ifstream open_input(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Expected one argument: input file path" << std::endl;
    exit(1);
  }
  std::ifstream file{argv[1]};
  if (!file) {
    std::cerr << "Couldn't open file: " << argv[1] << std::endl;
    exit(1);
  }
  return file;
}
