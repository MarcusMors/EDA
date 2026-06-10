#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cmath>
#include <limits>
#include <string>
#include <map>
#include <set>
#include <random>
#include <chrono>
#include <algorithm>

using namespace std;

class KDNode {
public:
    vector<double> point;
    KDNode* left;
    KDNode* right;

    KDNode(const vector<double>& p) : point(p), left(nullptr), right(nullptr) {}
};

class KDTree {
private:
    KDNode* root;
    int k;

    KDNode* insertRec(KDNode* node, const vector<double>& point, int depth) {
        if (node == nullptr) {
            return new KDNode(point);
        }

        int cd = depth % k;

        if (point[cd] < node->point[cd]) {
            node->left = insertRec(node->left, point, depth + 1);
        } else {
            node->right = insertRec(node->right, point, depth + 1);
        }

        return node;
    }

    void nearestRec(KDNode* node, const vector<double>& target,
                    int depth, KDNode*& best, double& bestDist) {
        if (node == nullptr) return;

        double d = distance(node->point, target);
        if (d < bestDist) {
            bestDist = d;
            best = node;
        }

        int cd = depth % k;
        double planeDist = target[cd] - node->point[cd];

        KDNode* first = planeDist < 0 ? node->left : node->right;
        KDNode* second = planeDist < 0 ? node->right : node->left;

        nearestRec(first, target, depth + 1, best, bestDist);

        if (planeDist * planeDist < bestDist) {
            nearestRec(second, target, depth + 1, best, bestDist);
        }
    }

    double distance(const vector<double>& a, const vector<double>& b) {
        double dist = 0;
        for (int i = 0; i < k; i++) {
            double diff = a[i] - b[i];
            dist += diff * diff;
        }
        return sqrt(dist);
    }

    void rangeSearchRec(KDNode* node, const vector<double>& target, double eps, int depth, vector<vector<double>>& result) {
        if (node == nullptr) return;

        double d = distance(node->point, target);
        if (d <= eps) {
            result.push_back(node->point);
        }

        int cd = depth % k;
        double diff = target[cd] - node->point[cd];

        if (diff <= eps) {
            rangeSearchRec(node->left, target, eps, depth + 1, result);
        }
        if (diff >= -eps) {
            rangeSearchRec(node->right, target, eps, depth + 1, result);
        }
    }

public:
    KDTree(int dimensions) : root(nullptr), k(dimensions) {}

    void insert(const vector<double>& point) {
        root = insertRec(root, point, 0);
    }

    void rangeSearch(const vector<double>& target, double eps, vector<vector<double>>& result) {
        rangeSearchRec(root, target, eps, 0, result);
    }
};

// Etiquetas de puntos para DBSCAN
enum PointLabel { UNVISITED, NOISE, CLUSTERED };

// DBSCAN con KDTree
vector<int> DBSCAN_KDTree(KDTree& tree, const vector<vector<double>>& data, double eps, int minPts) {
    int n = data.size();
    vector<PointLabel> labels(n, UNVISITED);
    vector<int> clusterIds(n, -1);
    int clusterId = 0;

    auto findNeighbors = [&](const vector<double>& point) {
        vector<vector<double>> neighbors;
        tree.rangeSearch(point, eps, neighbors);
        return neighbors;
    };

    for (int i = 0; i < n; ++i) {
        if (labels[i] != UNVISITED) continue;

        vector<vector<double>> neighbors = findNeighbors(data[i]);
        if (neighbors.size() < minPts) {
            labels[i] = NOISE;
            continue;
        }

        clusterId++;
        labels[i] = CLUSTERED;
        clusterIds[i] = clusterId;

        vector<vector<double>> seedSet = neighbors;
        for (size_t j = 0; j < seedSet.size(); ++j) {
            int index = -1;
            for (int m = 0; m < n; ++m) {
                if (data[m] == seedSet[j]) {
                    index = m;
                    break;
                }
            }
            if (index == -1) continue;

            if (labels[index] == NOISE) {
                labels[index] = CLUSTERED;
                clusterIds[index] = clusterId;
            }

            if (labels[index] != UNVISITED) continue;

            labels[index] = CLUSTERED;
            clusterIds[index] = clusterId;

            vector<vector<double>> neighbors2 = findNeighbors(data[index]);
            if (neighbors2.size() >= minPts) {
                seedSet.insert(seedSet.end(), neighbors2.begin(), neighbors2.end());
            }
        }
    }

    return clusterIds;
}

