#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>

#include "kdtree/kdtree.hpp"

static void test_empty_tree() {
    kdtree::KDTree<2, double, std::string> tree;
    assert(tree.empty());
    assert(tree.size() == 0);

    auto p = tree.nearest({0.0, 0.0});
    assert(p == nullptr);

    auto near = tree.radiusSearch({0.0, 0.0}, 1.0);
    assert(near.empty());
}

static void test_single_insert_nearest() {
    kdtree::KDTree<2, double, std::string> tree;
    tree.insert({3.0, 4.0}, "hello");

    assert(!tree.empty());
    assert(tree.size() == 1);

    auto p = tree.nearest({3.1, 4.2});
    assert(p != nullptr);
    assert(*p == "hello");
}

static void test_nearest_basic() {
    kdtree::KDTree<2, double, std::string> tree;
    tree.insert({0.0, 0.0}, "A");
    tree.insert({1.0, 1.0}, "B");
    tree.insert({2.0, 2.0}, "C");

    // Proche de (1,1)
    auto p1 = tree.nearest({1.2, 0.9});
    assert(p1 && *p1 == "B");

    // Proche de (2,2)
    auto p2 = tree.nearest({1.9, 2.1});
    assert(p2 && *p2 == "C");

    // Proche de (0,0)
    auto p3 = tree.nearest({-0.2, 0.1});
    assert(p3 && *p3 == "A");
}

static bool containsStr(const std::vector<const std::string*>& v, const std::string& s) {
    return std::any_of(v.begin(), v.end(), [&](const std::string* p){ return p && *p == s; });
}

static void test_radius_search() {
    kdtree::KDTree<2, double, std::string> tree;
    tree.insert({0.0, 0.0}, "A");
    tree.insert({1.0, 1.0}, "B");
    tree.insert({2.0, 2.0}, "C");
    tree.insert({5.0, 5.0}, "D");

    // Rayon très petit autour de (1,1) : devrait contenir "B" seulement (selon <= / <)
    auto r1 = tree.radiusSearch({1.0, 1.0}, 0.0001);
    assert(containsStr(r1, "B"));
    assert(!containsStr(r1, "A"));
    assert(!containsStr(r1, "C"));
    assert(!containsStr(r1, "D"));

    // Rayon 1.5 autour de (1,1) : A (dist sqrt(2)), B, C (dist sqrt(2)) passent, pas D
    auto r2 = tree.radiusSearch({1.0, 1.0}, 1.5);
    assert(containsStr(r2, "A"));
    assert(containsStr(r2, "B"));
    assert(containsStr(r2, "C"));
    assert(!containsStr(r2, "D"));

    // Rayon énorme : tout
    auto r3 = tree.radiusSearch({1.0, 1.0}, 100.0);
    assert(containsStr(r3, "A"));
    assert(containsStr(r3, "B"));
    assert(containsStr(r3, "C"));
    assert(containsStr(r3, "D"));
}

static void test_duplicate_points() {
    kdtree::KDTree<2, double, std::string> tree;
    tree.insert({1.0, 1.0}, "B1");
    tree.insert({1.0, 1.0}, "B2");
    tree.insert({1.0, 1.0}, "B3");

    assert(tree.size() == 3);

    // Nearest doit te renvoyer un des 3 (n'importe lequel)
    auto p = tree.nearest({1.0, 1.0});
    assert(p != nullptr);
    assert(*p == "B1" || *p == "B2" || *p == "B3");

    // Radius très petit autour du point devrait contenir les 3
    auto r = tree.radiusSearch({1.0, 1.0}, 0.00001);
    // attention : si ta condition est < au lieu de <=, ça passera quand même car dist2==0 < r2
    assert(r.size() == 3);
}

struct Payload {
    int id;
    double cost;
    std::string label;
};

static void test_custom_payload() {
    kdtree::KDTree<2, double, Payload> tree;

    tree.insert({0.0, 0.0}, Payload{1, 10.0, "A"});
    tree.insert({2.0, 2.0}, Payload{2, 5.0, "B"});
    tree.insert({10.0, 10.0}, Payload{3, 1.0, "C"});

    const Payload* p = tree.nearest({2.1, 2.2});
    assert(p != nullptr);
    assert(p->id == 2);
    assert(p->label == "B");

    auto near = tree.radiusSearch({2.0, 2.0}, 0.5);
    assert(near.size() == 1);
    assert(near[0]->id == 2);
}

static void test_3d() {
    kdtree::KDTree<3, double, std::string> tree;
    tree.insert({0.0, 0.0, 0.0}, "O");
    tree.insert({1.0, 0.0, 0.0}, "X");
    tree.insert({0.0, 1.0, 0.0}, "Y");
    tree.insert({0.0, 0.0, 1.0}, "Z");

    auto p = tree.nearest({0.9, 0.1, 0.0});
    assert(p && *p == "X");

    auto r = tree.radiusSearch({0.0, 0.0, 0.0}, 0.2);
    assert(r.size() == 1);
    assert(*r[0] == "O");
}

int main() {
    test_empty_tree();
    test_single_insert_nearest();
    test_nearest_basic();
    test_radius_search();
    test_duplicate_points();
    test_custom_payload();
    test_3d();

    std::cout << "All KDTree tests passed ✅" << std::endl;
    return 0;
}
