//
// Created by jerry on 18/12/26.
//
// ============================================================================
// 11_to_19_comprehensive_cpp26.cpp
// Comprehensive C++26 Reference & Code Examples for C++ Primer (Ch. 11 - 19)
// Uses `using namespace std;` with beginner notes and C++26 features.
// ============================================================================

#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cctype>
#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <format>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <memory_resource>
#include <optional>
#include <print>
#include <random>
#include <ranges>
#include <regex>
#include <set>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#if defined(__has_include) && __has_include(<mdspan>)
#  include <mdspan>
#  define HAS_MDSPAN 1
#else
#  define HAS_MDSPAN 0
#endif

using namespace std;

// ============================================================================
// CHAPTER 11: ASSOCIATIVE CONTAINERS (11.1 - 11.6)
// Beginner Notes:
//   - Associative containers store/retrieve elements by KEY rather than index.
//   - Ordered (`map`, `set`, `multimap`, `multiset`) require `<` (or a custom
//     comparator / transparent comparator like `less<>`) and keep keys sorted.
//   - Unordered (`unordered_map`, `unordered_set`, `unordered_multimap`,
//     `unordered_multiset`) hash keys into buckets; keys need hash + `==`.
//   - `map` / `set` / `unordered_map` / `unordered_set` forbid duplicate keys;
//     `multi*` versions allow duplicate keys.
//   - `extract()` and `insert(node)` move nodes between containers without
//     re-allocating or copying the element value.
//   - Transparent lookup (`contains`, `find`, `count` with `string_view` when
//     comparator is `less<>` or hash/equal support heterogeneous lookup) avoids
//     building temporary `std::string` objects on lookup.
// ============================================================================
void demo_ch11_associative() {
    println("\n=== CHAPTER 11: ASSOCIATIVE CONTAINERS ===");

    // 11.1 Using an Associative Container + 11.2 Overview (pair, set, map)
    map<string, size_t, less<>> word_freq; // `less<>` enables transparent lookup
    vector<string> words = {"c26", "cpp", "c26", "primer", "cpp", "c26"};
    for (const auto& w : words) {
        ++word_freq[w]; // Default-inserts 0 if missing, then increments
    }

    set<string, less<>> stop_words = {"the", "a", "an"};
    pair<map<string, size_t, less<>>::iterator, bool> ins =
        word_freq.try_emplace("ranges", 1); // C++17/26: no temp string/val if exists
    println("  inserted 'ranges'={}", ins.second);

    // 11.3 Operations on Associative Containers
    // - Iterators to `set` and `map` keys are `const` (cannot mutate key in place).
    // - `erase(key)` returns number of erased elements (0 or 1 for unique keys).
    // - `extract(key)` detaches a node handle so it can be re-inserted elsewhere.
    string_view query = "c26"; // No temporary string allocation thanks to `less<>`
    if (word_freq.contains(query)) {
        println("  transparent lookup '{}' -> {}", query, word_freq.find(query)->second);
    }

    multimap<string, int> grades;
    grades.emplace("alice", 90);
    grades.emplace("alice", 96);
    grades.emplace("bob", 84);
    auto [g_begin, g_end] = grades.equal_range("alice");
    print("  alice grades: ");
    for (auto it = g_begin; it != g_end; ++it) {
        print("{} ", it->second);
    }
    println("");

    if (auto node = word_freq.extract("primer"); !node.empty()) {
        node.key() = "cpp_primer"; // Safe: key is non-const inside a node_handle!
        word_freq.insert(move(node));
    }
    size_t erased_count = word_freq.erase("nonexistent");
    println("  erased nonexistent={}, stop_words.contains('the')={}",
            erased_count, stop_words.contains("the"));

    // 11.4 Unordered Containers (hash buckets, load factor)
    unordered_map<string, int> cache;
    cache.reserve(16);
    cache.insert_or_assign("max_retries", 3);
    cache.insert_or_assign("max_retries", 5); // Updates existing value
    println("  unordered_map max_retries={}, load_factor={:.2f}",
            cache.at("max_retries"), cache.load_factor());
}

