#include <iostream>
#include <array>
#include <cstdlib>
#include <ctime>

#include "kdtree/kdtree.hpp"

int main() {
    // KDTree in 12D
    // - K = 12
    // - Scalar = double (coordinates)
    // - Data = int (index)
    kdtree::KDTree<12, double, int> tree;

    // Seed for rand()
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::vector<std::array<double, 12>> points;
    points.reserve(10000);

    // Insert 10000 random points
    for (int i = 0; i < 10000; ++i) {
        std::array<double, 12> pt;
        for (int d = 0; d < 12; ++d) {
            pt[d] = double(std::rand()) / RAND_MAX * 10.0;
        }
        points.push_back(pt);
        tree.insert(pt, i); // store index
    }
    // Random query point
    std::array<double, 12> query;
    for (int d = 0; d < 12; ++d) {
        query[d] = double(std::rand()) / RAND_MAX * 10.0;
    }

    // Print query point
    std::cout << "Query point:\n";
    for (int d = 0; d < 12; ++d) std::cout << query[d] << " ";
    std::cout << "\n";

    // Nearest neighbor
    if (auto p = tree.nearest(query)) {
        int idx = *p;

        std::cout << "\nNearest index: " << idx << "\n";
        std::cout << "Nearest point:\n";
        for (int d = 0; d < 12; ++d) std::cout << points[idx][d] << " ";
        std::cout << "\n";
    }

    // Radius search 
    double radius = 10;
    auto neighbors = tree.radiusSearch(query, radius);

    std::cout << "Radius search found " << neighbors.size() << " points" << std::endl;

    return 0;
}
