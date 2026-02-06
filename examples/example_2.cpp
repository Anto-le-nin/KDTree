#include <array>
#include <iostream>
#include <string>
#include <vector>

#include "kdtree/kdtree.hpp"

// Exemple of data that can be contained by a point
struct PointData {
    std::array<float, 3> color;   // RGB in [0,1]
    std::string date;             // capture date
    float intensity;              // lidar intensity
    float probability;            // classification confidence
};

// Fonction to print data of point
static void printData(const PointData& d) {
    std::cout << "  color=(" << d.color[0] << "," << d.color[1] << "," << d.color[2] << ")\n"
              << "  date=" << d.date << "\n"
              << "  intensity=" << d.intensity << "\n"
              << "  probability=" << d.probability << "\n";
}

int main() {
    // KDTree in 3D:
    // - K = 3
    // - Scalar = double (coordinates)
    // - Data = PointData
    kdtree::KDTree<3, double, PointData> tree;

    // Creating 6 random points
    tree.insert({0.0, 0.0, 0.0}, PointData{{0.90f, 0.10f, 0.10f}, "2026-02-06T10:00:00Z", 120.0f, 0.92f}); // red-ish
    tree.insert({1.0, 0.2, 0.1}, PointData{{0.10f, 0.90f, 0.10f}, "2026-02-06T10:00:01Z",  80.0f, 0.70f}); // green-ish
    tree.insert({2.0, 1.0, 0.0}, PointData{{0.10f, 0.20f, 0.95f}, "2026-02-06T10:00:02Z", 200.0f, 0.98f}); // blue-ish
    tree.insert({3.0, 3.0, 0.2}, PointData{{0.90f, 0.90f, 0.20f}, "2026-02-06T10:00:03Z",  60.0f, 0.55f}); // yellow-ish
    tree.insert({4.0, 3.5, 0.4}, PointData{{0.60f, 0.20f, 0.90f}, "2026-02-06T10:00:04Z", 150.0f, 0.85f}); // purple-ish
    tree.insert({5.0, 4.0, 1.0}, PointData{{0.20f, 0.80f, 0.80f}, "2026-02-06T10:00:05Z",  95.0f, 0.65f}); // cyan-ish

    // Nearest neighbor query
    std::array<double, 3> query = {2.2, 1.1, 0.1};
    std::cout << "Query: (" << query[0] << "," << query[1] << "," << query[2] << ")\n";

    const PointData* nn = tree.nearest(query);
    if (!nn) {
        std::cout << "Tree is empty.\n";
        return 0;
    }

    std::cout << "\nNearest data:\n";
    printData(*nn);

    // Radius search query
    double radius = 1.3;

    auto in_radius = tree.radiusSearch(query, radius);

    std::cout << "\nRadius search: r=" << radius
              << " -> found " << in_radius.size() << " point(s)\n";

    for (std::size_t i = 0; i < in_radius.size(); ++i) {
        std::cout << "\nPoint #" << i << " data:\n";
        printData(*in_radius[i]);
    }

    return 0;
}

