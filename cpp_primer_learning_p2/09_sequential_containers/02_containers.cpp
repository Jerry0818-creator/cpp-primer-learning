// ============================================================================
// Chapter 9: Sequential Containers (C++26)
// Every section 9.1 - 9.6 is demonstrated once with zero overlapping examples.
// Uses `using namespace std;` as requested, with __has_include fallbacks for
// C++26 <inplace_vector> and <hive> where GCC 15.2.0 / libstdc++ lacks them.
// ============================================================================

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <deque>
#include <format>
#include <forward_list>
#include <iostream>
#include <iterator>
#include <list>
#include <new>
#include <print>
#include <queue>
#include <ranges>
#include <span>
#include <stack>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace std;

// ----------------------------------------------------------------------------
// C++26 Feature Detection & Compatibility Fallbacks (<inplace_vector>, <hive>)
// ----------------------------------------------------------------------------
#if defined(__has_include) && __has_include(<inplace_vector>)
#include <inplace_vector>
namespace c26_seq {
    template <typename T, size_t N>
    using inplace_vector = std::inplace_vector<T, N>;
}
#else
namespace c26_seq {
    template <typename T, size_t N>
    class inplace_vector {
        alignas(T) array<byte, sizeof(T) * N> storage_{};
        size_t size_ = 0;

        T* slot(size_t i) noexcept {
            return launder(reinterpret_cast<T*>(storage_.data() + i * sizeof(T)));
        }
        const T* slot(size_t i) const noexcept {
            return launder(reinterpret_cast<const T*>(storage_.data() + i * sizeof(T)));
        }

    public:
        static constexpr size_t max_capacity = N;
        inplace_vector() = default;
        ~inplace_vector() { clear(); }

        inplace_vector(const inplace_vector& other) {
            for (size_t i = 0; i < other.size_; ++i) push_back(*other.slot(i));
        }
        inplace_vector& operator=(const inplace_vector& other) {
            if (this != &other) {
                clear();
                for (size_t i = 0; i < other.size_; ++i) push_back(*other.slot(i));
            }
            return *this;
        }

        void push_back(const T& value) {
            if (size_ >= N) throw bad_alloc{};
            construct_at(slot(size_), value);
            ++size_;
        }
        void push_back(T&& value) {
            if (size_ >= N) throw bad_alloc{};
            construct_at(slot(size_), move(value));
            ++size_;
        }
        T* try_push_back(const T& value) noexcept {
            if (size_ >= N) return nullptr;
            T* p = construct_at(slot(size_), value);
            ++size_;
            return p;
        }
        void clear() noexcept {
            for (size_t i = 0; i < size_; ++i) destroy_at(slot(i));
            size_ = 0;
        }

        size_t size() const noexcept { return size_; }
        constexpr size_t capacity() const noexcept { return N; }
        T* data() noexcept { return slot(0); }
        const T* data() const noexcept { return slot(0); }
        T& operator[](size_t i) noexcept { return *slot(i); }
        const T& operator[](size_t i) const noexcept { return *slot(i); }
        T* begin() noexcept { return slot(0); }
        T* end() noexcept { return slot(size_); }
        const T* begin() const noexcept { return slot(0); }
        const T* end() const noexcept { return slot(size_); }
    };
}
#endif

#if defined(__has_include) && __has_include(<hive>)
#  include <hive>
namespace c26_seq {
    template <typename T>
    using hive = std::hive<T>;
}
#else
namespace c26_seq {
    template <typename T>
    class hive {
        struct Entry {
            T value;
            bool alive = true;
        };
        list<Entry> entries_;

    public:
        class iterator {
            typename list<Entry>::iterator it_;
            typename list<Entry>::iterator end_;

            void skip_dead() {
                while (it_ != end_ && !it_->alive) ++it_;
            }

        public:
            using value_type = T;
            using difference_type = ptrdiff_t;
            using pointer = T*;
            using reference = T&;
            using iterator_category = forward_iterator_tag;