// ============================================================================
// CHAPTER 12: DYNAMIC MEMORY & SMART POINTERS (12.1 - 12.3)
// Beginner Notes:
//   - Dynamic memory lives on the free store (heap) and outlives the block
//     where it was allocated until explicitly destroyed/freed.
//   - Prefer `make_unique` and `make_shared` over bare `new`: they avoid
//     memory leaks and construct the object cleanly in one expression.
//   - `unique_ptr<T>` owns one object exclusively; `unique_ptr<T[]>` manages a
//     dynamically allocated array and calls `delete[]`.
//   - `shared_ptr<T>` shares ownership via atomic reference counting; `weak_ptr<T>`
//     observes without owning (`lock()` returns `shared_ptr` or empty if expired).
//   - `std::allocator<T>` separates raw memory allocation (`allocate`/`deallocate`)
//     from object construction/destruction (`construct_at`/`destroy_at`).
// ============================================================================
struct SensorReading {
    int id;
    double value;
    ~SensorReading() { /* cleanup hook */ }
};

void demo_ch12_dynamic_memory() {
    println("\n=== CHAPTER 12: DYNAMIC MEMORY & SMART POINTERS ===");

    // 12.1.1 - 12.1.3 unique_ptr, shared_ptr, weak_ptr
    auto r1 = make_unique<SensorReading>(1, 36.6);
    unique_ptr<SensorReading> r2 = move(r1); // Ownership transferred; r1 is null
    println("  r1 null={}, r2 id={}, val={:.1f}", r1 == nullptr, r2->id, r2->value);

    shared_ptr<string> shared_cfg = make_shared<string>("timeout=30s");
    weak_ptr<string> observer = shared_cfg;
    if (auto locked = observer.lock()) {
        println("  weak_ptr locked -> '{}', use_count={}", *locked, shared_cfg.use_count());
    }
    shared_cfg.reset();
    println("  after reset, weak_ptr expired={}", observer.expired());

    // 12.2 Managing Arrays Dynamically & 12.3 Using the Library (`allocator`)
    unique_ptr<int[]> dyn_arr = make_unique<int[]>(4);
    for (size_t i = 0; i < 4; ++i) dyn_arr[i] = static_cast<int>((i + 1) * 10);

    allocator<int> alloc;
    int* raw_block = alloc.allocate(3);
    for (size_t i = 0; i < 3; ++i) {
        construct_at(raw_block + i, static_cast<int>(i + 100));
    }
    println("  dyn_arr[2]={}, raw_block[1]={}", dyn_arr[2], raw_block[1]);
    for (size_t i = 0; i < 3; ++i) {
        destroy_at(raw_block + i);
    }
    alloc.deallocate(raw_block, 3);
}

// ============================================================================
// CHAPTER 13: COPY CONTROL & MOVE SEMANTICS (13.1 - 13.6)
// Beginner Notes:
//   - Copy constructor initializes a new object from an existing one; copy
//     assignment replaces an already-constructed object's state.
//   - Move constructor & move assignment transfer ownership from rvalues (`&&`)
//     so expensive buffers/handles don't have to be deep-copied.
//   - Always check for self-assignment (`if (this == &rhs) return *this;`) in
//     manual copy/move assignment operators.
//   - `std::move` unconditionally casts an lvalue to an rvalue reference (it does
//     not move by itself); `std::forward<T>(x)` preserves lvalue/rvalue-ness
//     inside forwarding templates.
//   - C++26 supports `= delete("reason")` to explain why a function is deleted.
// ============================================================================
class IntBuffer {
    size_t cap_ = 0;
    unique_ptr<int[]> buf_;

public:
    explicit IntBuffer(size_t n) : cap_(n), buf_(make_unique<int[]>(n)) {
        for (size_t i = 0; i < cap_; ++i) buf_[i] = static_cast<int>(i);
    }

    // Copy constructor (deep copy)
    IntBuffer(const IntBuffer& other) : cap_(other.cap_), buf_(make_unique<int[]>(other.cap_)) {
        copy_n(other.buf_.get(), cap_, buf_.get());
    }

