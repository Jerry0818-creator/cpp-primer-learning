//
// Created by jerry on 17/12/26.
//
// ============================================================================
// 10_generic_algorithms.cpp
// Chapter 10: Generic Algorithms (10.1 - 10.6) using C++26 & `using namespace std;`
// ============================================================================

#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <numeric>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Record {
    string name;
    int score;
};

bool compare_by_score_desc(const Record& a, const Record& b) {
    return a.score > b.score;
}

// 10.1 Overview & 10.2 A First Look at the Algorithms (10.2.1 - 10.2.3)
void demo_10_1_and_10_2() {
    println("=== 10.1 & 10.2 Overview + Read-Only / Write / Reorder ===");

    // 10.2.2 Write: iota + fill_n
    vector<int> nums(6);
    iota(nums.begin(), nums.end(), 10); // {10, 11, 12, 13, 14, 15}
    fill_n(nums.begin(), 2, 12);         // {12, 12, 12, 13, 14, 15}

    // 10.2.1 Read-only: find, count, accumulate, ranges::all_of
    auto found = find(nums.begin(), nums.end(), 14);
    auto twelves = count(nums.begin(), nums.end(), 12);
    int total = accumulate(nums.begin(), nums.end(), 0);
    bool all_positive = ranges::all_of(nums, [](int x) { return x > 0; });
    println("  found_14={}, count_12={}, sum={}, all_positive={}",
            found != nums.end(), twelves, total, all_positive);

    // 10.2.3 Reorder: sort + unique
    vector<int> messy = {40, 10, 20, 20, 30, 10};
    ranges::sort(messy);
    auto dup_start = unique(messy.begin(), messy.end());
    messy.erase(dup_start, messy.end());
    print("  deduped sorted: ");
    for (int x : messy) print("{} ", x);
    println("");
}

// 10.3 Customizing Operations (10.3.1 - 10.3.4)
void demo_10_3_customizing() {
    println("\n=== 10.3 Customizing Operations ===");

    // 10.3.1 Passing a function
    vector<Record> items = {{"alpha", 70}, {"beta", 95}, {"gamma", 95}, {"delta", 60}};
    stable_sort(items.begin(), items.end(), compare_by_score_desc);

    // 10.3.2 Lambda expressions + C++20/26 projection
    int min_cutoff = 75;
    auto passing_count = ranges::count_if(items, [min_cutoff](int s) { return s >= min_cutoff; }, &Record::score);

    // 10.3.3 Lambda captures (init-capture & mutable) + explicit return type
    int base_bonus = 5;
    auto make_adjusted = [bonus = base_bonus * 2](int raw) mutable -> double {
        bonus += 1;
        return static_cast<double>(raw + bonus);
    };

    // 10.3.4 Binding arguments via bind_front
    auto check_at_least_80 = bind_front(greater_equal<int>{}, 80); // 80 >= x -> x <= 80
    println("  top={}, passing_ge_75={}, adjusted_90={}, le_80_for_75={}",
            items.front().name, passing_count, make_adjusted(90), check_at_least_80(75));
}

// 10.4 Revisiting Iterators (10.4.1 - 10.4.3)
void demo_10_4_iterators() {
    println("\n=== 10.4 Revisiting Iterators ===");

    // 10.4.1 Insert iterators
    vector<int> src = {1, 2, 3, 4};
    vector<int> even_only;
    copy_if(src.begin(), src.end(), back_inserter(even_only), [](int x) { return x % 2 == 0; });

    // 10.4.2 iostream iterators
    istringstream iss("100 200 300");
    vector<int> from_stream(istream_iterator<int>{iss}, istream_iterator<int>{});
    ostringstream oss;
    copy(from_stream.begin(), from_stream.end(), ostream_iterator<int>(oss, ","));

    // 10.4.3 Reverse iterators
    print("  even_only reverse: ");
    for (auto rit = even_only.rbegin(); rit != even_only.rend(); ++rit) {
        print("{} ", *rit);
    }
    println("| stream_out='{}'", oss.str());
}

// 10.5 Structure of Generic Algorithms (10.5.1 - 10.5.3) & 10.6 Container-Specific
void demo_10_5_and_10_6() {
    println("\n=== 10.5 Structure & 10.6 Container-Specific ===");

    // 10.5.3 Naming convention: *_copy_if leaves source untouched
    vector<int> raw = {3, 8, 1, 6, 9};
    vector<int> high_vals;
    remove_copy_if(raw.begin(), raw.end(), back_inserter(high_vals), [](int x) { return x < 6; });
    println("  [10.5.3] raw.size()={}, high_vals.size()={}", raw.size(), high_vals.size());

    // 10.6 Container-specific list operations
    list<int> lst1 = {5, 1, 9};
    list<int> lst2 = {8, 2};
    lst1.sort();
    lst2.sort();
    lst1.merge(lst2);
    lst1.remove_if([](int x) { return x < 3; });
    lst1.reverse();

    print("  [10.6 list] ");
    for (int x : lst1) print("{} ", x);
    println("");
}

int main() {
    demo_10_1_and_10_2();
    demo_10_3_customizing();
    demo_10_4_iterators();
    demo_10_5_and_10_6();
    return 0;
}