            iterator(typename list<Entry>::iterator it, typename list<Entry>::iterator end)
                : it_(it), end_(end) {
                skip_dead();
            }
            T& operator*() const { return it_->value; }
            T* operator->() const { return &it_->value; }
            iterator& operator++() {
                ++it_;
                skip_dead();
                return *this;
            }
            bool operator==(const iterator& other) const { return it_ == other.it_; }
        };

        template <typename... Args>
        iterator emplace(Args&&... args) {
            for (auto it = entries_.begin(); it != entries_.end(); ++it) {
                if (!it->alive) {
                    destroy_at(&it->value);
                    construct_at(&it->value, forward<Args>(args)...);
                    it->alive = true;
                    return iterator(it, entries_.end());
                }
            }
            entries_.emplace_back(Entry{T(forward<Args>(args)...), true});
            return iterator(prev(entries_.end()), entries_.end());
        }

        void erase(iterator pos) {
            if (pos != end()) {
                for (auto it = entries_.begin(); it != entries_.end(); ++it) {
                    if (&it->value == &(*pos)) {
                        it->alive = false;
                        break;
                    }
                }
            }
        }

        iterator begin() { return iterator(entries_.begin(), entries_.end()); }
        iterator end() { return iterator(entries_.end(), entries_.end()); }
    };
}
#endif

// Helper used in 9.2.1 to inspect contiguous memory via span + println
void print_span_view(string_view label, span<const int> view) {
    println("[9.2.1 span] {} (count={}):", label, view.size());
    for (size_t i = 0; i < view.size(); ++i) {
        print("  [{}]={}", i, view[i]);
    }
    println("");
}

// ----------------------------------------------------------------------------
// 9.1 Overview of the Sequential Containers
// ----------------------------------------------------------------------------
void demo_9_1_overview() {
    println("--- 9.1 Overview of Sequential Containers ---");
    vector<int> v = {1, 2};
    c26_seq::inplace_vector<int, 4> iv;
    iv.push_back(10);
    deque<int> d = {20, 30};
    list<int> l = {100, 200};
    forward_list<int> fl = {7, 8};
    array<int, 2> a = {5, 6};
    c26_seq::hive<int> h;
    h.emplace(42);
    string s = "seq";
    println("  v.front={}, iv[0]={}, d.back={}, l.front={}, fl.front={}, a[1]={}, *h.begin()={}, s={}",
            v.front(), iv[0], d.back(), l.front(), fl.front(), a[1], *h.begin(), s);
}

// ----------------------------------------------------------------------------
// 9.2 Container Library Overview (9.2.1 - 9.2.7)
// ----------------------------------------------------------------------------
void demo_9_2_overview() {
    println("\n--- 9.2 Container Library Overview ---");

    // 9.2.1 Iterators + span
    vector<int> base = {10, 20, 30, 40};
    print_span_view("base vector", base);
    for (auto it = base.cbegin(); it != base.cend(); ++it) {
        print("{} ", *it);
    }
    println("");

    // 9.2.2 Container Type Members
    using VecVal = vector<int>::value_type;
    using VecSize = vector<int>::size_type;
    using VecDiff = vector<int>::difference_type;
    VecVal first_val = 99;
    VecSize sz = 1;
    VecDiff diff = 3;
    println("  [9.2.2 types] val={}, sz={}, diff={}", first_val, sz, diff);

    // 9.2.3 begin and end Members
    deque<int> empty_dq;
    println("  [9.2.3 begin/end] empty_dq begin==end: {}", empty_dq.begin() == empty_dq.end());
    println("  [9.2.3 non-member] std::size(base)={}, std::empty(empty_dq)={}",
            size(base), empty(empty_dq));

    // 9.2.4 Defining and Initializing a Container
    vector<int> count_init(3, 7);          // 3 copies of 7
    vector<int> range_init(base.begin() + 1, base.end()); // {20, 30, 40}
    vector<int> braced_two_ints{3, 7};     // 2 elements: 3 and 7
    println("  [9.2.4 init] count_init.size()={}, range_init[0]={}, braced_two_ints.size()={}",
            count_init.size(), range_init[0], braced_two_ints.size());

    // 9.2.5 Assignment and swap
    vector<int> assigned;
    assigned = range_init;
    assigned.assign({50, 60});
    assigned.swap(count_init);
    println("  [9.2.5 assign/swap] after swap assigned[0]={}, count_init[0]={}",
            assigned[0], count_init[0]);

    // 9.2.6 Container Size Operations
    println("  [9.2.6 size] empty={}, size={}, max_size>0={}",
            assigned.empty(), assigned.size(), assigned.max_size() > 0);

    // 9.2.7 Relational Operators
    vector<int> lhs = {1, 2, 3};
    vector<int> rhs = {1, 2, 4};
    println("  [9.2.7 relational] lhs < rhs: {}, lhs == rhs: {}", lhs < rhs, lhs == rhs);
}