    // Copy assignment (copy-and-swap / safe self-assignment)
    IntBuffer& operator=(const IntBuffer& other) {
        if (this == &other) return *this;
        IntBuffer tmp(other);
        swap(*this, tmp);
        return *this;
    }

    // Move constructor (steals pointer & capacity)
    IntBuffer(IntBuffer&& other) noexcept : cap_(other.cap_), buf_(move(other.buf_)) {
        other.cap_ = 0;
    }

    // Move assignment
    IntBuffer& operator=(IntBuffer&& other) noexcept {
        if (this == &other) return *this;
        cap_ = other.cap_;
        buf_ = move(other.buf_);
        other.cap_ = 0;
        return *this;
    }

    ~IntBuffer() = default;

    friend void swap(IntBuffer& a, IntBuffer& b) noexcept {
        using std::swap;
        swap(a.cap_, b.cap_);
        swap(a.buf_, b.buf_);
    }

    size_t size() const noexcept { return cap_; }
    int at(size_t idx) const { return buf_[idx]; }
};

template <typename T, typename... Args>
unique_ptr<T> make_forwarded(Args&&... args) {
    return unique_ptr<T>(new T(forward<Args>(args)...));
}

void demo_ch13_copy_move() {
    println("\n=== CHAPTER 13: COPY CONTROL & MOVE SEMANTICS ===");

    IntBuffer b1(4);
    IntBuffer b2 = b1;       // Copy ctor
    IntBuffer b3(2);
    b3 = b1;                 // Copy assignment
    IntBuffer b4 = move(b1); // Move ctor

    auto p = make_forwarded<string>(5, '*');
    println("  b1.size()={}, b4.size()={}, b4.at(3)={}, forwarded='{}'",
            b1.size(), b4.size(), b4.at(3), *p);
}

// ============================================================================
// CHAPTER 14: OVERLOADED OPERATIONS & CONVERSIONS (14.1 - 14.9)
// Beginner Notes:
//   - Overloaded operators let user-defined types work naturally with built-in
//     syntax (`+`, `==`, `<=>`, `<<`, `[]`, `()`).
//   - Prefer non-member operators for symmetric binary operations (like `+` or
//     `==`) so implicit conversions work on both left and right operands.
//   - `operator<=>` (spaceship, C++20/26) generates `<`, `<=`, `>`, `>=`
//     cleanly; `= default` compares members in declaration order.
//   - Function-call operator `operator()` turns a class instance into a functor
//     (function object) that can hold state across calls.
//   - `explicit` on single-arg constructors or conversion operators prevents
//     accidental implicit conversions.
// ============================================================================
struct Vec2D {
    double x = 0.0;
    double y = 0.0;

    constexpr Vec2D() = default;
    constexpr explicit Vec2D(double uniform) : x(uniform), y(uniform) {}
    constexpr Vec2D(double x_val, double y_val) : x(x_val), y(y_val) {}

    constexpr auto operator<=>(const Vec2D&) const = default;

    constexpr Vec2D& operator+=(const Vec2D& rhs) noexcept {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }

    friend constexpr Vec2D operator+(Vec2D lhs, const Vec2D& rhs) noexcept {
        lhs += rhs;
        return lhs;
    }

    friend ostream& operator<<(ostream& os, const Vec2D& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }

    explicit constexpr operator bool() const noexcept {
        return x != 0.0 || y != 0.0;
    }
};

class CounterFunctor {
    int current_ = 0;
    int step_ = 1;

public:
    explicit CounterFunctor(int start = 0, int step = 1) : current_(start), step_(step) {}
    int operator()() {
        int val = current_;
        current_ += step_;
        return val;
    }
};

void demo_ch14_overloads() {
    println("\n=== CHAPTER 14: OVERLOADED OPERATIONS & CONVERSIONS ===");

    Vec2D a{1.0, 2.0};
    Vec2D b{3.0, 4.0};
    Vec2D c = a + b;
    ostringstream oss;
    oss << c;

    CounterFunctor next_even(0, 2);
    int n1 = next_even();
    int n2 = next_even();

    function<int(int, int)> op = [](int lhs, int rhs) { return lhs * rhs; };

    println("  a+b={}, a<b={}, bool(c)={}, evens=({}, {}), fn(6,7)={}",
            oss.str(), a < b, static_cast<bool>(c), n1, n2, op(6, 7));
}

