#include "input.hpp"

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using Num = int32_t;
using Fn = std::function<Num(Num)>;

Fn build_push(Num rhs) {
  return [rhs](Num value) { return value * 10 + rhs; };
}

Fn build_mul(Num rhs) {
  return [rhs](Num value) { return value * rhs; };
}

Fn build_div(Num rhs) {
  return [rhs](Num value) { return value / rhs; };
}

constexpr Num replace(Num from, Num to, Num value) {
  if (value == 0 && from == 0) {
    return to;
  }

  for (Num i{1}; value / i > 0; i *= 10) {
    auto old_digit = (value / i) % 10;
    if (old_digit == from) {
      value += (to - from) * i;
    }
  }

  return value;
}

Fn build_replace(Num from, Num to) {
  return [from, to](Num value) { return replace(from, to, value); };
}

Num bksp(Num value) { return value / 10; }

constexpr Num oct(Num value) {
  Num power_of_8 = 1;
  while (power_of_8 * 8 <= value) {
    power_of_8 *= 8;
  }

  Num oct_value{};

  while (power_of_8 > 0) {
    oct_value = 10 * oct_value + value / power_of_8;
    value %= power_of_8;
    power_of_8 /= 8;
  }

  return oct_value;
}

static_assert(replace(0, 1, 0) == 1);
static_assert(replace(0, 1, 0000) == 1);
static_assert(replace(1, 9, 1111) == 9999);
static_assert(oct(0) == 0);
static_assert(oct(1) == 1);
static_assert(oct(3) == 3);
static_assert(oct(8) == 10);
static_assert(oct(11) == 13);
static_assert(oct(64) == 100);
static_assert(oct(83) == 123);
static_assert(oct(9999) == 23417);

std::vector<Fn> parse(const std::string &line) {
  std::vector<Fn> operations;

  char op;
  Num num1, num2;
  Num *active_num_ptr;

  for (const auto byte : line) {
    switch (byte) {
    case '[':
      op = 0;
      num1 = 0;
      num2 = 0;
      active_num_ptr = &num1;
      break;
    case ']':
      switch (op) {
      case '*':
        std::cerr << "push mul(" << num1 << ")\n";
        operations.push_back(build_mul(num1));
        break;
      case '/':
        std::cerr << "push div(" << num1 << ")\n";
        operations.push_back(build_div(num1));
        break;
      case 'r':
        std::cerr << "push replace(" << num1 << " => " << num2 << ")\n";
        operations.push_back(build_replace(num1, num2));
        break;
      case 'o':
        std::cerr << "push oct\n";
        operations.push_back(oct);
        break;
      case 'b':
        std::cerr << "push bksp\n";
        operations.push_back(bksp);
        break;
      default:
        std::cerr << "push push(" << num1 << ")\n";
        operations.push_back(build_push(num1));
        break;
      }
      break;

    case '*':
      op = '*';
      break;
    case '/':
      op = '/';
      break;

    case '>':
      op = 'r';
      active_num_ptr = &num2;
      break;

    case 'o':
      op = 'o';
      break;
    case 'b':
      op = 'b';
      break;

    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
      *active_num_ptr = *active_num_ptr * 10 + (byte - '0');
      break;

    case 'k':
    case 's':
    case 'p':
    case 'c':
    case 't':
    case ' ':
    case '-':
      break;
    }
  }

  return operations;
}

int main(int argc, char *argv[]) {
  std::ifstream file{open_input(argc, argv)};

  std::string line;
  if (!std::getline(file, line)) {
    std::cerr << "File is empty" << std::endl;
    exit(1);
  }

  auto operations = parse(line);
  std::vector<Num> nums{0};
  std::unordered_set<Num> seen_nums{0};

  size_t iteration_start{};
  size_t iteration_end{};
  size_t part_one_end{0};

  size_t iteration{0};

  while (true) {
    iteration_start = iteration_end;
    iteration_end = nums.size();

    for (size_t i{iteration_start}; i < iteration_end; i++) {
      Num value{nums[i]};

      for (const auto &op : operations) {
        Num new_value{op(value)};

        // constraint in part two but shouldn't infer with part one either: max
        // number after three iterations is 999 (3x [9])
        if (new_value > 9999) {
          continue;
        }

        if (seen_nums.insert(new_value).second) {
          nums.push_back(new_value);
        }
      }
    }

    if (iteration < 3) {
      part_one_end = nums.size();
    }

    if (iteration_end == nums.size()) {
      break;
    }

    iteration++;
  }

  Num sum_part_one{0};
  Num sum_part_two{};
  for (size_t i{0}; i < nums.size(); i++) {
    if (i < part_one_end) {
      sum_part_one += nums[i];
    }
    sum_part_two += nums[i];
  }

  std::printf("%d\n%d\n", sum_part_one, sum_part_two);
}