// ----------------------------------------------------------------------------
// 9.3 Sequential Container Operations (9.3.1 - 9.3.6)
// ----------------------------------------------------------------------------
void demo_9_3_operations() {
    println("\n--- 9.3 Sequential Container Operations ---");

    // 9.3.1 Adding Elements
    deque<int> dq = {20};
    dq.push_front(10);
    dq.emplace_back(30);
    dq.insert(dq.begin() + 1, 15); // {10, 15, 20, 30}

    c26_seq::inplace_vector<int, 3> iv;
    iv.push_back(1);
    iv.push_back(2);
    int* ok_ptr = iv.try_push_back(3);
    int* full_ptr = iv.try_push_back(4);
    println("  [9.3.1 add] dq.size()={}, ok_ptr={}, full_ptr_is_null={}",
            dq.size(), *ok_ptr, full_ptr == nullptr);

    // 9.3.2 Accessing Elements
    try {
        println("  [9.3.2 access] dq.front()={}, dq.back()={}, at(1)={}",
                dq.front(), dq.back(), dq.at(1));
        [[maybe_unused]] int boom = dq.at(99);
    } catch (const out_of_range& e) {
        println("  [9.3.2 out_of_range] {}", e.what());
    }

    // 9.3.3 Erasing Elements
    vector<int> v = {1, 2, 3, 2, 4};
    v.pop_back();
    v.erase(v.begin());          // removes 1 -> {2, 3, 2}
    erase(v, 2);                 // C++20 non-member erase -> {3}
    println("  [9.3.3 erase] remaining v[0]={}, size={}", v[0], v.size());

    // 9.3.4 Specialized forward_list Operations
    forward_list<int> fl1 = {10, 30};
    forward_list<int> fl2 = {20, 40};
    fl1.insert_after(fl1.begin(), 15); // {10, 15, 30}
    fl1.splice_after(fl1.before_begin(), fl2); // moves 20, 40 to front of fl1
    fl1.sort();
    print("  [9.3.4 forward_list sorted]: ");
    for (int x : fl1) print("{} ", x);
    println("");

    // 9.3.5 Resizing a Container
    vector<int> rv = {5, 6};
    rv.resize(4, 9); // {5, 6, 9, 9}
    rv.resize(2);    // {5, 6}
    println("  [9.3.5 resize] rv.size()={}, rv.back()={}", rv.size(), rv.back());

    // 9.3.6 Container Operations May Invalidate Iterators (hive stability demo)
    c26_seq::hive<int> hv;
    auto h1 = hv.emplace(111);
    auto h2 = hv.emplace(222);
    auto h3 = hv.emplace(333);
    int* ptr_to_333 = &(*h3);
    hv.erase(h2);
    hv.emplace(444);
    print("  [9.3.6 hive stable ptr *ptr_to_333={}]: ", *ptr_to_333);
    for (int x : hv) print("{} ", x);
    println("(*h1={})", *h1);
}