// ============================================================================
// CHAPTER 15: OBJECT-ORIENTED PROGRAMMING (15.1 - 15.9)
// Beginner Notes:
//   - Base classes define common interfaces; derived classes inherit members
//     under `public`, `protected`, or `private` access specifiers.
//   - `virtual` functions enable dynamic (runtime) binding through pointers or
//     references to a base type; `= 0` makes a function pure virtual (abstract).
//   - Use `override` on every overriding function and `final` on classes/methods
//     that should not be further overridden.
//   - A polymorphic base class MUST have a `virtual` destructor so deleting a
//     derived object through a base pointer runs the derived destructor too.
//   - Object slicing happens when a derived value is copied into a base object
//     by value—always pass/store polymorphic objects via references or pointers.
// ============================================================================
class Account {
protected:
    string owner_;
    double balance_;

public:
    Account(string owner, double balance) : owner_(move(owner)), balance_(balance) {}
    virtual ~Account() = default;

    string_view owner() const noexcept { return owner_; }
    double balance() const noexcept { return balance_; }

    virtual void deposit(double amount) {
        if (amount > 0.0) balance_ += amount;
    }

    virtual string_view account_type() const noexcept { return "Account"; }
};

class SavingsAccount final : public Account {
    double bonus_rate_;

public:
    SavingsAccount(string owner, double balance, double bonus_rate)
        : Account(move(owner), balance), bonus_rate_(bonus_rate) {}

    void deposit(double amount) override {
        if (amount > 0.0) {
            balance_ += amount * (1.0 + bonus_rate_);
        }
    }

    string_view account_type() const noexcept override { return "SavingsAccount"; }
};

void demo_ch15_oop() {
    println("\n=== CHAPTER 15: OBJECT-ORIENTED PROGRAMMING ===");

    unique_ptr<Account> acct = make_unique<SavingsAccount>("jerry", 100.0, 0.10);
    acct->deposit(50.0); // Dynamic dispatch calls SavingsAccount::deposit (+55.0 -> 155.0)

    // Slicing contrast: copying dereferenced derived into a value `Account` drops derived behavior
    Account sliced = *acct;
    println("  polymorphic type={}, balance={:.2f} | sliced type={}, balance={:.2f}",
            acct->account_type(), acct->balance(), sliced.account_type(), sliced.balance());
}

// ============================================================================
// CHAPTER 16: TEMPLATES & GENERIC PROGRAMMING (16.1 - 16.5)
// Beginner Notes:
//   - Function and class templates are instantiated by the compiler for the
//     types/values used; non-type template parameters (NTTPs) can be values
//     like `size_t N` or structural types.
//   - Concepts & `requires` constraints specify requirements on template args
//     directly in the signature instead of relying on cryptic instantiation errors.
//   - Variadic templates (`typename... Ts`, `Ts&&... args`) accept any number
//     of arguments; fold expressions (`(... + args)`) reduce packs cleanly.
//   - C++26 pack indexing (`args...[I]`) accesses the `I`-th element of a
//     parameter pack directly when supported.
//   - Type traits (`<type_traits>`) inspect and transform types at compile time.
// ============================================================================
template <typename T>
concept Summable = requires(T a, T b) {
    { a + b } -> convertible_to<T>;
};

template <Summable... Ts>
constexpr auto sum_all(Ts... vals) {
    return (... + vals); // Unary left fold expression
}

template <typename T, size_t Extent>
struct FixedRing {
    array<T, Extent> data{};
    static constexpr size_t extent = Extent;
};

template <size_t Idx, typename... Args>
    requires (Idx < sizeof...(Args))
constexpr auto nth_arg(Args... args) {
#if defined(__cpp_pack_indexing)
    return args...[Idx];
#else
    return get<Idx>(forward_as_tuple(args...));
#endif
}

template <typename T>
void describe_type() {
    println("  is_integral={}, is_pointer={}, decay_same_as_int={}",
            is_integral_v<T>, is_pointer_v<T>, is_same_v<decay_t<T>, int>);
}

