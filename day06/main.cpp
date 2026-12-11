#include "input.hpp"
#include "linalg.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <format>
#include <fstream>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

using Num = int16_t;
using Vec2 = linalg::Vec2<Num>;
using Mat2 = linalg::Mat2<Num>;

constexpr Vec2 l1_abs{47, 30};
constexpr Vec2 l2_abs{29, 59};
constexpr Vec2 l3_abs{56, 35};

struct Light {
  bool present{false};
  uint8_t adj_count{0};
  std::array<Num, 4> adj;
};

std::unordered_set<Num>
bfs_distance(Num start, Num distance, std::vector<Light> &lights) {
  std::queue<std::pair<Num, Num>> queue{};
  std::unordered_set<Num> visited{};
  std::unordered_set<Num> candidates{};

  queue.push(std::make_pair(start, 0));
  visited.insert(start);
  while (!queue.empty()) {
    auto node{queue.front()};
    queue.pop();

    for (size_t i{0}; i < lights[node.first].adj_count; i++) {
      auto adj{lights[node.first].adj[i]};
      if (visited.insert(adj).second) {
        if (node.second + 1 == distance) {
          candidates.insert(adj);
        } else {
          queue.push(std::make_pair(adj, node.second + 1));
        }
      }
    }
  }

  return candidates;
}

Num bfs_find(Num start, Num dest, std::vector<Light> &lights) {
  std::queue<std::pair<Num, Num>> queue{};
  std::unordered_set<Num> visited{};
  std::unordered_set<Num> candidates{};

  queue.push(std::make_pair(start, 0));
  visited.insert(start);
  while (!queue.empty()) {
    auto node{queue.front()};
    queue.pop();

    if (node.first == dest) {
      return node.second;
    }

    for (size_t i{0}; i < lights[node.first].adj_count; i++) {
      auto adj{lights[node.first].adj[i]};

      if (visited.insert(adj).second) {
        queue.push(std::make_pair(adj, node.second + 1));
      }
    }
  }

  return -1;
}

Vec2 get_rel_coords(
    Num corner_tl,
    Num corner_tr,
    Num dest,
    std::vector<Light> &lights,
    Num grid_side_length
) {
  auto dest_dist_tl{bfs_find(corner_tl, dest, lights)};
  auto dest_dist_tr{bfs_find(corner_tr, dest, lights)};
  Num dest_y{
      static_cast<Num>((dest_dist_tl + dest_dist_tr - grid_side_length + 1) / 2)
  };
  Num dest_x{static_cast<Num>(dest_dist_tl - dest_y)};

  return {dest_x, dest_y};
}

constexpr Num vdot(Vec2 lhs, Vec2 rhs) {
  return static_cast<Num>(lhs[0] * rhs[0] + lhs[1] + rhs[1]);
}

int main(int argc, char *argv[]) {
  std::ifstream file{open_input(argc, argv)};

  std::string line;
  std::vector<Light> lights{};
  while (std::getline(file, line)) {
    std::string_view s{line};
    auto pos = s.find('-');
    auto from_str{s.substr(0, pos)};
    auto to_list{s.substr(pos + 1, s.length())};

    Num from;
    std::from_chars(from_str.begin(), from_str.end(), from);

    for (const auto to :
         to_list | std::views::split(',') | std::views::transform([](auto s) {
           Num to;
           std::from_chars(s.begin(), s.end(), to);
           return to;
         })) {
      if (lights.size() <= static_cast<size_t>(std::max(from, to))) {
        lights.resize(std::max(from, to) + 1);
      }

      auto &light_from{lights[from]};
      light_from.present = true;
      assert(light_from.adj_count <= 3);
      light_from.adj[light_from.adj_count++] = to;

      auto &light_to{lights[to]};
      light_to.present = true;
      assert(light_to.adj_count <= 3);
      light_to.adj[light_to.adj_count++] = from;
    }
  }

  size_t corners_found{0};
  std::array<Num, 3> corners;
  size_t count{0};

  for (const auto &[idx, light] :
       std::views::zip(std::views::iota(static_cast<Num>(0)), lights)) {
    // lights vector is not dense
    if (light.present) {
      count++;
    } else {
      continue;
    }

    if (corners_found < 3 && light.adj_count == 2) {
      corners[corners_found++] = idx;
    }
  }

  Num grid_side_length{static_cast<Num>(std::sqrt(static_cast<Num>(count)))};

  assert(grid_side_length * grid_side_length == static_cast<Num>(count));

  Num distance_to_center{static_cast<Num>(grid_side_length - 1)};

  std::unordered_set<Num> corner_1_candidates{
      bfs_distance(corners[0], distance_to_center, lights)
  };

  std::unordered_set<Num> corner_2_candidates{
      bfs_distance(corners[1], distance_to_center, lights)
  };

  std::unordered_set<Num> corner_3_candidates{
      bfs_distance(corners[2], distance_to_center, lights)
  };

  for (const auto num : corner_1_candidates) {
    if (corner_2_candidates.contains(num)
        && corner_3_candidates.contains(num)) {
      std::println("{}", num);
      break;
    }
  }

  // Arbitrary reference point (0, 0)
  auto corner_tl{corners[0]};

  // Arbitrary reference point (n-1, 0). Must share the grid border with
  // corner_tl, if it dones't we use another point
  auto corner_tr{corners[1]};
  if (bfs_find(corner_tl, corner_tr, lights) > grid_side_length - 1) {
    corner_tr = corners[2];
  }

  auto l1_rel{
      get_rel_coords(corner_tl, corner_tr, 1, lights, grid_side_length)
  };
  auto l2_rel{
      get_rel_coords(corner_tl, corner_tr, 2, lights, grid_side_length)
  };
  auto l3_rel{
      get_rel_coords(corner_tl, corner_tr, 3, lights, grid_side_length)
  };
  auto l2026_rel{
      get_rel_coords(corner_tl, corner_tr, 2026, lights, grid_side_length)
  };

  Mat2 t1{l2_rel - l1_rel, l3_rel - l1_rel};
  Mat2 t2{l2_abs - l1_abs, l3_abs - l1_abs};

  // t = t2 * t1^-1 = (t2 * adj(t1)) / det(t1), maps rel vectors to abs
  // vectors. Division by det(t1) after matmul so we don't need floats
  Num t1_det{t1.det()};
  assert(t1_det != 0); // base vectors must not be collinear
  Mat2 t_scaled{t2 * t1.adj()};
  assert(t_scaled.divisible_by(t1_det));
  Mat2 t{t_scaled / t1_det};

  auto l2026_abs{l1_abs + t * (l2026_rel - l1_rel)};

  std::println("{}", l2026_abs);
}
