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
#include <stdlib.h>
#include <time.h>

#include <bits/stdc++.h>
#define fastio()                         \
  std::ios_base::sync_with_stdio(false); \
  std::cin.tie(NULL);                    \
  std::cout.tie(NULL)

#define debugging

#ifdef debugging
#define DEBUG(x) cout << (x) << std::flush
#define DEBUGLN(x) cout << (x) << endl
#else
#define DEBUG(x)
#define DEBUGLN(x)
#endif

// __gcd(value1, value2)
// append ll to get the long long version
// __builtin_ffs(x)// returns 1+ index of least significant bit else returns cero.
// __builtin_ffs(10) = 2 // because 10: "1010", 2 is 1 + the index of the least significant bit from right to left
// __builtin_clz(x) // returns number of leading 0-bits of x which starts from most significant bit position.
// __builtin_clz(16) = 27// int has 32 bits, because 16: "1 0000", has 5 bits, 32 - 5 = 27.
// __builtin_popcount(x) // returns number of 1-bits of x. x is unsigned int
// __builtin_popcount(14) = 3// because 14: "1110", has three 1-bits.

// #define int long long
#define rep(i, begin, end) \
  for (__typeof(end) i = (begin) - ((begin) > (end)); i != (end) - ((begin) > (end)); i += 1 - 2 * ((begin) > (end)))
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

vector<int> kmeans(vector<P> ps, int k, int max_its = 100)
{
  int nps = ps.size();
  vector<int> assignment(nps, -1);// what point to what cluster belongs.
  vector<P> centroids(k);

  vector<int> indices(nps);
  for (int i = 0; i < nps; i++) { indices[i] = i; }
  // std::iota(all(indices), 0);
  for (size_t i = 0; i < 100; i++) { swap(indices[i % nps], indices[rand() % nps]); }
  for (int c = 0; c < k; c++) {
    P p = ps[indices[c]];
    centroids[c] = p;
  }

  for (int it = 0; it < max_its; it++) {
    bool changed = false;
    // assign to closest centroid
    for (int i = 0; i < nps; i++) {
      double min_dist = 1000000;
      int best_k = -1;
      for (int c = 0; c < k; c++) {
        double d = dist(ps[i], centroids[c]);
        if (d < min_dist) {
          min_dist = d;
          best_k = c;
        }
      }
      if (assignment[i] != best_k) {
        assignment[i] = best_k;
        changed = true;
      }
    }

    if (not changed) { break; }
    // recompute centroids

    // get sumatory of each cluster
    vector<double> sum_x(k, 0);
    vector<double> sum_y(k, 0);
    vector<int> count(k, 0);
    for (int i = 0; i < nps; i++) {
      int c = assignment[i];
      sum_x[c] += ps[i].x;
      sum_y[c] += ps[i].y;
      count[c]++;
    }

    // update centroids
    for (int c = 0; c < k; c++) {
      if (count[c] == 0) { continue; }// rare empty cluster
      centroids[c] = { sum_x[c] / count[c], sum_y[c] / count[c] };
    }
  }

  return assignment;
}

signed main()
{
  // fastio();
  srand(time(NULL));// seed the RNG once at program start

  vector<P> pts = { { 1, 2 }, { 2, 1 }, { 3, 1 }, { 10, 12 }, { 11, 13 }, { 12, 11 } };

  int K = 3;
  vector<int> labels = kmeans(pts, K);

  for (int i = 0; i < pts.size(); i++) {
    cout << "(" << pts[i].x << "," << pts[i].y << ") -> cluster " << labels[i] << "\n";
  }
  return 0;
}
