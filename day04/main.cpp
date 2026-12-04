#include "input.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

bool try_length(std::string_view barcode, size_t len) {
  // iterate over all instructions of sequence of the given length
  for (size_t i{0}; i < len; i++) {
    char sym{'?'};

    // iterate over all barcode symbols that are covered by the same instruction
    for (size_t j{i}; j < barcode.length(); j += len) {
      if (barcode[j] == '?')
        continue;

      if (sym == '?') {
        sym = barcode[j];
        continue;
      }

      if (sym != barcode[j]) {
        return false;
      }
    }
  }

  return true;
}

uint32_t solve_barcode(std::string_view barcode) {
  for (size_t len{1}; len <= barcode.length(); len++) {
    if (try_length(barcode, len)) {
      return len;
    }
  }

  std::cerr << "No match for barcode " << barcode << std::endl;
  exit(1);
}

int main(int argc, char *argv[]) {
  std::ifstream file{open_input(argc, argv)};

  std::string barcode;
  std::string concatenated_lines;
  uint32_t total_instructions{};

  while (std::getline(file, barcode)) {
    total_instructions += solve_barcode(barcode);
    concatenated_lines.append(barcode);
  }

  printf("%d\n", total_instructions);
  printf("%d\n", solve_barcode(concatenated_lines));
}
