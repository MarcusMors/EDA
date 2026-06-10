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
#include <iostream>
#include <vector>

struct P
{
  double x{};
  double y{};
};

double dist(P a, P b)
{
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  return dx * dx + dy * dy;
}
using namespace std;
using vi = vector<int>;
using vp = vector<P>;
vi dbscan(vp ps, double eps, int min_ps)
{
  int nps = ps.size();
  if (nps == 0) { return {}; }

  double eps2 = eps * eps;
  enum { UNVISITED = -2, NOISE = -1 };
  vi labels(nps, UNVISITED);
  RQ;

  int c_id = 0;
  for (int i = 0; i < nps; i++) {
    if (labels[i] != UNVISITED) { continue; }
    vi nbors = RQ(i);
    if (nbors.size() < min_ps) {
      labels[i] = NOISE;
      continue;
    }
    labels[i] = c_id;// add point i to clusters.
  }
}