void demo_ch16_templates() {
    println("\n=== CHAPTER 16: TEMPLATES & GENERIC PROGRAMMING ===");

    constexpr int s_int = sum_all(1, 2, 3, 4, 5);
    constexpr double s_dbl = sum_all(0.5, 1.25, 2.25);
    FixedRing<int, 8> ring;
    constexpr auto picked = nth_arg<2>(10, 20, 30, 40);

    println("  sum_all(int)={}, sum_all(double)={}, ring.extent={}, nth_arg<2>={}",
            s_int, s_dbl, ring.extent, picked);
    describe_type<const int&>();
}

// ============================================================================
// CHAPTER 17: SPECIALIZED LIBRARY FACILITIES (17.1 - 17.6)
// Beginner Notes:
//   - `tuple` holds heterogeneous values; structured bindings (`auto [a, b]`)
//     unpack them cleanly.
//   - `bitset<N>` stores fixed-size bit flags compactly with bitwise ops.
//   - `<random>` separates random number engines (`mt19937`) from distributions
//     (`uniform_int_distribution`, `normal_distribution`).
//   - `optional<T>` represents a value that might be absent; `expected<T, E>`
//     returns either a valid result `T` or an error payload `E`.
//   - `span<T>` views 1D contiguous memory; `mdspan` (C++23/26) views flat
//     memory as multi-dimensional rows/columns without copying.
// ============================================================================
expected<int, string> divide_checked(int num, int den) {
    if (den == 0) return unexpected("denominator cannot be zero");
    return num / den;
}

void demo_ch17_specialized_lib() {
    println("\n=== CHAPTER 17: SPECIALIZED LIBRARY FACILITIES ===");

    // 17.1 tuple + structured bindings
    tuple<string, int, double> metrics = {"latency_ms", 42, 99.9};
    auto [metric_name, count, p99] = metrics;
    println("  tuple: {} count={} p99={:.1f}", metric_name, count, p99);

    // 17.2 bitset
    bitset<8> flags("00001010");
    flags.set(0);
    println("  bitset={} set_bits={}", flags.to_string(), flags.count());

    // 17.3 regular expressions (<regex>)
    string log_line = "err_code=404";
    regex code_re(R"(err_code=(\d+))");
    smatch match;
    if (regex_search(log_line, match, code_re)) {
        println("  regex matched code={}", match[1].str());
    }

    // 17.4 random numbers (<random>)
    mt19937_64 engine(12345ULL);
    uniform_int_distribution<int> die(1, 20);
    println("  d20 roll={}", die(engine));

    // 17.5/17.6 optional, expected, span, mdspan
    optional<int> opt_val;
    auto ok_div = divide_checked(84, 2);
    auto bad_div = divide_checked(84, 0);
    println("  opt_or={} | ok_div={} | bad_div_err='{}'",
            opt_val.value_or(-1), ok_div.value_or(-1), bad_div.error_or("none"));

    vector<int> matrix_data = {1, 2, 3, 4, 5, 6};
    span<const int> row_span(matrix_data.data(), 3);
    println("  span first 3 sum={}", accumulate(row_span.begin(), row_span.end(), 0));

#if HAS_MDSPAN
    mdspan<const int, extents<size_t, 2, 3>> view2d(matrix_data.data());
    println("  mdspan (2x3) [1, 1]={}", view2d[1, 1]);
#else
    println("  mdspan unavailable; flat index (1*3+1)={}", matrix_data[1 * 3 + 1]);
#endif
}

// ============================================================================
// CHAPTER 18: TOOLS FOR LARGE PROGRAMS (18.1 - 18.3)
// Beginner Notes:
//   - Exceptions (`throw`, `try`, `catch`) separate normal control flow from
//     error paths; stack unwinding destroys local RAII objects automatically.
//   - Nested namespaces (`namespace a::b { ... }`) organize large codebases and
//     prevent symbol collisions.
//   - Multiple inheritance combines base classes; virtual inheritance (`virtual
//     public Base`) avoids duplicate `Base` subobjects in diamond hierarchies.
// ============================================================================
namespace app_core::diagnostics {
    class ConfigError : public runtime_error {
    public:
        explicit ConfigError(const string& msg) : runtime_error(msg) {}
    };

