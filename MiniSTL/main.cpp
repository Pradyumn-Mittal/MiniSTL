#include "includes/vector.hpp"
#include <iostream>
#include <ranges>
#include <string>
#include <cassert>
#include <stdexcept>

using namespace MiniSTL;

struct TestStruct {
    int x;
    std::string s;
    explicit TestStruct(int a = 0, std::string b = "") : x(a), s(std::move(b)) {}
};

int main() {
    std::cout << "===== Vector Tests =====\n";

    // Default constructor
    const vector<int> v1;
    assert(v1.empty());
    assert(v1.empty());
    assert(v1.capacity() == 0);

    // Fill constructor
    vector<int> v2(5, 42);
    assert(v2.size() == 5);
    assert(v2[0] == 42);
    assert(v2.back() == 42);

    // Initializer list
    vector<std::string> v3({"one", "two", "three"});
    assert(v3.size() == 3);
    assert(v3.front() == "one");
    assert(v3.back() == "three");

    // Copy constructor
    vector<std::string> v4(v3);
    assert(v4.size() == v3.size());
    v4[0] = "modified";
    assert(v3[0] == "one"); // Ensure deep copy

    // Copy assignment
    vector<std::string> v5 = v4;
    assert(v5[0] == "modified");

    // Move constructor
    vector<std::string> v6(std::move(v5));
    assert(v6[0] == "modified");
    assert(v5.empty());

    // Move assignment
    vector<std::string> v7 = std::move(v6);
    assert(v7[0] == "modified");
    assert(v6.empty());

    // pushBack and popBack
    vector<int> v8;
    for (int i = 0; i < 10; ++i) v8.pushBack(i);
    assert(v8.size() == 10);
    assert(v8.back() == 9);

    v8.popBack();
    assert(v8.size() == 9);
    assert(v8.back() == 8);

    // emplaceBack
    vector<TestStruct> v9;
    v9.emplaceBack(1, "hello");
    v9.emplaceBack(2, "world");
    assert(v9.size() == 2);
    assert(v9[0].x == 1 && v9[0].s == "hello");
    assert(v9[1].x == 2 && v9[1].s == "world");

    // clear
    v9.clear();
    assert(v9.empty());

    // reserve & resize
    vector<int> v10;
    v10.reserve(100);
    assert(v10.capacity() >= 100);

    v10.resize(50, 7);
    assert(v10.size() == 50);
    assert(v10.front() == 7 && v10.back() == 7);

    // shrinkToFit
    v10.shrinkToFit();
    assert(v10.capacity() == 50);

    // iterators
    int sum = 0;
    for (const auto & it : v8) sum += it;
    assert(sum == 0+1+2+3+4+5+6+7+8);

    sum = 0;
    for (const auto & rit : std::ranges::reverse_view(v8)) sum += rit;
    assert(sum == 0+1+2+3+4+5+6+7+8);

    // at() exception safety
    try {
        v8.at(100) = 5;
        assert(false); // Should not reach
    } catch (const std::out_of_range&) {
        std::cout << "Caught out_of_range exception as expected\n";
    }

    // front/back exception safety
    vector<int> empty_vec;
    try {
        empty_vec.front();
        assert(false);
    } catch (const std::out_of_range&) {}

    try {
        empty_vec.back();
        assert(false);
    } catch (const std::out_of_range&) {}

    // swap
    vector<int> a{1,2,3}, b{4,5};
    a.swap(b);
    assert(a.size() == 2 && a[0] == 4);
    assert(b.size() == 3 && b[0] == 1);

    std::cout << "All tests passed!\n";
    return 0;
}
