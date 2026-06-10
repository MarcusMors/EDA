// Copyright (C) 2025 José Enrique Vilca Campana
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.


// #include <bits/stdc++.h>
#include <algorithm>
#include <map>
#include <numeric>
#include <ranges>
#include <vector>

#define debugging

#ifdef debugging
#define DEBUG(x) cout << (x) << std::flush
#define DEBUGLN(x) cout << (x) << endl
#else
#define DEBUG(x)
#define DEBUGLN(x)
#endif

#define pb push_back
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
// #define token_to_replace token_replacing

using namespace std;
using ui = unsigned;
using stream = std::stringstream;
using ii = std::pair<int, int>;
using vi = std::vector<int>;
using vii = std::vector<ii>;
using vvii = std::vector<vii>;
using vvi = std::vector<vi>;

template<class T, class U> std::ostream &operator<<(ostream &os, pair<T, U> v)
{
  return os << "(" << v.first << "," << v.second << ")";
}
template<class T> std::ostream &operator<<(ostream &os, vector<T> v)
{
  for (auto &&e : v) { os << e << " "; }
  return os;
}


using namespace std;


enum struct split_pick_point {
  average = 0,
  median,
  dimension_mid,
  sliding_mid,
  /* Start with the midpoint, but "slide" the split plane to the nearest point if all points lie on one side. Prevents
     empty subtrees and handles clustered data better than pure midpoint. */
  surface_area_heuristic,
  /* Optimize for query performance (e.g., ray tracing) by evaluating cost estimates at candidate split planes. Chooses
     splits minimizing expected traversal costs. Computationally intensive but query-optimal. */
  equal_points,
  /* Modify median split to handle duplicate values by splitting between groups of identical coordinates. Ensures
     balanced trees even with duplicates. */
  geometric_mean,// used for skewed datasets.
  imaginary,
  size = 8,
};

enum struct split_pick_dimension {
  intercalate = 0,
  shortest,
  longest,
  widest_spread,
  narrowest_spread,
  max_normalization,// max_coverage,
  min_normalization,// min_coverage,
  normalized,
  surface_area_heuristic,
  imaginary,
  size = 5,
};

constexpr size_t to_size_t(split_pick_point v) noexcept { return static_cast<size_t>(v); }
constexpr size_t to_size_t(split_pick_dimension v) noexcept { return static_cast<size_t>(v); }

enum struct kd_tree_node {
  store_points_as_nodes,
  create_new_nodes,
};


template<class T, size_t page_size> struct KD_tree_Node
{
  using Point = vector<T>;
  Point p{};
  size_t dim{};
  KD_tree_Node *left{ nullptr };
  KD_tree_Node *right{ nullptr };
  // Point *leaf{ nullptr };
  vector<Point> leaf{};
  size_t size;
};


struct KD_tree_config
{
  const split_pick_point pick_point_method{};
  const split_pick_dimension pick_dimension_method{};

  auto split() {};
};


template<class T> struct Range
{
  T min{ numeric_limits<T>::max() };
  T max{ numeric_limits<T>::min() };
  T diff() const { return max - min; }
};

const auto do_nothing_true = []([[__attribute_maybe_unused__]] auto lhs, [[__attribute_maybe_unused__]] auto rhs) {
  return true;
};
const auto do_nothing_false = []([[__attribute_maybe_unused__]] auto lhs, [[__attribute_maybe_unused__]] auto rhs) {
  return false;
};

const auto lhs_lt_rhs = [](auto lhs, auto rhs) { return lhs < rhs; };
const auto lhs_le_rhs = [](auto lhs, auto rhs) { return lhs <= rhs; };
const auto lhs_gt_rhs = [](auto lhs, auto rhs) { return lhs > rhs; };
const auto lhs_ge_rhs = [](auto lhs, auto rhs) { return lhs >= rhs; };

