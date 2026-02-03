#include <iostream>
#include "kdtree/kdtree.hpp"

int main() {
    kdtree::KDTree<2, double, std::string> tree;

    tree.insert({0.0, 0.0}, "caca");
    tree.insert({1.0, 1.0}, "pipi");
    tree.insert({2.0, 2.0}, "PROUTT");

    if (auto p = tree.nearest({6, 6})) {
        std::cout << "Nearest idx = " << *p << std::endl;
    }
}
