#include <array>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

constexpr uint8_t distinct_colors = 6;

template <class T> inline void do_not_optimize(T const &value) {
  asm volatile("" : : "r,m"(value) : "memory");
}

struct Color {
  uint8_t mapped;

  static Color map(char c) {
    switch (c) {
    case 'r':
      return {0};
    case 'o':
      return {1};
    case 'y':
      return {2};
    case 'g':
      return {3};
    case 'b':
      return {4};
    case 'v':
      return {5};
    }

    std::cerr << "invalid input char " << c << std::endl;
    exit(1);
  }
};

constexpr uint8_t distance(const Color from, const Color to) {
  auto distance = (distinct_colors + to.mapped - from.mapped) % distinct_colors;
  if (distance == 0) {
    return distinct_colors;
  } else {
    return distance;
  }
}

uint32_t part_one(const std::string_view line) {
  uint32_t acc{};
  Color prev{0};
  for (const auto &c : line) {
    Color next{Color::map(c)};
    acc += distance(prev, next);
    prev = next;
  }

  return acc;
}

uint32_t part_two(const std::string_view line) {
  std::array<uint32_t, distinct_colors> counts{};

  for (const auto &c : line) {
    Color col{Color::map(c)};
    counts[col.mapped]++;
  }

  uint32_t acc{distinct_colors * counts[0]};
  Color prev{0};
  for (uint8_t color{distinct_colors - 1}; color > 0; color--) {
    if (counts[color] == 0) {
      continue;
    }

    acc += distance(prev, {color});
    acc += distinct_colors * (counts[color] - 1);
    prev = {color};
  }

  return acc;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Expected one argument: input file path" << std::endl;
    exit(1);
  }
  std::ifstream file;
  file.open(argv[1]);

  std::string line;
  std::getline(file, line);

  printf("%d\n%d\n", part_one(line), part_two(line));
}

namespace tests {
constexpr Color r{.mapped = 0};
constexpr Color o{.mapped = 1};
constexpr Color y{.mapped = 2};
constexpr Color g{.mapped = 3};
constexpr Color b{.mapped = 4};
constexpr Color v{.mapped = 5};

static_assert(distance(r, r) == 6);
static_assert(distance(o, o) == 6);
static_assert(distance(r, o) == 1);
static_assert(distance(r, y) == 2);
static_assert(distance(r, g) == 3);
static_assert(distance(o, v) == 4);
static_assert(distance(v, r) == 1);
static_assert(distance(v, b) == 5);
} // namespace tests
