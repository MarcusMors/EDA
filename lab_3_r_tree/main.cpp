#include "RTree.hpp"
#include <iostream>
#include <string>
#include <vector>


using namespace std;


template<class T, class U> std::ostream &operator<<(ostream &os, pair<T, U> v)
{
  return os << "(" << v.first << "," << v.second << ")";
}
template<class T> std::ostream &operator<<(ostream &os, vector<T> v)
{
  for (auto &&e : v) { os << e << " "; }
  return os;
}


void print(const int &command, vector<vector<vector<ii>>> &objects_n, string &output)
{
  output.resize(0);
  output = command;

  switch (command) {
  case 0:// OBJECTS
    output += "|" + to_string(objects_n[0].size());
    for (auto &polygon : objects_n[0]) {
      output += "|" + to_string(polygon.size());

      for (auto &point : polygon) { output += "|" + to_string(point.first) + "|" + to_string(point.second); }
    }
    break;

  case 1:// MBRS:
    cout << " number of (objects) :" << to_string(objects_n.size()) << endl;
    output += "|" + to_string(objects_n.size());
    for (auto &objects : objects_n) {
      output += "|" + to_string(objects.size());
      cout << " number of polygons :" << to_string(objects.size()) << endl;
      for (auto &polygon : objects) {
        output += "|" + to_string(polygon.size());
        cout << " number of points :" << to_string(polygon.size()) << endl;
        for (auto &point : polygon) {
          output += "|" + to_string(point.first) + "|" + to_string(point.second);
          cout << "   point:" << to_string(point.first) << " | " << to_string(point.second) << endl;
        }
      }
      cout << endl << "--------------------" << endl;
    }
    break;
  default: output += "|0"; break;
  }

  output += "|END";
  // cout<<output;
}

void print_pair(vector<ii> output)
{
  for (auto &x : output) { cout << " ( " << x.first << " , " << x.second << " ) "; }
}

int main(int argc, char *argv[])
{
  using intType = int;
  const intType n_max = 50;
  utils::RNG<> rng_base(0, n_max);
  auto rng = [&]() { return rng_base(); };


  vector<Rect_bounds> r_bounds = {
    Rect_bounds{ .min{ 20, 59 }, .max{ 20, 43 } },
    Rect_bounds{ .min{ 50, 58 }, .max{ 48, 67 } },
    Rect_bounds{ .min{ 105, 68 }, .max{ 74, 64 } },
    Rect_bounds{ .min{ 83, 40 }, .max{ 104, 54 } },
    Rect_bounds{ .min{ 20, 59 }, .max{ 20, 43 } },
    Rect_bounds{ .min{ 48, 67 }, .max{ 105, 68 } },
  };

  vector<ii> points;
  for (auto &&r_bound : r_bounds) {
    points.push_back(r_bound.max);
    points.push_back(r_bound.min);
  }
  RTree rtree;

  string output;
  vector<vector<ii>> objects;

  vector<vector<vector<ii>>> objects_n;

  cout << ">>>>>>>Inserting points" << endl;
  for (auto &mbr : r_bounds) {

    cout << "inserting " << 2 << ": ";
    cout << mbr.min << " " << mbr.max << endl;
    Rect rect = rtree.MBR_better(mbr);
    vector<ii> data = mbr.to_data();
    rtree.Insert(rect.m_min, rect.m_max, data);
    cout << endl;
  }
  cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>" << endl;

  rtree.getMBRs(objects_n);
  print(1, objects_n, output);


  cout << ">>>> Searching (0,0) y (25,25)" << endl;
  vector<vii> results{};

  int a_min[2] = { 0, 0 };
  int a_max[2] = { 25, 25 };
  rtree.Search(a_min, a_max, results);

  cout << "results.size(): " << results.size() << endl;
  for (vii result : results) { cout << result << endl; }

  cout << ">>> end" << endl;
  // //   Second Test
  // // Adding one more region to get a bigger tree
  // cout << " INSERTING ONE MORE " << endl;
  // vector<ii> ad;
  // ii ad1;
  // ad1.first = 54;
  // ad1.second = 12;
  // ii ad2;
  // ad2.first = 53;
  // ad2.second = 4;
  // ad.push_back(ad2);
  // ad.push_back(ad1);

  // cout << "inserting " << ad.size() << ": ";
  // print_pair(ad);
  // Rect rect = rtree.MBR(ad);
  // rtree.Insert(rect.m_min, rect.m_max, ad);
  // cout << endl;

  // // Rect rect = rtree.MBR(vpoints[0]);
  // // rtree.Insert(rect.m_min, rect.m_max, vpoints[0]);
  // rtree.getMBRs(objects_n);
  // print(1, objects_n, output);


  // cout << " REMOVING LAST INSERTED " << endl;
  // print_pair(ad);
  // rtree.Remove(rect.m_min, rect.m_max, ad);
  // cout << endl;

  // // Rect rect = rtree.MBR(vpoints[0]);
  // // rtree.Insert(rect.m_min, rect.m_max, vpoints[0]);
  // rtree.getMBRs(objects_n);
  // print(1, objects_n, output);
  return 0;
}
