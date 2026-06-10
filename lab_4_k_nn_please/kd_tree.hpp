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
#include <cassert>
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


namespace stdv = std::views;
namespace views = std::views;
namespace stdr = std::ranges;
namespace ranges = std::ranges;
namespace stdrv {
using namespace std;
using namespace std::ranges;
using namespace std::views;
}// namespace stdrv

using namespace std;

template<typename T, typename U> inline T as(U &&u) { return static_cast<T>(std::forward<U>(u)); }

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
  shortest_range,
  longest_range,
  longest_data_range,
  shortest_data_range,
  max_normalization,// max_coverage,
  min_normalization,// min_coverage,
  normalized,// median????
  surface_area_heuristic,
  imaginary,// a matrix of distances is necessary for this one.
  size = 5,
};

constexpr size_t to_size_t(split_pick_point v) noexcept { return static_cast<size_t>(v); }
constexpr size_t to_size_t(split_pick_dimension v) noexcept { return static_cast<size_t>(v); }

enum struct kd_tree_node {
  points_in_nodes,
  create_new_nodes,
  points_in_leaves,
};


template<class T, size_t page_size> struct KD_tree_Node
{
  using Point = vector<T>;
  Point point{};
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

template<class T> Range<T> minmax_in_a_dimension(span<vector<T>> t_ps, size_t t_dimension)
{
  Range<T> r{};
  for (auto p : t_ps) { r = Range{ .min = min(r.min, p[t_dimension]), .max = max(r.max, p[t_dimension]) }; }
  return r;
}

const auto do_nothing_true = []([[maybe_unused]] auto lhs, [[maybe_unused]] auto rhs) { return true; };
const auto do_nothing_false = []([[maybe_unused]] auto lhs, [[maybe_unused]] auto rhs) { return false; };

const auto lhs_lt_rhs = [](auto lhs, auto rhs) { return lhs < rhs; };
const auto lhs_le_rhs = [](auto lhs, auto rhs) { return lhs <= rhs; };
const auto lhs_gt_rhs = [](auto lhs, auto rhs) { return lhs > rhs; };
const auto lhs_ge_rhs = [](auto lhs, auto rhs) { return lhs >= rhs; };

template<class T, int page_size = 4096> class KD_tree
{
private:
  using Node = KD_tree_Node<T, 1>;
  using Point = vector<T>;
  using Range = Range<T>;

  const size_t m_dims;
  Node *root{};

  KD_tree_config config{
    .pick_point_method = split_pick_point::average,
    .pick_dimension_method = split_pick_dimension::intercalate,
  };

  Point split_average(span<Point> t_ps, size_t t_d)
  {
    Point avg_p{};
    avg_p[t_d] = accumulate(all(t_ps), 0, [&t_d](int acc, Point t_p) { return acc + t_p[t_d]; }) / t_ps.size();

    return avg_p;
  }

  Point split_median(span<Point> t_ps, size_t t_d)
  {
    size_t sz = t_ps.size();
    assert(t_ps.size() > 0);

    Point mid_p{};

    size_t low_mid = (sz - 1) / 2;
    size_t high_mid = sz / 2;
    mid_p[t_d] = (t_ps[low_mid][t_d] + t_ps[high_mid][t_d]) / 2;// if low=high -> pick mid: average

    return mid_p;
  }

  // Point split_dimension_mid(span<Point> t_ps, size_t t_d, vector<Range> t_rs)
  // {
  //   Point p{};
  //   p[t_d] = t_ps[t_ps.size() / 2][t_d];
  //   return p;
  // }

  Point split_sliding_mid(span<Point> t_ps, size_t t_dim_to_split, vector<Range> t_rs)
  {
    /*
    Start with the midpoint, if all points lie on one side: "slide" the split plane to the nearest point.
    Prevents empty subtrees and handles clustered data better than pure midpoint.*/

    size_t sz = t_ps.size();
    assert(sz > 0);
    Point p{};
    auto mid = t_rs[t_dim_to_split].diff() / 2;

    if (bool all_in_left = t_ps[sz - 1][t_dim_to_split] >= mid; all_in_left) {
      assert(sz >= 2);
      p[t_dim_to_split] = (t_ps[0][t_dim_to_split] + t_ps[1][t_dim_to_split]) / 2;
    } else if (bool all_in_right = mid <= t_ps[0][t_dim_to_split]; all_in_right) {
      assert(sz >= 2);
      p[t_dim_to_split] = (t_ps[sz - 1][t_dim_to_split] + t_ps[sz - 2][t_dim_to_split]) / 2;
    } else {
      p[t_dim_to_split] = mid;
    }

    return p;
  }

  Point split_surface_area_heuristic(span<Point> t_ps, size_t t_d)
  {
    /* Optimize for query performance (e.g., ray tracing) by evaluating cost estimates at candidate split planes.
Chooses
   splits minimizing expected traversal costs. Computationally intensive but query-optimal. */

    ;
    Point p{};
    return p;
  }
  Point split_equal_points(span<Point> t_ps, size_t t_d)
  {
    /* Modify median split to handle duplicate values by splitting between groups of identical coordinates. Ensures
         balanced trees even with duplicates. */
    ;
    Point p{};
    return p;
  }

  int split_geometric_mean(span<Point> t_ps, size_t t_d)
  {
    // used for skewed datasets.
    Point p{};
    return p;
  }
  Point split_imaginary(span<Point> t_ps, size_t t_d)
  {
    // TODO: wtf should i do?
    // binary search, i think.
    Point p{};
    return p;
  }


  // split(Point *begin, Point *end, size_t curr_dim, vector<Range> t_rs)
  tuple<Point, size_t, vector<Range>, vector<Range>> split(span<Point> ps, size_t curr_dim, vector<Range> t_rs)

  {
    // using namespace stdrv;

    // assert(begin <= end);
    assert(ps.size() > 0);
    assert(t_rs.size() > 1);

    assert(m_dims == t_rs.size());

    auto [point_picking_method, dim_picking_method] = config;
    size_t dim_to_split{};

    // vector<Range> l_rs(dims);
    vector<Range> t_data_rs(m_dims);
    vector<Range> l_data_rs(m_dims);

    // span<Point> ps{ begin, end };
    for (auto d : stdv::iota(as<size_t>(0), m_dims)) {
      t_data_rs[d] = minmax_in_a_dimension( ps , as<size_t>(d));
    }

    auto [min, max] = Range{};
    const T min_ratio = 1 + 1;
    const T max_ratio = 0 - 1;

    auto calculate_next_dim = [&](auto operation, auto t_compare, T sentinel) {
      for (auto d : stdv::iota(0U, m_dims)) {
        T diff = operation(d);
        if (t_compare(diff, sentinel)) {
          sentinel = diff;
          dim_to_split = d;
        }
      }
    };

    auto get_dim_diff = [&](size_t d) { return t_rs[d].diff(); };
    auto get_data_dim_diff = [&](size_t d) { return t_data_rs[d].diff(); };
    auto get_dim_ratio = [&](size_t d) { return t_data_rs[d].diff() / t_rs[d].diff(); };

    switch (dim_picking_method) {
    case split_pick_dimension::intercalate: dim_to_split = curr_dim + 1 % m_dims; break;
    case split_pick_dimension::shortest_range: calculate_next_dim(get_dim_diff, lhs_lt_rhs, min); break;
    case split_pick_dimension::longest_range: calculate_next_dim(get_dim_diff, lhs_gt_rhs, max); break;
    // pick median dimension between the sorted dimension ranges????
    case split_pick_dimension::shortest_data_range: calculate_next_dim(get_data_dim_diff, lhs_lt_rhs, min); break;
    case split_pick_dimension::longest_data_range: calculate_next_dim(get_data_dim_diff, lhs_gt_rhs, max); break;
    // pick median dimension between the sorted dimension data ranges????
    case split_pick_dimension::min_normalization: calculate_next_dim(get_dim_ratio, lhs_lt_rhs, min_ratio); break;
    case split_pick_dimension::max_normalization: calculate_next_dim(get_dim_ratio, lhs_gt_rhs, max_ratio); break;
    // pick median dimension between the normalized ones????
    case split_pick_dimension::surface_area_heuristic: break;
    // good luck
    case split_pick_dimension::imaginary:
      break;
      // amen

    default: break;
    }

    // sort(begin, end, [&dim_to_split](auto lhs, auto rhs) { return lhs[dim_to_split] < rhs[dim_to_split]; });
    sort(all(ps), [&dim_to_split](auto lhs, auto rhs) { return lhs[dim_to_split] < rhs[dim_to_split]; });

    // if(points_in_nodes){}
    // if(points_in_leaves){}

    // points are in leaves for now, this is the default for simplicity now.
    Point p{};
    auto sz = ps.size();
    switch (point_picking_method) {
    case split_pick_point::average: p = split_average(ps, dim_to_split); break;
    case split_pick_point::median: p = split_median(ps, dim_to_split); break;
    case split_pick_point::dimension_mid: p[dim_to_split] = t_rs[dim_to_split].diff() / 2; break;
    case split_pick_point::sliding_mid: p = split_sliding_mid(ps, dim_to_split, t_rs); break;
    }

    // case split_pick_point::surface_area_heuristic:
    //   p = split_surface_area_heuristic(begin, end, dim_to_split);
    //   break;
    // case split_pick_point::equal_points: p = split_equal_points(begin, end, dim_to_split); break;
    // case split_pick_point::geometric_mean: p = split_geometric_mean(begin, end, dim_to_split); break;
    // case split_pick_point::imaginary: p = split_imaginary(begin, end, dim_to_split); break;
    // return [ point, next_dim ];

    vector<Range> left_rs{ t_rs };
    vector<Range> right_rs{ t_rs };
    left_rs[dim_to_split].max = p[dim_to_split];
    right_rs[dim_to_split].min = p[dim_to_split];

    return tuple{ p, dim_to_split, left_rs, right_rs };
  }


  // Node *build(Point *begin, Point *end, vector<Range> t_rs, size_t t_d = 0)
  Node *build(vector<Point>::iterator begin, vector<Point>::iterator end, vector<Range> t_rs, size_t t_d = 0)
  {
    auto sz = end - begin;
    assert(begin != end);
    assert(begin < end);
    assert(not t_rs.empty());

    // auto sz = t_ps.size();
    // auto begin = &(*(t_ps.begin()));
    // auto end = &(*(t_ps.rbegin()));
    // assert(sz > page_size);

    size_t dims = begin->size();

    assert(dims == t_rs.size());
    assert(dims >= t_d);

    if (end - begin <= page_size) {
      // auto *leaf_ptr = new Point{ .leaf = vector<Point>(begin, end), .size = end - begin };
      auto *leaf_ptr = new Node{ .leaf = vector<Point>(begin, end), .size = as<size_t>(end - begin) };
      return leaf_ptr;
    }

    // if (begin >= end) { return nullptr; }
    auto mid = begin + ((end - begin) / 2);

    // auto [split_node, dim_splat, left_rs, right_rs] = split(begin, end, t_d, t_rs);
    auto [split_node, dim_splat, left_rs, right_rs] = split(span{ begin, end }, t_d, t_rs);

    Node *node_ptr = new Node{ .point = split_node,
      .dim = dim_splat,
      .left = build(begin, mid, left_rs, dim_splat),
      .right = build(mid + 1, end, right_rs, dim_splat),
      .size = node_ptr->left->size + node_ptr->right->size };
    // node_ptr->size = node_ptr->left->size + node_ptr->right->size;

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

  // template<class Functor> void iterate_do_recursive(Functor perform = do_nothing_true)
  // {
  //   //
  // }

public:
  KD_tree(vector<Point> t_ps) : m_dims{ t_ps[0].size() }
  {
    vector<Range> rs(m_dims);
    for (auto d : stdv::iota(0U, m_dims)) { rs[d] = minmax_in_a_dimension(span{t_ps}, d); }

    // le paso el rango de todas las dimensiones y los puntos
    // root = build(all(t_ps), rs);
    root = build(t_ps.begin(), t_ps.end(), rs);
  }

  // void iterate_do()
  // {
  //   //
  // }

  // template<class Functor> void iterate_do(Node *t_n = root, Functor perform = do_nothing_true)
  // {
  //   perform(t_n);
  //   if (t_n->left) { iterate_do(t_n->left, perform); }
  //   if (t_n->right) { iterate_do(t_n->right, perform); }
  // }

  ~KD_tree() { clear(root); }
};
