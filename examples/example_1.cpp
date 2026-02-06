#include <iostream>
#include <string>
#include "kdtree/kdtree.hpp"

int main() {
    // KDTree in 2D:
    // - K = 2
    // - Scalar = double (coordinates)
    // - Data = string (letters indexing)
    kdtree::KDTree<2, double, std::string> tree;

    // Insert a set of 2D points
    tree.insert({0.0, 0.0}, "A");
    tree.insert({1.0, 1.0}, "B");
    tree.insert({2.0, 2.0}, "C");
    tree.insert({3.5, 1.0}, "D");
    tree.insert({4.0, 3.0}, "E");
    tree.insert({5.5, 4.0}, "F");
    tree.insert({6.0, 2.0}, "G");
    tree.insert({7.0, 5.0}, "H");
    tree.insert({8.0, 3.0}, "I");
    tree.insert({9.0, 6.0}, "J");

    // Nearest neighbor query
    std::array<double, 2> query{6.2, 3.1};

    if (auto p = tree.nearest(query)) {
        std::cout << "Query point : (" << query[0] << ", " << query[1] << ")\n";
        std::cout << "Nearest data : " << *p << std::endl;
    } else {
        std::cout << "Tree is empty.\n";
    }

    return 0;
}
