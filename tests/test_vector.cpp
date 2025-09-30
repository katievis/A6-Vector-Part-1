#include "catch.hpp"  
#include "vector.hpp"
#include <string>

using dsa::Vector;

TEST_CASE("fresh vector basics", "[ctor][size][empty]") {
    Vector<int> v;
    REQUIRE(v.size() == 0);
    REQUIRE(v.capacity() == 0);
    REQUIRE(v.empty());
    REQUIRE_THROWS_AS(v.at(0), std::out_of_range);
}

TEST_CASE("push_back and unchecked access", "[push_back][operator[]]") {
    Vector<int> v;
    for (int i = 0; i < 6; ++i) v.push_back(i * 2); // 0,2,4,6,8,10
    REQUIRE(v.size() == 6);
    REQUIRE(v[0] == 0);
    REQUIRE(v[5] == 10);

    v[3] = 99;
    REQUIRE(v[3] == 99);

    REQUIRE(v.at(2) == 4);
}

TEST_CASE("front/back on non-empty vector", "[front][back]") {
    Vector<std::string> v;
    v.push_back("alpha");
    REQUIRE(v.front() == "alpha");
    REQUIRE(v.back()  == "alpha");

    v.push_back("beta");
    v.push_back("gamma");
    REQUIRE(v.front() == "alpha");
    REQUIRE(v.back()  == "gamma");

    v.front() = "ALPHA";
    v.back()  = "GAMMA";
    REQUIRE(v[0] == "ALPHA");
    REQUIRE(v[2] == "GAMMA");
}

TEST_CASE("at() throws on bad indices", "[at][errors]") {
    Vector<int> v;
    v.push_back(42);
    REQUIRE_THROWS_AS(v.at(-1), std::out_of_range);
    REQUIRE_THROWS_AS(v.at(1),  std::out_of_range);

    
    REQUIRE_NOTHROW(v.at(0));
    REQUIRE(v.at(0) == 42);
}

TEST_CASE("insert at begin/middle/end maintains order", "[insert]") {
    Vector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.push_back(4);     

    v.insert(0, 0);     
    REQUIRE(v.size() == 4);
    REQUIRE(v[0] == 0);

    v.insert(2, 2);     
    for (int i = 0; i < 5; ++i) REQUIRE(v[i] == i);

    v.insert(v.size(), 5); 
    REQUIRE(v.back() == 5);

    REQUIRE_THROWS_AS(v.insert(-1, 99), std::out_of_range);
    REQUIRE_THROWS_AS(v.insert(v.size() + 1, 99), std::out_of_range);
}

TEST_CASE("erase at begin/middle/end compacts elements", "[erase]") {
    Vector<int> v;
    for (int i = 0; i < 6; ++i) v.push_back(i); // 0 through 5

    v.erase(2); // take out 2
    REQUIRE(v.size() == 5);
    REQUIRE(v[2] == 3);

    v.erase(0); // take out 0
    REQUIRE(v.front() == 1);

    v.erase(v.size() - 1); // take out 5
    REQUIRE(v.back() == 4);

    REQUIRE_THROWS_AS(v.erase(-1), std::out_of_range);
    REQUIRE_THROWS_AS(v.erase(v.size()), std::out_of_range);
}

TEST_CASE("reserve grows capacity and preserves data", "[reserve]") {
    Vector<int> v;
    for (int i = 1; i <= 3; ++i) v.push_back(i); // [1,2,3]
    int old_cap = v.capacity();

    v.reserve(old_cap + 8);
    REQUIRE(v.capacity() >= old_cap + 8);
    REQUIRE(v.size() == 3);
    REQUIRE(v[0] == 1);
    REQUIRE(v[1] == 2);
    REQUIRE(v[2] == 3);

    // shouldn't shrink
    int cap_now = v.capacity();
    v.reserve(1);
    REQUIRE(v.capacity() == cap_now);
}

TEST_CASE("pop_back reduces size and triggers shrink eventually", "[pop_back][shrink]") {
    Vector<int> v;
    for (int i = 0; i < 8; ++i) v.push_back(i);
    REQUIRE(v.size() == 8);
    int cap_initial = v.capacity();
    REQUIRE(cap_initial >= 8);

    // pop 6 elements; capacity shrinks
    for (int k = 0; k < 6; ++k) v.pop_back(); // size -> 2
    REQUIRE(v.size() == 2);
    // capacity should reduce
    REQUIRE(v.capacity() <= cap_initial);

    // pop remaining
    v.pop_back(); // 1
    v.pop_back(); // 0
    REQUIRE(v.size() == 0);
    REQUIRE(v.capacity() >= 1);
}

TEST_CASE("shrink_to_fit trims excess capacity", "[shrink_to_fit]") {
    Vector<int> v;
    for (int i = 0; i < 5; ++i) v.push_back(i);
    REQUIRE(v.capacity() >= 5);

    v.shrink_to_fit();
    REQUIRE(v.capacity() == std::max(1, v.size()));

    // clear + shrink again
    while (!v.empty()) v.pop_back();
    v.shrink_to_fit();
    REQUIRE(v.capacity() == 1);
}

TEST_CASE("const view act correctly", "[const]") {
    Vector<int> v;
    for (int i = 0; i < 4; ++i) v.push_back(i + 10); // 10,11,12,13
    const Vector<int>& cv = v;

    REQUIRE(cv.size() == 4);
    REQUIRE(cv[0] == 10);
    REQUIRE(cv.at(3) == 13);
    REQUIRE_THROWS_AS(cv.at(4), std::out_of_range);
}