// ----------------------------------------------------------------------------
// 9.4 How a vector Grows
// ----------------------------------------------------------------------------
void demo_9_4_vector_growth() {
    println("\n--- 9.4 How a vector Grows ---");
    vector<int> g;
    g.reserve(16);
    size_t prev_cap = g.capacity();
    for (int i = 0; i < 20; ++i) {
        g.push_back(i);
        if (g.capacity() != prev_cap) {
            println("  growth at i={}: cap {} -> {}", i, prev_cap, g.capacity());
            prev_cap = g.capacity();
        }
    }
    g.shrink_to_fit();
    println("  after shrink_to_fit: size={}, capacity={}", g.size(), g.capacity());
}

// ----------------------------------------------------------------------------
// 9.5 Additional string Operations (9.5.1 - 9.5.5)
// ----------------------------------------------------------------------------
void demo_9_5_string_ops() {
    println("\n--- 9.5 Additional string Operations ---");

    // 9.5.1 Other Ways to Construct strings
    const char* raw_cstr = "abcdef";
    string s_counted(raw_cstr, 4);        // "abcd"
    string s_substr(s_counted, 1, 2);     // "bc"
    string_view sv = raw_cstr;
    string s_from_sv(sv.substr(2, 3));    // "cde"
    println("  [9.5.1 construct] counted={}, substr={}, from_sv={}",
            s_counted, s_substr, s_from_sv);

    // 9.5.2 Other Ways to Change a string
    string s_mod = "hello world";
    s_mod.replace(6, 5, "C++26");         // "hello C++26"
    s_mod.insert(5, "!");                // "hello! C++26"
    s_mod.erase(5, 1);                   // "hello C++26"
    println("  [9.5.2 modify] {} | substr(6)={}", s_mod, s_mod.substr(6));

    // 9.5.3 string Search Operations
    string hay = "alpha-beta-123";
    auto first_dash = hay.find('-');
    auto last_dash = hay.rfind('-');
    auto first_digit = hay.find_first_of("0123456789");
    auto first_non_alpha = hay.find_first_not_of("abcdefghijklmnopqrstuvwxyz");
    println("  [9.5.3 search] find-={}, rfind-={}, first_digit={}, first_non_alpha={}",
            first_dash, last_dash, first_digit, first_non_alpha);

    // 9.5.4 The compare Functions
    string cmp_a = "report_2026_final";
    int sub_cmp = cmp_a.compare(7, 4, "2026"); // compares "2026" with "2026" -> 0
    println("  [9.5.4 compare] sub_cmp={}", sub_cmp);

    // 9.5.5 Numeric Conversions
    string num_str = to_string(4096);
    size_t idx = 0;
    long parsed_l = stol("8192px"s, &idx);
    int charconv_val = 0;
    string_view digits = "2026";
    from_chars(digits.data(), digits.data() + digits.size(), charconv_val);
    println("  [9.5.5 numeric] to_string={}, stol={} (idx={}), from_chars={}",
            num_str, parsed_l, idx, charconv_val);
}

// ----------------------------------------------------------------------------
// 9.6 Container Adaptors
// ----------------------------------------------------------------------------
void demo_9_6_adaptors() {
    println("\n--- 9.6 Container Adaptors ---");

    stack<int> st;
    st.push(1);
    st.push(2);
    int top_st = st.top();
    st.pop();

    queue<int> q;
    q.push(10);
    q.push(20);
    int front_q = q.front();
    q.pop();

    priority_queue<int> pq; // max-heap by default
    pq.push(15);
    pq.push(50);
    pq.push(30);
    int top_pq = pq.top();
    pq.pop();

    println("  stack top={}, queue front={}, priority_queue max top={}",
            top_st, front_q, top_pq);
}

int main() {
    demo_9_1_overview();
    demo_9_2_overview();
    demo_9_3_operations();
    demo_9_4_vector_growth();
    demo_9_5_string_ops();
    demo_9_6_adaptors();
    return 0;
}