#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <utility>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Expected one argument: input file path" << std::endl;
    return 1;
  }
  std::ifstream file;
  file.open(argv[1]);
  std::string string;
  std::unordered_map<uint32_t, uint32_t> map;
  while (std::getline(file, string)) {
    uint32_t key{0};
    for (size_t i{0}; i < string.length(); i++) {
      key *= 10;
      key += static_cast<uint32_t>(string.at(i) - '0');
    }

    map[key] += 1;
  }

  std::array<uint32_t, 3> most_frequent{};
  std::array<uint32_t, 3> least_frequent{};
  for (size_t pass{0}; pass < 3; pass++) {
    uint32_t max_key{}, max_val{};
    uint32_t min_key{}, min_val{std::numeric_limits<uint32_t>::max()};
    for (const auto &pair : map) {
      if (pair.second > max_val) {
        max_key = pair.first;
        max_val = pair.second;
      }

      if (pair.second < min_val) {
        min_key = pair.first;
        min_val = pair.second;
      }
    }

    // Incorrect if there are less than 6 distinct keys
    map.erase(max_key);
    map.erase(min_key);
    most_frequent[pass] = max_key;
    least_frequent[pass] = min_key;
  }

  std::cout << "most frequent keys: " << most_frequent[0] << " * "
            << most_frequent[1] << " * " << most_frequent[2] << " = "
            << most_frequent[0] * most_frequent[1] * most_frequent[2]
            << std::endl;
  std::cout << "least frequent keys: " << least_frequent[0] << " * "
            << least_frequent[1] << " * " << least_frequent[2] << " = "
            << least_frequent[0] * least_frequent[1] * least_frequent[2]
            << std::endl;

  file.close();
}