    void validate_port(int port) {
        if (port < 1024 || port > 65535) {
            throw ConfigError("port out of range");
        }
    }
}

struct DeviceBase {
    int id = 7;
    virtual ~DeviceBase() = default;
};

struct ReaderDev : virtual DeviceBase {};
struct WriterDev : virtual DeviceBase {};
struct DuplexDev : ReaderDev, WriterDev {};

void demo_ch18_large_programs() {
    println("\n=== CHAPTER 18: TOOLS FOR LARGE PROGRAMS ===");

    try {
        app_core::diagnostics::validate_port(8080);
        app_core::diagnostics::validate_port(80);
    } catch (const app_core::diagnostics::ConfigError& e) {
        println("  caught ConfigError: {}", e.what());
    }

    DuplexDev dev;
    println("  virtual base single id={}", dev.id);
}

// ============================================================================
// CHAPTER 19: SPECIALIZED TOOLS & TECHNIQUES (19.1 - 19.8)
// Beginner Notes:
//   - Custom memory pools / `std::pmr` (`monotonic_buffer_resource`, `pool_resource`)
//     control allocation strategies without rewriting container logic.
//   - Runtime Type Information (`typeid`, `dynamic_cast`) inspects or safely
//     downcasts polymorphic types when static types aren't enough.
//   - Pointer-to-member (`&Cls::member`, `&Cls::method`) points to a field or
//     member function of a class, bound to an instance via `.*` / `->*` or
//     `std::invoke`.
//   - Bit-fields pack small integer fields into a single underlying integer;
//     prefer `std::variant` over raw `union` and `std::bit_cast` for safe bit
//     reinterpretations.
// ============================================================================
struct PacketHeader {
    unsigned int version : 4;
    unsigned int flags   : 4;
    uint16_t payload_len;
};

struct MetricsCard {
    string name;
    int score;
    int bonus() const { return score + 10; }
};

void demo_ch19_specialized_techniques() {
    println("\n=== CHAPTER 19: SPECIALIZED TOOLS & TECHNIQUES ===");

    // 19.1 Controlling Memory Allocation (pmr)
    array<byte, 512> raw_pool{};
    pmr::monotonic_buffer_resource mono(raw_pool.data(), raw_pool.size());
    pmr::vector<int> fast_vec(&mono);
    fast_vec.push_back(11);
    fast_vec.push_back(22);

    // 19.2 RTTI (typeid & dynamic_cast)
    unique_ptr<Account> base_ptr = make_unique<SavingsAccount>("linus", 500.0, 0.05);
    if (auto* sav = dynamic_cast<SavingsAccount*>(base_ptr.get())) {
        println("  dynamic_cast succeeded for '{}', typeid='{}'",
                sav->owner(), typeid(*base_ptr).name());
    }

    // 19.3 Pointer to Member
    MetricsCard card{"alpha", 80};
    int MetricsCard::* score_ptr = &MetricsCard::score;
    int (MetricsCard::* bonus_fn)() const = &MetricsCard::bonus;
    println("  member ptr score={}, invoke bonus={}",
            card.*score_ptr, invoke(bonus_fn, card));

    // 19.4 - 19.8 Bit-fields, variant, and bit_cast
    PacketHeader hdr{2, 5, 128};
    variant<int, string> var = "hello_c26";
    uint32_t raw_u32 = 0x40490fdbu; // ~3.14159f in IEEE-754
    float pi_approx = bit_cast<float>(raw_u32);

    println("  pmr back={}, bitfield ver={} flags={}, variant='{}', bit_cast={:.5f}",
            fast_vec.back(), static_cast<unsigned>(hdr.version),
            static_cast<unsigned>(hdr.flags), get<string>(var), pi_approx);
}

int main() {
    demo_ch11_associative();
    demo_ch12_dynamic_memory();
    demo_ch13_copy_move();
    demo_ch14_overloads();
    demo_ch15_oop();
    demo_ch16_templates();
    demo_ch17_specialized_lib();
    demo_ch18_large_programs();
    demo_ch19_specialized_techniques();
    return 0;
}