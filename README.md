# cpp-primer-learning

08_io_library: io_classes.cpp
cin.clear(cin.rdstate() & ~cin.failbit & ~cin.badbit);
```[cite: 1]

### Step-by-Step Trace

Suppose before this line runs, `cin` has **both** `eofbit` and `failbit` turned on (`1`), and `badbit` is off (`0`)[cite: 1]. Using a tiny 3-bit example (`[eofbit, failbit, badbit]`):

* Current `cin.rdstate()` = `110` (`eofbit = 1`, `failbit = 1`, `badbit = 0`)[cite: 1]
* `failbit` alone = `010`
* `badbit` alone = `001`

Now evaluate each piece:

1. **`~cin.failbit`**
   * Flips `010` → **`101`** (the `failbit` slot is `0`; the other slots are `1`).

2. **`~cin.badbit`**
   * Flips `001` → **`110`** (the `badbit` slot is `0`; the other slots are `1`).

3. **`cin.rdstate() & ~cin.failbit`**
   * Bitwise AND of `110` and `101`:
     * Bit 2 (`eofbit`): `1 & 1` = `1` (kept)
     * Bit 1 (`failbit`): `1 & 0` = `0` (**cleared**)
     * Bit 0 (`badbit`): `0 & 1` = `0` (stays `0`)
   * Result so far: **`100`**.

4. **`(cin.rdstate() & ~cin.failbit) & ~cin.badbit`**
   * Bitwise AND of `100` and `110`:
     * Bit 2 (`eofbit`): `1 & 1` = `1` (kept)
     * Bit 1 (`failbit`): `0 & 1` = `0` (stays `0`)
     * Bit 0 (`badbit`): `0 & 0` = `0` (**cleared / stays `0`**)
   * Final mask: **`100`** (`eofbit` is still `1`, `failbit` is `0`, `badbit` is `0`).

5. **`cin.clear(...)`**
   * Sets `cin`'s state to **`100`**, leaving `eofbit` on while making sure `failbit` and `badbit` are off[cite: 1].

---

### What's Happening Overall
It reads the current error state, builds a filter that zeroes out `failbit` and `badbit` while keeping every other bit (`1` in the mask), applies `&` so only those two bits are forced to `0`, and passes that updated state into `clear()`[cite: 1].


------

# Chapter 9: Sequential Containers (Modern C++ / C++26)

Every subsection below covers its exact scope without repeating concepts treated elsewhere.

---

## 9.1 Overview of the Sequential Containers

Sequential containers store and traverse elements in linear order, chosen by memory layout, growth policy, and access/mutation tradeoffs:

* **`std::vector` (`<vector>`)**: Contiguous heap buffer; fast random access and amortized $O(1)$ back insertion, slow middle insert/erase, occasional reallocation.
* **`std::inplace_vector<T, N>` (`<inplace_vector>`, C++26)**: Contiguous inline storage of fixed maximum capacity `N` inside the container object itself; zero heap allocation, bounded capacity.
* **`std::deque` (`<deque>`)**: Double-ended queue of contiguous chunks; $O(1)$ push/pop at both front and back, random access, slightly higher indirection overhead than `std::vector`.
* **`std::list` (`<list>`)**: Doubly linked list; $O(1)$ splice/insert/erase anywhere with iterators/references remaining valid, no random access, per-node heap overhead.
* **`std::forward_list` (`<forward_list>`)**: Singly linked list; minimal per-node overhead, forward-only traversal, no `.size()` or `.back()`.
* **`std::array<T, N>` (`<array>`)**: Fixed-size contiguous stack/inline aggregate wrapper around a raw array `T[N]`; cannot grow or shrink.
* **`std::hive<T>` (`<hive>`, C++26)**: Multi-block storage with a skipfield over erased slots; unordered iteration over live elements, fast insertion/erasure, and pointer/reference stability across insertions and erasures of other elements, with no `operator[]`.
* **`std::string` (`<string>`)**: Specialized contiguous sequence of character types (`char`, `wchar_t`, `char8_t`, `char16_t`, `char32_t`).

---

## 9.2 Container Library Overview

### 9.2.1 Iterators

Iterators generalize pointers to traverse ranges `[begin(), end())` (half-open):

* **Category strength**: Random-access (`vector`, `inplace_vector`, `deque`, `array`), bidirectional (`list`), forward (`forward_list`, `hive`).
* **Traversal & range idioms**: Prefix `++it` over postfix `it++`; `const_iterator` via `cbegin()`/`cend()`; range-based `for` loops (`for (const auto& elem : c)`) and `<ranges>` algorithms/views; `std::span<T>` (`<span>`, C++20) for non-owning contiguous views.

### 9.2.2 Container Type Members

Standard member aliases exposed by containers for generic code:

* Element & reference types: `value_type`, `reference`, `const_reference`, `pointer`, `const_pointer`.
* Size & offset types: `size_type` (unsigned), `difference_type` (signed).
* Iterator types: `iterator`, `const_iterator` (plus `reverse_iterator` / `const_reverse_iterator` where bidirectional/random-access applies).

### 9.2.3 `begin` and `end` Members

* `c.begin()` points to the first element; `c.end()` points **one past** the last element (sentinel; dereferencing `end()` is undefined behavior).
* When `c.empty()` is true, `c.begin() == c.end()`.
* Non-member `std::begin(c)` / `std::end(c)` / `std::size(c)` / `std::empty(c)` work uniformly across containers and built-in arrays.

### 9.2.4 Defining and Initializing a Container

* Default initialization: `std::vector<int> v;` (empty; `std::array<int, 4> a;` leaves non-class elements uninitialized).
* Count initialization: `std::vector<int> v(5);` (5 value-initialized elements) or `std::vector<int> v(5, 42);` (5 copies of `42`).
* Copy & iterator-range initialization: `std::vector<int> v2(v1);` or `std::vector<int> v3(first, last);` (works across different container types with convertible element types; cannot mix `std::array` element type and size).
* List initialization `{}`: Element list for most containers, **except** when passing two integer-like arguments to `vector`/`deque`/`inplace_vector`, where `{n, val}` means two elements `n` and `val` rather than `n` copies of `val`.

### 9.2.5 Assignment and `swap`

* `c1 = c2` replaces all elements of `c1` with copies of `c2`'s elements (resizing `c1` as needed; `std::array` requires identical type and size).
* `c1 = {a, b, c}` assigns from a braced initializer list; `c.assign(count, val)` or `c.assign(first, last)` replaces contents (including cross-type ranges).
* `c1.swap(c2)` or `std::swap(c1, c2)` exchanges contents in $O(1)$ without copying elements (except `std::array`, which swaps elements linearly; pointers/iterators/references to elements remain valid for heap-backed containers, except string iterators/pointers in some implementations).

### 9.2.6 Container Size Operations

* `c.empty()` returns `true` if `c.size() == 0` (prefer `.empty()` over `.size() == 0`).
* `c.size()` returns the number of active elements (`forward_list` omits `.size()`).
* `c.max_size()` returns the theoretical upper bound on element count allowed by the container/allocator.

### 9.2.7 Relational Operators

* Equality (`==`, `!=`) and ordering (`<`, `<=`, `>`, `>=`, or `<=>` in C++20+) compare containers element-by-element lexicographically:
* Equal sizes and all equal pairs $\implies$ equal.
* First differing element at index `i` determines ordering (`c1[i] < c2[i]`).
* One container is a prefix of the other $\implies$ shorter is less.


* Requires element type `T` to support the corresponding comparison operator; unordered containers and `std::hive` do not define positional lexicographical ordering.

---

## 9.3 Sequential Container Operations

### 9.3.1 Adding Elements to a Sequential Container

* `c.push_back(x)` / `c.emplace_back(args...)`: Appends at the back (`vector`, `inplace_vector`, `deque`, `list`, `string`).
* `c.push_front(x)` / `c.emplace_front(args...)`: Prepends at the front (`deque`, `list`, `forward_list`).
* `c.insert(pos, ...)` / `c.emplace(pos, args...)`: Inserts before iterator `pos` (single value, count, iterator range, or initializer list; not supported on `forward_list`, and position is unspecified/not positional on `hive`).
* `inplace_vector` capacity-checked insertion (C++26): `try_push_back` / `try_emplace_back` / `unchecked_push_back` handle full fixed capacity without reallocating (returning `nullptr` on failure for `try_*`).
* `hive` insertion (C++26): `emplace` / `insert` places elements into erased slots or new/existing blocks without positional guarantees.

### 9.3.2 Accessing Elements

* `c.front()` and `c.back()` return references to the first and last active elements (calling on an empty container is undefined behavior; `forward_list` has only `front()`).
* Subscript `c[i]` (`vector`, `inplace_vector`, `deque`, `array`, `string`) performs unchecked indexing; `c.at(i)` performs bounds checking and throws `std::out_of_range` if out of bounds.

### 9.3.3 Erasing Elements

* `c.pop_back()` and `c.pop_front()` remove end/front elements without returning them (must be non-empty).
* `c.erase(it)` removes the element at `it` and returns an iterator to the element immediately following the erased one (`c.erase(first, last)` erases a range).
* `c.clear()` removes all elements (`size()` becomes `0`).
* Non-member uniform erasure (`<vector>`, `<deque>`, `<list>`, `<forward_list>`, `<string>`, `<hive>`): `std::erase(c, value)` and `std::erase_if(c, pred)` erase matching elements in one call instead of manual erase-remove loops.

### 9.3.4 Specialized `forward_list` Operations

Because `forward_list` has no predecessor links or `end()` decrement:

* Uses `before_begin()`, `insert_after(p, ...)`, `emplace_after(p, ...)`, `erase_after(p)`, and `erase_after(first, last)` instead of `insert`/`erase` before an iterator.
* Provides `splice_after(p, other, ...)` to move nodes from another `forward_list` without allocation/copying, plus member `remove`, `remove_if`, `reverse`, `sort`, and `merge`.

### 9.3.5 Resizing a Container

* `c.resize(n)` and `c.resize(n, val)` adjust `size()` to `n` (`vector`, `inplace_vector`, `deque`, `list`, `forward_list`, `string`):
* If `n < size()`, trailing elements are destroyed.
* If `n > size()`, new elements are value-initialized or initialized from `val` (for `inplace_vector`, `n > capacity()` throws `std::bad_alloc`).



### 9.3.6 Container Operations May Invalidate Iterators

* Modifying a container can invalidate iterators, pointers, and references to existing elements:
* **`vector` / `string**`: Reallocation invalidates all iterators, pointers, and references; inserting/erasing before `end()` invalidates iterators/pointers/references at and after the mutation point (and all if reallocated).
* **`inplace_vector`**: Never reallocates, so no heap buffer moves, but inserting/erasing shifts elements at or after the mutation point (invalidating iterators/pointers/references to shifted/erased elements).
* **`deque`**: Insert/erase in the middle invalidates all iterators, pointers, and references; push/pop at front/back invalidates iterators (and front/back pop invalidates references to popped elements), while references to other elements remain valid.
* **`list` / `forward_list**`: Iterators, pointers, and references to non-erased elements stay valid across insertions and erasures.
* **`hive`**: Iterators, pointers, and references to non-erased elements stay valid across insertions and erasures of other elements (even when blocks are added or emptied).


* Never cache `c.end()` across loop iterations that insert or erase elements.

---

## 9.4 How a `vector` Grows

* `std::vector` stores elements in a single contiguous heap allocation and allocates extra headroom (`capacity() >= size()`) so `push_back`/`emplace_back` runs in **amortized** $O(1)$ time.
* When `size() == capacity()` and a new element is added, the `vector` allocates a larger block (typically growing geometrically by a factor of ~1.5x or 2x), moves/copies existing elements to the new buffer, destroys the old elements, frees the old memory, and updates `capacity()`.
* `c.reserve(n)` requests capacity for at least `n` elements (only grows if `n > capacity()`; never shrinks); `c.capacity()` reports allocated capacity; `c.shrink_to_fit()` is a non-binding request to reduce `capacity()` to fit `size()`.

---

## 9.5 Additional `string` Operations

### 9.5.1 Other Ways to Construct `strings`

* Beyond default, copy, and repeated-char constructors, `std::string` constructs from:
* A C-string (`const char*`) up to the null terminator `'\0'`.
* A C-string plus an explicit character count `std::string(cp, n)` (reads `n` chars; may include embedded `'\0'`).
* A substring copy `std::string(s, pos, len)` starting at `pos` (up to `len` chars, or `std::string::npos` for the rest).
* An iterator range `[first, last)` or `std::string_view` (`<string_view>`).



### 9.5.2 Other Ways to Change a `string`

* Supports positional index/length overloads alongside iterator overloads:
* `s.insert(pos, ...)` and `s.erase(pos, len)` modify in place by index and count.
* `s.replace(pos, len, ...)` or `s.replace(first, last, ...)` replaces a slice with another string, substring, C-string, repeated char, or range.
* `s.substr(pos, len)` returns a new `std::string` copy of a substring (whereas `std::string_view` views a slice without allocating).



### 9.5.3 `string` Search Operations

* Search members return `size_type` index of the first match, or `std::string::npos` if not found:
* `find` / `rfind`: First / last occurrence of a substring, `string_view`, C-string, or character (starting search at optional `pos`).
* `find_first_of` / `find_first_not_of`: First character matching / not matching **any** character in the search set.
* `find_last_of` / `find_last_not_of`: Last character matching / not matching **any** character in the search set.



### 9.5.4 The `compare` Functions

* `s.compare(...)` performs lexicographical comparison (with overloads taking another `string`/`string_view`, C-string, or subrange `(pos, len, ...)`):
* Returns `< 0` if `s` is lexicographically less, `0` if equal, and `> 0` if greater.
* Standard `==`, `!=`, `<`, `<=`, `>`, `>=` / `<=>` are usually clearer for whole-string comparisons, while `compare` is handy for subrange comparisons without temporary copies.



### 9.5.5 Numeric Conversions

* `std::to_string(val)` / `std::to_wstring(val)` (and `std::format` in C++20+) convert numeric values to strings.
* Parsing strings to numbers:
* `std::stoi`, `std::stol`, `std::stoll`, `std::stoul`, `std::stoull`, `std::stof`, `std::stod`, `std::stold` convert leading digits (skipping leading whitespace; optional `pos` out-param records where parsing stopped; throws `std::invalid_argument` or `std::out_of_range`).
* `std::from_chars` / `std::to_chars` (`<charconv>`, C++17+) offer locale-independent, zero-allocation numeric conversion reporting errors via `std::errc`.



---

## 9.6 Container Adaptors

Container adaptors wrap an underlying sequence container to expose a restricted interface tailored to a specific data structure discipline (they do not support iterators):

* **`std::stack<T, Container = std::deque<T>>` (`<stack>`)**: LIFO (last-in, first-out) via `push`, `emplace`, `pop`, `top`, `empty`, `size`. Underlying container must support `back`, `push_back`, `pop_back` (`vector`, `deque`, `list`).
* **`std::queue<T, Container = std::deque<T>>` (`<queue>`)**: FIFO (first-in, first-out) via `push`, `emplace`, `pop`, `front`, `back`, `empty`, `size`. Underlying container must support `front`, `back`, `push_back`, `pop_front` (`deque`, `list`; not `vector`).
* **`std::priority_queue<T, Container = std::vector<T>, Compare = std::less<T>>` (`<queue>`)**: Heap-ordered adaptor where `top()` accesses the highest-priority element (`std::less` puts the largest element at `top()`); supports `push`, `emplace`, `pop`, `top`, `empty`, `size`. Underlying container requires random-access iterators plus `front`, `push_back`, `pop_back` (`vector`, `deque`).