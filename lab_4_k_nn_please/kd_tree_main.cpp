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

#include "../utils/RNG_2.hpp"
// #include "kd_means.hpp"
#include "./kd_tree.hpp"
// #include "kd_tree.hpp"
#include <iostream>

using namespace std;

int main()
{
  using intType = int;
  const intType n_max = 50;
  utils::RNG<> rng(0, n_max);

  int n = 100;
  // vector<point> ps(n);
  // for (auto &p : ps) { p = point{ .x = rng(), .y = rng() }; }
  using Point = vector<double>;
  vector<Point> ps = { // Cluster 1 (top-left)
    { 1, 4 },
    { 2, 5 },
    { 3, 3 },
    { 1, 5 },
    { 2, 4 },
    // Cluster 2 (bottom-right)
    { 8, 1 },
    { 9, 2 },
    { 10, 1 },
    { 9, 0 },
    { 10, 2 },
    // Cluster 3 (top-right)
    { 7, 7 },
    { 8, 8 },
    { 9, 7 },
    { 8, 6 },
    { 9, 8 }
  };

  KD_tree<double, 2> kd_tree(ps);

  return 0;
}