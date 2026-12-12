#include "input.hpp"
#include "linalg.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <format>
#include <fstream>
#include <functional>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

using Num = int64_t;
using Id = uint64_t;
using Vec2I = linalg::Vec2<Num>;

template <class... Ts> struct overloaded : Ts... {
  using Ts::operator()...;
};

template <class K, class V>
V *try_get(std::unordered_map<K, V> &map, const K &key) {
  auto it = map.find(key);
  return it != map.end() ? &it->second : nullptr;
}

struct AbsInstr {
  Id result;
  Vec2I pos;
};

struct RelInst {
  Id result;
  Id reference;
  Vec2I offset;

  void print(const std::vector<std::string> &ids_reverse) const {
    std::println(
        "{} is {} from {}", ids_reverse[result], offset, ids_reverse[reference]
    );
  }
};

struct BetweenInst {
  Id result;
  std::array<Id, 2> reference;

  void print(const std::vector<std::string> &ids_reverse) const {
    std::println(
        "{} is between {} and {}", ids_reverse[result],
        ids_reverse[reference[0]], ids_reverse[reference[1]]
    );
  }
};

Vec2I parse_coords(std::string_view coords) {
  auto nums = split_sv(coords, ',') | std::views::transform(parse_int<Num>);

  return {*nums.begin(), *(++nums.begin())};
}

std::variant<AbsInstr, RelInst, BetweenInst> parse_instruction(
    std::string_view line,
    std::function<Id(std::string_view)> lookup
) {
  auto tokens{split_sv(line, ' ')};
  auto it = tokens.begin();

  Id id{lookup(*it++)};
  it++; // second token is always "is"

  auto relation{*it++};
  if (relation == "at") {
    AbsInstr abs{id, parse_coords(*it++)};
    return abs;
  } else if (relation == "between") {
    auto base_1{lookup(*it++)};
    it++; // is always "and"
    auto base_2{lookup(*it++)};
    BetweenInst between{id, {base_1, base_2}};
    return between;
  } else {
    Vec2I offset{parse_coords(relation)};
    it++; // is always "from"
    auto base{lookup(*it++)};
    RelInst rel{id, base, offset};
    return rel;
  }
}

int main(int argc, char *argv[]) {
  std::ifstream file{open_input(argc, argv)};

  std::unordered_map<std::string, Id> ids{};
  ids.insert({"SHOVEL", 0});
  ids.insert({"X", 1});

  std::unordered_map<Id, Vec2I> known_locations;
  std::vector<std::variant<RelInst, BetweenInst>> insts;

  std::string line;
  while (std::getline(file, line)) {
    auto instr = parse_instruction(line, [&ids](auto sv) {
      auto [it, inserted] = ids.try_emplace(std::string{sv}, ids.size());
      return it->second;
    });

    std::visit(
        overloaded{
            [&](const AbsInstr &abs) {
              known_locations.insert({abs.result, abs.pos});
            },
            [&](const auto &other) { insts.push_back(other); },
        },
        instr
    );
  }

  // Ids are dense (0..n-1), so a vector indexed by id is an id-ordered map
  std::vector<std::string> ids_reverse(ids.size());
  for (const auto &[name, id] : ids) {
    ids_reverse[id] = name;
  }

  std::vector<std::vector<double>> mat{};
  size_t cols{ids.size() + 2};

  for (const auto &i : insts) {
    // last two elements for x/y constants
    std::vector<double> row(cols, 0.);

    // Build row, inline known variables if possible
    // optimization: if all can be inlined, drop the equation
    std::visit(
        overloaded{
            [&](const RelInst &i) {
              // row[ids.size() - 1 - i.result] = 1;
              // row[ids.size() - 1 - i.reference] = -1;
              // row[cols - 2] = i.offset.x();
              // row[cols - 1] = i.offset.y();

              Vec2I b{i.offset};
              if (auto result = try_get(known_locations, i.result); result) {
                b -= *result;
              } else {
                row[ids.size() - 1 - i.result] = 1;
              }

              if (auto reference = try_get(known_locations, i.reference);
                  reference) {
                b += *reference;
              } else {
                row[ids.size() - 1 - i.reference] = -1;
              }

              row[cols - 2] = b.x();
              row[cols - 1] = b.y();
            },

            [&](const BetweenInst &i) {
              // row[ids.size() - 1 - i.result] = -2;
              // row[ids.size() - 1 - i.reference[0]] = 1;
              // row[ids.size() - 1 - i.reference[1]] = 1;

              Vec2I b{};
              if (auto result = try_get(known_locations, i.result); result) {
                b += 2 * *result;
              } else {
                row[ids.size() - 1 - i.result] = -2;
              }

              if (auto ref0 = try_get(known_locations, i.reference[0]); ref0) {
                b -= *ref0;
              } else {
                row[ids.size() - 1 - i.reference[0]] = 1;
              }

              if (auto ref1 = try_get(known_locations, i.reference[1]); ref1) {
                b -= *ref1;
              } else {
                row[ids.size() - 1 - i.reference[1]] = 1;
              }

              row[cols - 2] = b.x();
              row[cols - 1] = b.y();
            }
        },
        i
    );

    mat.push_back(row);
  }

  // Gaussian elimination, row echelon form
  size_t pivot_row{0};
  size_t pivot_col{0};
  while (pivot_row < mat.size() && pivot_col < mat[0].size() - 2) {
    double abs_max{};
    size_t i_max{pivot_row};

    for (size_t i{pivot_row}; i < mat.size(); ++i) {
      double abs = std::abs(mat[i][pivot_col]);
      if (abs > abs_max) {
        i_max = i;
        abs_max = abs;
      }
    }

    if (abs_max == 0) {
      ++pivot_col;
      continue;
    }

    std::swap(mat[pivot_row], mat[i_max]);
    // Eliminate from every row below
    for (size_t i{pivot_row + 1}; i < mat.size(); ++i) {
      double f = mat[i][pivot_col] / mat[pivot_row][pivot_col];
      mat[i][pivot_col] = 0;
      // all fields up before pivot_col are already 0
      for (size_t j{pivot_col + 1}; j < mat[0].size(); ++j) {
        mat[i][j] -= mat[pivot_row][j] * f;
      }
    }
    ++pivot_row;
    ++pivot_col;
  }

  auto &row_s{mat[mat.size() - 1 - ids["SHOVEL"]]};
  double s_coeff = row_s[ids.size() - 1 - ids["SHOVEL"]];
  double s_x = row_s[row_s.size() - 2] / s_coeff;
  double s_y = row_s[row_s.size() - 1] / s_coeff;
  std::println("{},{}", s_x, s_y);

  auto &row_x{mat[mat.size() - 1 - ids["X"]]};
  double x_coeff = row_x[ids.size() - 1 - ids["X"]];
  double x_x = row_x[row_x.size() - 2] / x_coeff;
  double x_y = row_x[row_x.size() - 1] / x_coeff;
  std::println("{},{}", x_x, x_y);
}
