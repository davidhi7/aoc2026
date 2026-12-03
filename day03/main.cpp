#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>

using num = int16_t;

struct Limits {
  num n_rows;
  num n_cols;
};

struct Tree {
  num row;
  num col;

  void print() { printf("%d, %d\n", row, col); }
};

num tree_idx(Tree candidate, Limits limits) {
  return candidate.row * limits.n_cols + candidate.col;
}

bool is_tree(const std::vector<bool> &trees, Tree candidate, Limits limits) {
  if (candidate.row < 0 || candidate.col < 0 ||
      candidate.row >= limits.n_rows || candidate.col >= limits.n_cols) {
    return false;
  }
  return trees[tree_idx(candidate, limits)];
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Expected one argument: input file path" << std::endl;
    exit(1);
  }
  std::ifstream file;
  file.open(argv[1]);
  std::string line;

  std::vector<bool> tree_bitmap;
  std::vector<Tree> tree_list;
  num n_cols{};
  num row{};
  num col{};
  while (std::getline(file, line)) {
    // last line is empty?
    if (!n_cols) {
      n_cols = line.length();
    }
    col = 0;

    for (const auto &c : line) {
      if (c == '#') {
        tree_bitmap.push_back(true);
        tree_list.emplace_back(row, col);
      } else {
        tree_bitmap.push_back(false);
      }

      col++;
    }

    row++;
  }

  Limits limits{.n_rows = row, .n_cols = n_cols};

  uint32_t counter_one{};
  uint32_t counter_two{};
  for (size_t tid_1{0}; tid_1 < tree_list.size(); tid_1++) {
    for (size_t tid_2{0}; tid_2 < tid_1; tid_2++) {
      auto t1{tree_list[tid_1]};
      auto t2{tree_list[tid_2]};

      num d_row{static_cast<num>(t1.row - t2.row)};
      num d_col{static_cast<num>(t1.col - t2.col)};

      // ensure the direction vector (+d_cul, -d_row) orthogonal to the line
      // between t1 and t2 always faces down and/or right
      if (d_row < 0 || d_col < 0) {
        d_row *= -1;
        d_col *= -1;
      }

      Tree t3{static_cast<num>(t1.row + d_col),
              static_cast<num>(t1.col - d_row)};
      Tree t4{static_cast<num>(t2.row + d_col),
              static_cast<num>(t2.col - d_row)};

      if (is_tree(tree_bitmap, t3, limits) &&
          is_tree(tree_bitmap, t4, limits) &&
          tree_idx(t3, limits) > tree_idx(t1, limits) &&
          tree_idx(t4, limits) > tree_idx(t1, limits)) {
        counter_two++;
        if (d_row == 0) {
          counter_one++;
        }
      }
    }
  }

  printf("%d\n%d\n", counter_one, counter_two);
}