template<class T, std::size_t page_size = 4096> class KD_tree
{
private:
  using Node = KD_tree_Node<T, 1>;
  using Point = vector<T>;
  using Range = Range<T>;

  Node *root{};

  KD_tree_config config{
    .pick_point_method = split_pick_point::average,
    .pick_dimension_method = split_pick_dimension::intercalate,
  };

  Point split_average(Point *t_begin, Point *t_end, size_t t_d)
  {
    Point average_p{};
    average_p[t_d] =
      accumulate(t_begin, t_end, 0, [&t_d](int acc, Point t_p) { return acc + t_p[t_d]; }) / t_begin->size();

    return average_p;
  }

  Point split_median(Point *t_begin, Point *t_end, size_t t_d)
  {
    size_t sz = (t_end - t_begin);
    size_t dims = t_begin->size();
    Point median_p = {};

    if (dims % 2 == 0) {
      median_p[t_d] = ((*(t_begin + (sz / 2) - 1))[t_d] + (*(t_begin + (sz / 2)))[t_d]) / 2;
    } else {
      median_p[t_d] = (*(t_begin + (sz / 2)))[t_d];
    }

    return median_p;
  }

  Point split_dimension_mid(Point *begin, Point *end, size_t t_d)
  {
    Point p;
    p[t_d] = (*(begin + ((end - begin) / 2) + begin))[t_d];
    return p;
  }

  Point split_sliding_mid(Point *t_begin, Point *t_end, size_t t_d)
  {
    /* Start with the midpoint, but "slide" the split plane to the nearest point if all points lie on one side.
    Prevents
       empty subtrees and handles clustered data better than pure midpoint. */
    //
    Point p;
    return p;
  }
  Point split_surface_area_heuristic(Point *t_begin, Point *t_end, size_t t_d)
  {
    /* Optimize for query performance (e.g., ray tracing) by evaluating cost estimates at candidate split planes.
Chooses
   splits minimizing expected traversal costs. Computationally intensive but query-optimal. */

    ;
    Point p;
    return p;
  }
  Point split_equal_points(Point *t_begin, Point *t_end, size_t t_d)
  {
    /* Modify median split to handle duplicate values by splitting between groups of identical coordinates. Ensures
         balanced trees even with duplicates. */
    ;
    Point p;
    return p;
  }

  int split_geometric_mean(Point *t_begin, Point *t_end, size_t t_d)
  {
    // used for skewed datasets.
    Point p;
    return p;
  }
  Point split_imaginary(Point *t_begin, Point *t_end, size_t t_d)
  {
    // TODO: wtf should i do?
    Point p;
    return p;
  }


  tuple<Point, size_t> split(Point *begin, Point *end, size_t curr_dim, vector<Range> t_rs)
  {
    auto [point_picking_method, dim_picking_method] = config;
    size_t next_dim{};
    size_t dims = begin->size();

    vector<Range> l_rs(dims);

    for (int i = 0; i < dims; i++) {
      Range r{};
      for (auto p : ranges::subrange(begin, end)) {
        r.min = min(r.min, p[i]);
        r.max = max(r.max, p[i]);
      }
      l_rs[i] = r;
    }

    const T min = numeric_limits<T>::max();
    const T max = numeric_limits<T>::min();
    const T min_ratio = 1 + 1;
    const T max_ratio = 0 - 1;

    auto calculate_next_dim = [&](auto operation, auto t_compare, T sentinel) {
      for (size_t i = 0; i < dims; i++) {
        T diff = operation(i);
        if (t_compare(diff, sentinel)) {
          next_dim = i;
          sentinel = diff;
        }
      }
    };

    auto get_dim_diff = [&](size_t i) { return t_rs[i].diff(); };
    auto get_local_dim_diff = [&](size_t i) { return l_rs[i].diff(); };
    auto get_dim_ratio = [&](size_t i) { return l_rs[i].diff() / t_rs[i].diff(); };

    switch (dim_picking_method) {
    case split_pick_dimension::intercalate: next_dim = curr_dim + 1 % dims; break;
    case split_pick_dimension::shortest: calculate_next_dim(get_dim_diff, lhs_lt_rhs, min); break;
    case split_pick_dimension::longest: calculate_next_dim(get_dim_diff, lhs_gt_rhs, max); break;
    case split_pick_dimension::narrowest_spread: calculate_next_dim(get_local_dim_diff, lhs_lt_rhs, min); break;
    case split_pick_dimension::widest_spread: calculate_next_dim(get_local_dim_diff, lhs_gt_rhs, max); break;
    case split_pick_dimension::min_normalization: calculate_next_dim(get_dim_ratio, lhs_lt_rhs, min_ratio); break;
    case split_pick_dimension::max_normalization: calculate_next_dim(get_dim_ratio, lhs_gt_rhs, max_ratio); break;
    case split_pick_dimension::surface_area_heuristic: break;
    case split_pick_dimension::imaginary: break;

    default: break;
    }

    sort(begin, end, [&next_dim](auto lhs, auto rhs) { return lhs[next_dim] < rhs[next_dim]; });
    // pick_next_point
    switch (point_picking_method) {
    case split_pick_point::average: return { split_average(begin, end, next_dim), next_dim };
    case split_pick_point::median: return { split_median(begin, end, next_dim), next_dim };
    case split_pick_point::dimension_mid: return split_dimension_mid(begin, end, next_dim, t_rs);
    case split_pick_point::sliding_mid: return split_sliding_mid(begin, end, next_dim, t_rs);
    case split_pick_point::surface_area_heuristic: return split_surface_area_heuristic(begin, end, next_dim);
    case split_pick_point::equal_points: return split_equal_points(begin, end, next_dim);
    case split_pick_point::geometric_mean: return split_geometric_mean(begin, end, next_dim);
    case split_pick_point::imaginary: return split_imaginary(begin, end, next_dim);
    }
    // return [ point, next_dim ];
  }


  Node *build(Point *begin, Point *end, vector<Range> t_rs, size_t t_d = 0)
  {
    if (end - begin <= page_size) {
      auto* leaf_ptr = new Point{
        .leaf = vector<Point>(begin,end)
        .size = end-begin; 
      };
      return leaf_ptr;
    }

    // if (begin >= end) { return nullptr; }
    size_t dims = begin->size();

    auto mid = begin + ((end - begin) / 2);

    // Point split_node = split(ps, t_d, t_rs);
    auto [split_node, dim] = split(begin, end, t_d, t_rs);

    auto left_rs = t_rs;
    left_rs[dim].max = split_node[dim];

    auto right_rs = t_rs;
    right_rs[dim].min = split_node[dim];

    Node *node_ptr = new Node{
      .point = split_node,
      .dim = dim,
      .left = build(begin, mid, left_rs, dim),
      .right = build(mid + 1, end, right_rs, dim),
    };
    node_ptr -> size = node_ptr->left.size + node_ptr->right.size;

    // node_ptr->left = build(begin, mid, temp_rs, dim);
    // node_ptr->right = build(mid + 1, end, temp_rs, dim);

    return node_ptr;
  }

  void clear(Node *node)
  {
    if (node) {
      clear(node->left);
      clear(node->right);
      delete node;
    }
  }

  template<class Functor> void iterate_do_recursive(Functor perform = do_nothing_true)
  {
    //
  }

public:
  KD_tree(vector<Point> t_ps)
  {
    vector<Range> rs(t_ps[0].size());
    for (int i = 0; i < t_ps[0].size(); i++) {
      Range r;
      for (auto p : t_ps) {
        r.min = min(r.min, p[i]);
        r.max = max(r.max, p[i]);
      }
      rs[i] = r;
    }

    root = build(all(t_ps), rs);
  }

  // void iterate_do()
  // {
  //   //
  // }
  
  template<class Functor> void iterate_do(Node *t_n = root, Functor perform = do_nothing_true)
  {
    perform(t_n);
    if (t_n->left) { iterate_do(t_n->left, perform); }
    if (t_n->right) { iterate_do(t_n->right, perform); }
  }

  ~KD_tree() { clear(root); }
};
