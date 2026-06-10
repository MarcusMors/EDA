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
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <vector>

using namespace std;

struct point
{
  double x, y;
};
using vp = vector<point>;

struct IndexedPoint
{
  point p;
  int idx;
};

class CentroidKDTree
{
private:
  struct Node
  {
    point p;
    int idx;
    Node *left;
    Node *right;
    Node(point m_p, int m_idx) : p(m_p), idx(m_idx), left(nullptr), right(nullptr) {}
  };

  Node *root;

  double dist(const point &a, const point &b)
  {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return dx * dx + dy * dy;
  }

  Node *build(vector<IndexedPoint> &points, int depth, int start, int end)
  {
    if (start >= end) { return nullptr; }

    int axis = depth % 2;
    int mid = start + (end - start) / 2;

    auto cmp = [axis](const IndexedPoint &a, const IndexedPoint &b) {
      if (axis == 0) {
        return a.p.x < b.p.x;
      } else {
        return a.p.y < b.p.y;
      }
    };

    nth_element(points.begin() + start, points.begin() + mid, points.begin() + end, cmp);

    Node *node = new Node(points[mid].p, points[mid].idx);
    node->left = build(points, depth + 1, start, mid);
    node->right = build(points, depth + 1, mid + 1, end);
    return node;
  }

  void clear(Node *node)
  {
    if (node) {
      clear(node->left);
      clear(node->right);
      delete node;
    }
  }

  void nearestSearch(Node *node, const point &target, int depth, double &bestDist, int &bestIdx)
  {
    if (node == nullptr) return;

    double d = dist(target, node->p);
    if (d < bestDist) {
      bestDist = d;
      bestIdx = node->idx;
    }

    int axis = depth % 2;
    Node *first = nullptr;
    Node *second = nullptr;

    if (axis == 0) {
      if (target.x < node->p.x) {
        first = node->left;
        second = node->right;
      } else {
        first = node->right;
        second = node->left;
      }
    } else {
      if (target.y < node->p.y) {
        first = node->left;
        second = node->right;
      } else {
        first = node->right;
        second = node->left;
      }
    }

    if (first) { nearestSearch(first, target, depth + 1, bestDist, bestIdx); }

    double planeDist;
    if (axis == 0) {
      planeDist = (target.x - node->p.x) * (target.x - node->p.x);
    } else {
      planeDist = (target.y - node->p.y) * (target.y - node->p.y);
    }

    if (planeDist < bestDist) {
      if (second) { nearestSearch(second, target, depth + 1, bestDist, bestIdx); }
    }
  }

public:
  CentroidKDTree(vector<IndexedPoint> &points) { root = build(points, 0, 0, points.size()); }

  ~CentroidKDTree() { clear(root); }

  int nearest(const point &target)
  {
    if (root == nullptr) { return -1; }
    double bestDist = numeric_limits<double>::max();
    int bestIdx = -1;
    nearestSearch(root, target, 0, bestDist, bestIdx);
    return bestIdx;
  }
};

vector<point> kmeans(vector<point> &data, int k, int max_iter = 100, double epsilon = 0.001)
{
  srand(time(0));
  int n = data.size();
  if (n == 0) { return {}; };
  if (k > n) { k = n; };

  vector<point> centroids;
  vector<int> indices;
  for (int i = 0; i < n; i++) indices.push_back(i);
  random_shuffle(indices.begin(), indices.end());
  for (int i = 0; i < k; i++) {
    point p = data[indices[i]];
    centroids.push_back({ (double)p.x, (double)p.y });
  }

  double epsilon_sq = epsilon * epsilon;
  vector<point> old_centroids;

  for (int iter = 0; iter < max_iter; iter++) {
    vector<IndexedPoint> indexedCentroids;
    for (int i = 0; i < k; i++) indexedCentroids.push_back({ centroids[i], i });

    CentroidKDTree tree(indexedCentroids);
    vector<vector<point>> clusters(k);
    for (int i = 0; i < n; i++) {
      point q = { (double)data[i].x, (double)data[i].y };
      int idx = tree.nearest(q);
      if (idx >= 0 && idx < k) clusters[idx].push_back(q);
    }

    old_centroids = centroids;
    vector<point> new_centroids(k);
    for (int i = 0; i < k; i++) {
      if (clusters[i].empty()) {
        new_centroids[i] = centroids[i];
        continue;
      }
      double sum_x = 0, sum_y = 0;
      for (auto &pt : clusters[i]) {
        sum_x += pt.x;
        sum_y += pt.y;
      }
      new_centroids[i] = { sum_x / clusters[i].size(), sum_y / clusters[i].size() };
    }

    double max_sq_movement = 0.0;
    for (int i = 0; i < k; i++) {
      double dx = new_centroids[i].x - centroids[i].x;
      double dy = new_centroids[i].y - centroids[i].y;
      double sq_movement = dx * dx + dy * dy;
      if (sq_movement > max_sq_movement) max_sq_movement = sq_movement;
    }

    centroids = new_centroids;
    if (max_sq_movement < epsilon_sq) break;
  }

  return centroids;
}