// DBSCAN con fuerza bruta
vector<int> DBSCAN_Brute(const vector<vector<double>>& data, double eps, int minPts) {
    int n = data.size();
    vector<PointLabel> labels(n, UNVISITED);
    vector<int> clusterIds(n, -1);
    int clusterId = 0;

    auto distance = [](const vector<double>& a, const vector<double>& b) {
        double dist = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            double diff = a[i] - b[i];
            dist += diff * diff;
        }
        return sqrt(dist);
    };

    auto findNeighbors = [&](const vector<double>& point) {
        vector<vector<double>> neighbors;
        for (const auto& other : data) {
            if (distance(point, other) <= eps) {
                neighbors.push_back(other);
            }
        }
        return neighbors;
    };

    for (int i = 0; i < n; ++i) {
        if (labels[i] != UNVISITED) continue;

        vector<vector<double>> neighbors = findNeighbors(data[i]);
        if (neighbors.size() < minPts) {
            labels[i] = NOISE;
            continue;
        }

        clusterId++;
        labels[i] = CLUSTERED;
        clusterIds[i] = clusterId;

        vector<vector<double>> seedSet = neighbors;
        for (size_t j = 0; j < seedSet.size(); ++j) {
            int index = -1;
            for (int m = 0; m < n; ++m) {
                if (data[m] == seedSet[j]) {
                    index = m;
                    break;
                }
            }
            if (index == -1) continue;

            if (labels[index] == NOISE) {
                labels[index] = CLUSTERED;
                clusterIds[index] = clusterId;
            }

            if (labels[index] != UNVISITED) continue;

            labels[index] = CLUSTERED;
            clusterIds[index] = clusterId;

            vector<vector<double>> neighbors2 = findNeighbors(data[index]);
            if (neighbors2.size() >= minPts) {
                seedSet.insert(seedSet.end(), neighbors2.begin(), neighbors2.end());
            }
        }
    }

    return clusterIds;
}

vector<vector<double>> generateSyntheticData(int n_samples) {
    vector<vector<double>> data;
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(0.0, 2 * M_PI);
    normal_distribution<> noise(0.0, 0.05);

    for (int i = 0; i < n_samples / 3; ++i) {
        double angle = dist(gen);
        double r = 1.0 + noise(gen);
        data.push_back({r * cos(angle), r * sin(angle)});

        angle = dist(gen);
        r = 0.5 + noise(gen);
        data.push_back({r * cos(angle), r * sin(angle)});
    }

    for (int i = 0; i < n_samples / 3; ++i) {
        double x = cos(M_PI * i / (n_samples / 3));
        double y = sin(M_PI * i / (n_samples / 3));
        data.push_back({x + noise(gen), y + noise(gen)});
        data.push_back({x + 1.0 + noise(gen), -y + 0.5 + noise(gen)});
    }

    normal_distribution<> blob1(0.0, 0.3);
    normal_distribution<> blob2(2.5, 0.5);
    for (int i = 0; i < n_samples / 3; ++i) {
        data.push_back({blob1(gen), blob1(gen)});
        data.push_back({blob2(gen), blob2(gen)});
    }

    return data;
}

void saveClustersToFile(const vector<int>& clusters, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "No se pudo abrir el archivo " << filename << " para guardar clusters.\n";
        return;
    }
    for (int cluster : clusters) {
        file << cluster << '\n';
    }
    file.close();
    cout << "Clusters guardados en " << filename << endl;
}

void savePointsWithClusters(const vector<vector<double>>& points, const vector<int>& clusters, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "No se pudo abrir el archivo " << filename << " para guardar puntos y clusters.\n";
        return;
    }
    file << "x,y,cluster\n";
    for (size_t i = 0; i < points.size(); ++i) {
        file << points[i][0] << "," << points[i][1] << "," << clusters[i] << '\n';
    }
    file.close();
    cout << "Puntos con clusters guardados en " << filename << endl;
}

int countOutliers(const std::vector<int>& clusters) {
    return std::count(clusters.begin(), clusters.end(), -1);
}

int main() {
    std::vector<std::vector<double>> puntos = generateSyntheticData(1500);
    KDTree tree(2);
    for (const auto& p : puntos) tree.insert(p);

    for (const auto& p : puntos) {
        // 
        tree.rangeSearch(p, 0.2, puntos);
    }

    double eps = 0.2;
    int minPts = 5;

    std::cout << std::fixed;

    std::cout << "Ejecutando DBSCAN (Fuerza Bruta)...\n";
    auto startBF = std::chrono::high_resolution_clock::now();
    std::vector<int> clustersBF = DBSCAN_Brute(puntos, eps, minPts);
    auto endBF = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> durBF = endBF - startBF;
    saveClustersToFile(clustersBF, "clustBF.txt");
    savePointsWithClusters(puntos, clustersBF, "points_with_clusters_BF.csv");
    std::cout << "Outliers (Fuerza Bruta): " << countOutliers(clustersBF) << " puntos\n";

    std::cout << "Ejecutando DBSCAN (KD-Tree)...\n";
    auto startKD = std::chrono::high_resolution_clock::now();
    std::vector<int> clustersKD = DBSCAN_KDTree(tree, puntos, eps, minPts);
    auto endKD = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> durKD = endKD - startKD;
    saveClustersToFile(clustersKD, "clustKD.txt");
    savePointsWithClusters(puntos, clustersKD, "points_with_clusters_KD.csv");
    std::cout << "Outliers (KD-Tree): " << countOutliers(clustersKD) << " puntos\n";

    std::cout << "\nTiempos:\n";
    std::cout << "Fuerza Bruta: " << durBF.count() << " segundos\n";
    std::cout << "KD-Tree: " << durKD.count() << " segundos\n";

    std::cout << "\nComparacion de clusters para primeros 5 puntos:\n";
    for (int i = 0; i < 5 && i < (int)puntos.size(); ++i) {
        std::cout << "Punto " << i << " -> Brute: " << clustersBF[i]
                  << ", KD-Tree: " << clustersKD[i] << "\n";
    }

    return 0;
}
