# C++ Software Engineer Fast Review Guide

**Audience:** Developer with prior professional coding experience who needs a fast C++ refresh before joining a C++ codebase.  
**Goal:** Restart syntax, memory model, object-oriented design, STL, testing, debugging, and project workflow in 4 days.

---

## 0. How to Use This File

Do not read this like a book. Use it as a launch checklist:

1. Skim Sections 1–8 quickly.
2. Code small examples immediately.
3. Spend most time on:
   - References, pointers, ownership
   - Classes, constructors, destructors
   - STL containers and algorithms
   - Testing with GoogleTest
   - CMake workflow
   - Debugging with GDB/lldb
4. Build the 4-day mini project at the end.

---

# Part 1 — C++ Mental Model

## C++ Is Not Just “C with Classes”

C++ gives you:

- Low-level control like C
- Strong type system
- Object-oriented programming
- Generic programming with templates
- Standard library containers and algorithms
- Manual and automatic resource management
- High-performance memory control

The core C++ mindset:

> Own resources clearly, avoid unnecessary copies, use types to express intent, and let RAII clean up safely.

---

## Important Terms

| Term | Meaning |
|---|---|
| Object | A value stored in memory |
| Variable | A named object |
| Type | Defines what operations are allowed |
| Scope | Region where a name is visible |
| Lifetime | How long an object exists |
| Stack | Automatic storage, usually fast |
| Heap | Dynamic storage, manually or smart-pointer managed |
| RAII | Resource Acquisition Is Initialization |
| Undefined Behavior | Code compiles but behavior is not guaranteed |

---

# Part 2 — Basic Syntax Refresh

## Minimal Program

```cpp
#include <iostream>

int main() {
    std::cout << "Hello C++\n";
    return 0;
}
```

## Variables

```cpp
int count = 10;
double price = 99.5;
char grade = 'A';
bool isActive = true;
std::string name = "Will";
```

Use `auto` when the type is obvious:

```cpp
auto x = 10;              // int
auto y = 3.14;            // double
auto name = std::string{"Will"};
```

Avoid abusing `auto` when clarity suffers.

---

## Constants

```cpp
const int maxUsers = 100;
constexpr double pi = 3.1415926;
```

Use:

- `const` for runtime constants
- `constexpr` for compile-time constants

---

## Conditionals

```cpp
if (score >= 90) {
    std::cout << "A\n";
} else if (score >= 80) {
    std::cout << "B\n";
} else {
    std::cout << "C\n";
}
```

## Switch

```cpp
switch (status) {
    case 0:
        std::cout << "OK\n";
        break;
    case 1:
        std::cout << "Warning\n";
        break;
    default:
        std::cout << "Unknown\n";
}
```

---

## Loops

```cpp
for (int i = 0; i < 10; ++i) {
    std::cout << i << "\n";
}
```

Range-based loop:

```cpp
std::vector<int> values{1, 2, 3};

for (int value : values) {
    std::cout << value << "\n";
}
```

Prefer range-based loops when you do not need the index.

---

# Part 3 — Functions

## Basic Function

```cpp
int add(int a, int b) {
    return a + b;
}
```

## Function Declaration vs Definition

Header file:

```cpp
// math_utils.h
#pragma once

int add(int a, int b);
```

Source file:

```cpp
// math_utils.cpp
#include "math_utils.h"

int add(int a, int b) {
    return a + b;
}
```

---

## Passing Arguments

### Pass by Value

Copies the argument.

```cpp
void printNumber(int x) {
    std::cout << x << "\n";
}
```

Good for small cheap types: `int`, `double`, `bool`, small enums.

---

### Pass by Reference

Allows modification.

```cpp
void increment(int& x) {
    ++x;
}
```

---

### Pass by Const Reference

Avoids copying and prevents modification.

```cpp
void printName(const std::string& name) {
    std::cout << name << "\n";
}
```

Use this for large objects.

---

### Pass by Pointer

Allows null and explicit address usage.

```cpp
void printValue(const int* ptr) {
    if (ptr != nullptr) {
        std::cout << *ptr << "\n";
    }
}
```

Use pointers when null is meaningful.

---

## Return Types

```cpp
std::string getName() {
    return "Will";
}
```

Modern C++ handles many return optimizations well. Returning by value is often fine.

---

# Part 4 — References and Pointers

This is one of the most important C++ areas.

## Reference

A reference is an alias.

```cpp
int x = 10;
int& ref = x;

ref = 20;
// x is now 20
```

Rules:

- Must be initialized
- Cannot be reseated
- Usually safer than raw pointers

---

## Pointer

A pointer stores an address.

```cpp
int x = 10;
int* ptr = &x;

std::cout << *ptr << "\n"; // dereference
```

Pointer can be null:

```cpp
int* ptr = nullptr;
```

Always check before dereferencing if null is possible.

---

## Reference vs Pointer

| Use | Prefer |
|---|---|
| Object must exist | Reference |
| Object may not exist | Pointer |
| Need reseating | Pointer |
| Function should modify object | Reference |
| Optional dependency | Pointer or `std::optional` |

---

## Common Pointer Mistakes

```cpp
int* p;       // uninitialized pointer, dangerous
*p = 10;      // undefined behavior
```

Correct:

```cpp
int x = 0;
int* p = &x;
*p = 10;
```

---

# Part 5 — Memory and Ownership

## Stack Allocation

```cpp
int x = 10;
std::string name = "Will";
```

Automatically destroyed when leaving scope.

---

## Heap Allocation

Old style:

```cpp
int* p = new int(10);
delete p;
```

Avoid this in modern C++ unless necessary.

---

## Smart Pointers

### `std::unique_ptr`

Single owner.

```cpp
#include <memory>

auto p = std::make_unique<int>(10);
```

Ownership can move:

```cpp
std::unique_ptr<int> a = std::make_unique<int>(5);
std::unique_ptr<int> b = std::move(a);

// a is now empty
```

Use `unique_ptr` by default for owning heap objects.

---

### `std::shared_ptr`

Shared ownership.

```cpp
auto p1 = std::make_shared<int>(10);
auto p2 = p1;
```

Object is destroyed when last shared owner disappears.

Use only when shared ownership is truly needed.

---

### `std::weak_ptr`

Non-owning observer for `shared_ptr`.

```cpp
std::weak_ptr<int> weak = p1;
```

Useful to break circular references.

---

## Ownership Rules

Ask this for every pointer-like object:

1. Who owns this?
2. Who deletes this?
3. Can it be null?
4. Can it outlive the object it points to?
5. Is shared ownership really needed?

---

# Part 6 — RAII

RAII means resource cleanup happens automatically when an object goes out of scope.

Example:

```cpp
#include <fstream>

void writeFile() {
    std::ofstream file("output.txt");
    file << "Hello\n";
} // file automatically closes here
```

RAII avoids:

- Memory leaks
- File handle leaks
- Mutex unlock bugs
- Exception cleanup bugs

---

## Manual Resource Management Is Risky

Bad:

```cpp
mutex.lock();
doWork();
mutex.unlock();
```

If `doWork()` throws, the mutex stays locked.

Better:

```cpp
std::lock_guard<std::mutex> lock(mutex);
doWork();
```

---

# Part 7 — Classes and Object-Oriented C++

## Basic Class

```cpp
class Battery {
public:
    Battery(double capacityKWh) : capacityKWh_(capacityKWh) {}

    double capacity() const {
        return capacityKWh_;
    }

private:
    double capacityKWh_;
};
```

Use trailing underscore for private members if your team style allows it.

---

## Constructor Initialization List

Prefer this:

```cpp
Battery(double capacityKWh) : capacityKWh_(capacityKWh) {}
```

Over this:

```cpp
Battery(double capacityKWh) {
    capacityKWh_ = capacityKWh;
}
```

The initialization list constructs directly.

---

## `const` Member Function

```cpp
double capacity() const {
    return capacityKWh_;
}
```

Means this function does not modify the object.

Use `const` aggressively for read-only methods.

---

## Encapsulation

Bad:

```cpp
class Battery {
public:
    double capacityKWh;
};
```

Better:

```cpp
class Battery {
public:
    explicit Battery(double capacityKWh) : capacityKWh_(capacityKWh) {}

    double capacity() const { return capacityKWh_; }

private:
    double capacityKWh_;
};
```

---

## `explicit`

Prevents unintended implicit conversion.

```cpp
class UserId {
public:
    explicit UserId(int value) : value_(value) {}

private:
    int value_;
};
```

Without `explicit`, this could happen accidentally:

```cpp
void loadUser(UserId id);

loadUser(123); // maybe unwanted
```

---

# Part 8 — Constructors, Destructors, Copy, Move

## Rule of Zero

Best case: do not manually define destructor, copy constructor, move constructor, or assignment operators. Let standard library members manage resources.

```cpp
class Report {
private:
    std::string title_;
    std::vector<int> values_;
};
```

---

## Rule of Three

If you manually define one of these, you may need all three:

1. Destructor
2. Copy constructor
3. Copy assignment operator

This usually means you are managing raw resources.

---

## Rule of Five

Modern C++ adds:

4. Move constructor
5. Move assignment operator

---

## Copy Constructor

```cpp
class Person {
public:
    Person(const Person& other) = default;
};
```

## Move Constructor

```cpp
class Buffer {
public:
    Buffer(Buffer&& other) noexcept = default;
};
```

Use move when transferring ownership of resources.

---

## Disable Copy

```cpp
class Connection {
public:
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
};
```

Useful for unique resources.

---

# Part 9 — STL Containers

## `std::vector`

Dynamic array. Most commonly used container.

```cpp
std::vector<int> values{1, 2, 3};

values.push_back(4);

for (int value : values) {
    std::cout << value << "\n";
}
```

Use when:

- You need ordered elements
- Fast iteration matters
- Append is common

---

## `std::array`

Fixed-size array.

```cpp
std::array<int, 3> nums{1, 2, 3};
```

---

## `std::map`

Sorted key-value structure.

```cpp
std::map<std::string, int> scores;
scores["Alice"] = 90;
```

Lookup: `O(log n)`.

---

## `std::unordered_map`

Hash map.

```cpp
std::unordered_map<std::string, int> scores;
scores["Alice"] = 90;
```

Average lookup: `O(1)`.

---

## `std::set`

Unique sorted values.

```cpp
std::set<int> ids{1, 2, 3};
```

---

## `std::queue`

FIFO.

```cpp
std::queue<int> q;
q.push(1);
q.push(2);
q.pop();
```

---

## `std::stack`

LIFO.

```cpp
std::stack<int> s;
s.push(1);
s.push(2);
s.pop();
```

---

## Container Selection

| Need | Container |
|---|---|
| Dynamic list | `std::vector` |
| Fixed size | `std::array` |
| Fast key lookup | `std::unordered_map` |
| Ordered key lookup | `std::map` |
| Unique sorted values | `std::set` |
| FIFO | `std::queue` |
| LIFO | `std::stack` |

Default to `std::vector` unless you have a reason not to.

---

# Part 10 — STL Algorithms

Prefer algorithms over manual loops when clear.

```cpp
#include <algorithm>
#include <vector>
```

## Find

```cpp
auto it = std::find(values.begin(), values.end(), 10);

if (it != values.end()) {
    std::cout << "Found\n";
}
```

## Count

```cpp
auto count = std::count(values.begin(), values.end(), 5);
```

## Sort

```cpp
std::sort(values.begin(), values.end());
```

Custom sort:

```cpp
std::sort(users.begin(), users.end(),
    [](const User& a, const User& b) {
        return a.age < b.age;
    });
```

## Transform

```cpp
std::vector<int> doubled;

std::transform(values.begin(), values.end(), std::back_inserter(doubled),
    [](int x) {
        return x * 2;
    });
```

## Accumulate

```cpp
#include <numeric>

int sum = std::accumulate(values.begin(), values.end(), 0);
```

---

# Part 11 — Lambdas

Lambda = inline function object.

```cpp
auto square = [](int x) {
    return x * x;
};

std::cout << square(5);
```

With capture:

```cpp
int factor = 10;

auto multiply = [factor](int x) {
    return x * factor;
};
```

Capture by reference:

```cpp
int total = 0;

auto addToTotal = [&total](int x) {
    total += x;
};
```

Be careful with reference captures if lambda outlives the referenced variable.

---

# Part 12 — Strings

```cpp
std::string name = "Will";

name += " Nguyen";

std::cout << name.size() << "\n";
```

Check substring:

```cpp
if (name.find("Will") != std::string::npos) {
    std::cout << "Found\n";
}
```

Convert:

```cpp
int x = std::stoi("123");
double y = std::stod("3.14");
std::string s = std::to_string(100);
```

---

# Part 13 — Enums

Prefer `enum class`.

```cpp
enum class Status {
    Ok,
    Warning,
    Error
};

Status status = Status::Ok;
```

Why?

- Strongly typed
- Avoids name collisions
- Safer than plain enum

---

# Part 14 — Struct vs Class

In C++:

- `struct` members default to public
- `class` members default to private

Use `struct` for simple data carriers:

```cpp
struct Point {
    double x;
    double y;
};
```

Use `class` when behavior and invariants matter.

---

# Part 15 — Templates

Templates allow generic code.

```cpp
template <typename T>
T maxValue(T a, T b) {
    return a > b ? a : b;
}
```

Usage:

```cpp
auto x = maxValue(3, 5);
auto y = maxValue(2.5, 9.1);
```

---

## Template Class

```cpp
template <typename T>
class Box {
public:
    explicit Box(T value) : value_(value) {}

    T value() const {
        return value_;
    }

private:
    T value_;
};
```

---

# Part 16 — Exceptions

```cpp
#include <stdexcept>

double divide(double a, double b) {
    if (b == 0.0) {
        throw std::invalid_argument("Division by zero");
    }

    return a / b;
}
```

Catch:

```cpp
try {
    auto result = divide(10, 0);
} catch (const std::exception& ex) {
    std::cerr << ex.what() << "\n";
}
```

Use exceptions for exceptional failures, not normal control flow.

---

# Part 17 — Error Handling Choices

| Situation | Good Option |
|---|---|
| Invalid programmer usage | `assert` |
| Recoverable runtime error | Return error object / `std::optional` / `std::expected` if available |
| Exceptional failure | Throw exception |
| Optional value | `std::optional<T>` |
| Status-based result | Enum or result type |

Example with `std::optional`:

```cpp
#include <optional>

std::optional<int> findUserId(const std::string& name) {
    if (name == "Will") {
        return 1;
    }

    return std::nullopt;
}
```

Usage:

```cpp
auto id = findUserId("Will");

if (id.has_value()) {
    std::cout << *id << "\n";
}
```

---

# Part 18 — Header Files and Source Files

Common structure:

```text
project/
  include/
    battery.h
  src/
    battery.cpp
    main.cpp
  tests/
    battery_test.cpp
  CMakeLists.txt
```

Header:

```cpp
#pragma once

class Battery {
public:
    explicit Battery(double capacityKWh);
    double capacity() const;

private:
    double capacityKWh_;
};
```

Source:

```cpp
#include "battery.h"

Battery::Battery(double capacityKWh)
    : capacityKWh_(capacityKWh) {}

double Battery::capacity() const {
    return capacityKWh_;
}
```

---

# Part 19 — Namespaces

```cpp
namespace energy {

class Battery {
};

}
```

Usage:

```cpp
energy::Battery battery;
```

Avoid putting `using namespace std;` in headers.

---

# Part 20 — Build System with CMake

## Minimal CMake

```cmake
cmake_minimum_required(VERSION 3.20)

project(cpp_review LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    src/main.cpp
)
```

Build:

```bash
cmake -S . -B build
cmake --build build
./build/app
```

---

## Library + Executable

```cmake
add_library(core
    src/battery.cpp
)

target_include_directories(core PUBLIC include)

add_executable(app
    src/main.cpp
)

target_link_libraries(app PRIVATE core)
```

---

# Part 21 — GoogleTest Basics

## Test Example

```cpp
#include <gtest/gtest.h>
#include "battery.h"

TEST(BatteryTest, StoresCapacity) {
    Battery battery(100.0);

    EXPECT_DOUBLE_EQ(battery.capacity(), 100.0);
}
```

Common macros:

| Macro | Meaning |
|---|---|
| `EXPECT_EQ(a, b)` | Continue even if fail |
| `ASSERT_EQ(a, b)` | Stop current test if fail |
| `EXPECT_TRUE(x)` | Expect true |
| `EXPECT_FALSE(x)` | Expect false |
| `EXPECT_NEAR(a, b, tolerance)` | Floating point comparison |
| `EXPECT_THROW(expr, exception)` | Expect exception |

---

## Testing Rule

Good tests check behavior, not implementation.

Bad:

```cpp
// Testing internal private field directly
```

Good:

```cpp
// Testing public behavior
EXPECT_EQ(controller.dispatchPower(), expectedPower);
```

---

# Part 22 — Debugging

## Compile with Debug Info

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

## GDB Commands

```bash
gdb ./build/app
```

Inside GDB:

```text
break main
run
next
step
print variableName
backtrace
continue
quit
```

## LLDB Commands

```bash
lldb ./build/app
```

Inside LLDB:

```text
breakpoint set --name main
run
next
step
print variableName
bt
continue
quit
```

---

# Part 23 — Const Correctness

## Const Variable

```cpp
const int x = 10;
```

## Const Reference

```cpp
void print(const std::string& name);
```

## Const Member Function

```cpp
class User {
public:
    std::string name() const {
        return name_;
    }

private:
    std::string name_;
};
```

## Pointer Const Cases

```cpp
const int* p1;        // pointer to const int
int* const p2 = &x;   // const pointer to int
const int* const p3 = &x; // const pointer to const int
```

Simple practical rule:

- Put `const` wherever the code should not modify something.
- It protects you and makes APIs clearer.

---

# Part 24 — Move Semantics

Move avoids expensive copies.

```cpp
std::string a = "large data";
std::string b = std::move(a);
```

After moving, `a` is valid but unspecified.

Use move when:

- Transferring ownership
- Returning heavy temporary objects
- Working with `unique_ptr`

Do not use moved-from objects except to assign or destroy them.

---

# Part 25 — Performance Basics

## Avoid Unnecessary Copies

Bad:

```cpp
void process(std::vector<int> values);
```

This copies the vector.

Better:

```cpp
void process(const std::vector<int>& values);
```

## Reserve Vector Capacity

```cpp
std::vector<int> values;
values.reserve(1000);
```

Prevents repeated reallocations.

---

## Prefer Contiguous Data

`std::vector` is usually cache-friendly.

---

## Avoid Premature Optimization

First:

1. Correctness
2. Readability
3. Tests
4. Profiling
5. Optimization

---

# Part 26 — Concurrency Basics

## Thread

```cpp
#include <thread>

void work() {
    std::cout << "Working\n";
}

std::thread t(work);
t.join();
```

## Mutex

```cpp
#include <mutex>

std::mutex m;

void safeWork() {
    std::lock_guard<std::mutex> lock(m);
    // protected work
}
```

## Atomic

```cpp
#include <atomic>

std::atomic<int> counter{0};
counter++;
```

Use atomics for simple shared counters/flags. Use mutexes for compound operations.

---

# Part 27 — Common C++ Code Review Issues

Watch for:

- Raw owning pointers
- Missing virtual destructor in base class
- Unnecessary copies
- Non-const methods that should be const
- `using namespace std;` in headers
- Large functions with unclear ownership
- No tests for edge cases
- Magic numbers
- Silent integer narrowing
- Unchecked null pointers
- Race conditions
- Inconsistent formatting
- Business logic hidden inside UI or IO code

---

# Part 28 — Common Interview / Onboarding Questions

## What is RAII?

RAII ties resource lifetime to object lifetime. When the object goes out of scope, its destructor releases the resource.

Example: `std::lock_guard` automatically unlocks a mutex.

---

## Difference between Pointer and Reference?

A reference must refer to an existing object and cannot be reseated. A pointer can be null and can point to different objects.

---

## Difference between `unique_ptr` and `shared_ptr`?

`unique_ptr` has single ownership. `shared_ptr` has shared ownership with reference counting.

Use `unique_ptr` by default.

---

## What is Undefined Behavior?

Code that has no guaranteed behavior according to the C++ standard. It may seem to work, crash, or behave differently across compilers.

Example:

```cpp
int* p = nullptr;
*p = 5; // undefined behavior
```

---

## Why Use `const`?

It makes intent clear and prevents accidental modification.

---

## What is Move Semantics?

A way to transfer resources from one object to another instead of copying them.

---

## Why Prefer `std::vector`?

It is dynamic, cache-friendly, simple, and efficient for most sequential data use cases.

---

# Part 29 — Practical Style Guide

## Naming

Common style:

```cpp
class BatteryController;
void calculatePower();
int maxRetries;
double currentVoltage;
```

Private members:

```cpp
double capacityKWh_;
```

Constants:

```cpp
constexpr double MaxVoltage = 1000.0;
```

Follow your team’s existing style above all.

---

## Function Design

A good function:

- Does one thing
- Has a clear name
- Has few parameters
- Avoids hidden side effects
- Is easy to test

Bad:

```cpp
void process();
```

Better:

```cpp
DispatchResult calculateDispatchPlan(const BatteryState& state, const DemandProfile& demand);
```

---

## Class Design

A good class:

- Owns a clear responsibility
- Protects its invariants
- Has minimal public API
- Is testable
- Does not know too much about unrelated systems

---

# Part 30 — C++ Mini Project: Battery Dispatch Simulator

This project is designed for a software engineering role using C++ and tests.

## Project Goal

Build a command-line battery energy storage dispatch simulator.

The program should:

1. Load a simple demand profile.
2. Model battery state of charge.
3. Decide charge/discharge behavior.
4. Print dispatch results.
5. Include unit tests.

---

## Concepts Practiced

- Classes
- Structs
- Vectors
- Algorithms
- File parsing
- Error handling
- Smart ownership if needed
- CMake
- GoogleTest
- Debugging
- Clean separation between logic and IO

---

## Suggested Structure

```text
battery_dispatch_sim/
  CMakeLists.txt
  include/
    battery.h
    demand_profile.h
    dispatcher.h
  src/
    battery.cpp
    demand_profile.cpp
    dispatcher.cpp
    main.cpp
  tests/
    battery_test.cpp
    dispatcher_test.cpp
  data/
    demand.csv
  README.md
```

---

## Example CSV

```csv
hour,demand_kw,price
0,120,30
1,100,25
2,90,20
3,80,18
4,150,60
5,200,90
```

---

## Core Domain Objects

### BatteryState

```cpp
struct BatteryState {
    double capacityKWh;
    double stateOfChargeKWh;
    double maxChargeKW;
    double maxDischargeKW;
    double efficiency;
};
```

### DispatchDecision

```cpp
enum class DispatchAction {
    Charge,
    Discharge,
    Idle
};

struct DispatchDecision {
    DispatchAction action;
    double powerKW;
};
```

---

## Business Rule Example

Simple rule:

- If price is low, charge.
- If price is high, discharge.
- Otherwise, idle.
- Never exceed battery capacity.
- Never go below zero state of charge.
- Respect max charge/discharge rate.

---

# 4-Day Review Path

## Day 1 — Syntax, Ownership, and Classes

### Goal

Reactivate C++ syntax and understand object lifetime.

### Review

- Variables
- Functions
- References
- Pointers
- `const`
- Classes
- Constructors
- RAII
- `unique_ptr` vs `shared_ptr`

### Coding Task

Create:

- `Battery` class
- Constructor validation
- `charge(double kw, double hours)`
- `discharge(double kw, double hours)`
- `stateOfCharge() const`
- `capacity() const`

### Tests

Write tests for:

- Initial state
- Charging increases state of charge
- Charging cannot exceed capacity
- Discharging decreases state of charge
- Discharging cannot go below zero
- Invalid constructor values throw exception

### End-of-Day Check

You should be comfortable reading and writing:

```cpp
class Battery {
public:
    explicit Battery(double capacityKWh);
    void charge(double powerKW, double hours);
    void discharge(double powerKW, double hours);
    double stateOfCharge() const;

private:
    double capacityKWh_;
    double stateOfChargeKWh_;
};
```

---

## Day 2 — STL, Algorithms, and File Parsing

### Goal

Become productive with containers and standard algorithms.

### Review

- `std::vector`
- `std::string`
- `std::optional`
- `std::map`
- `std::unordered_map`
- `std::sort`
- `std::find`
- `std::accumulate`
- Lambdas

### Coding Task

Create:

- `DemandRecord`
- `DemandProfile`
- CSV loader
- Validation logic

Example:

```cpp
struct DemandRecord {
    int hour;
    double demandKW;
    double price;
};
```

### Tests

Write tests for:

- Loading valid CSV
- Rejecting missing fields
- Rejecting negative demand
- Finding peak price
- Calculating average demand

### End-of-Day Check

You should be able to write:

```cpp
auto maxIt = std::max_element(records.begin(), records.end(),
    [](const DemandRecord& a, const DemandRecord& b) {
        return a.price < b.price;
    });
```

---

## Day 3 — Dispatcher Logic and Unit Testing

### Goal

Practice business logic and test-driven development.

### Review

- Enums
- Structs
- Class collaboration
- GoogleTest
- Test fixtures
- Edge cases

### Coding Task

Create `Dispatcher`:

```cpp
class Dispatcher {
public:
    DispatchDecision decide(const Battery& battery, const DemandRecord& record) const;
};
```

Rules:

- Price < 30: charge
- Price > 70: discharge
- Otherwise: idle
- Do not charge if battery is full
- Do not discharge if battery is empty

### Tests

Write tests for:

- Low price charges
- High price discharges
- Medium price idles
- Full battery does not charge
- Empty battery does not discharge
- Power limit is respected

### End-of-Day Check

You should have confidence writing and testing domain logic without relying on UI, files, or external systems.

---

## Day 4 — Integration, Debugging, and Refactoring

### Goal

Make the project feel like real production code.

### Review

- CMake
- Debug builds
- Logging
- Error handling
- Refactoring
- Code review checklist

### Coding Task

Integrate:

- Load `data/demand.csv`
- Create battery
- Loop through records
- Ask dispatcher for decision
- Apply decision to battery
- Print result table

Example output:

```text
Hour | Price | Action    | Power KW | SOC KWh
0    | 30    | Idle      | 0        | 50
1    | 25    | Charge    | 20       | 70
2    | 20    | Charge    | 20       | 90
3    | 18    | Charge    | 10       | 100
4    | 60    | Idle      | 0        | 100
5    | 90    | Discharge | 20       | 80
```

### Final Refactor Checklist

- Are public APIs small?
- Are ownership rules clear?
- Are functions const-correct?
- Are edge cases tested?
- Are magic numbers named?
- Can core logic be tested without files?
- Is file IO separate from business logic?
- Does CMake build app and tests cleanly?

---

# Suggested 4-Day Daily Schedule

## Day 1

| Time | Task |
|---|---|
| 1 hour | Review syntax, references, pointers |
| 1 hour | Review classes, constructors, RAII |
| 2 hours | Implement Battery |
| 1 hour | Write Battery tests |

## Day 2

| Time | Task |
|---|---|
| 1 hour | Review STL containers |
| 1 hour | Review algorithms/lambdas |
| 2 hours | Implement CSV loader |
| 1 hour | Write tests |

## Day 3

| Time | Task |
|---|---|
| 1 hour | Review enums, structs, class design |
| 2 hours | Implement Dispatcher |
| 1 hour | Write edge-case tests |
| 1 hour | Refactor APIs |

## Day 4

| Time | Task |
|---|---|
| 1 hour | Review CMake/debugging |
| 2 hours | Integrate full CLI app |
| 1 hour | Run/debug tests |
| 1 hour | Clean up and document |

---

# High-Impact Review Exercises

## Exercise 1 — Fix Ownership

Bad:

```cpp
Battery* battery = new Battery(100);
battery->charge(20, 1);
// forgot delete
```

Better:

```cpp
auto battery = std::make_unique<Battery>(100);
battery->charge(20, 1);
```

Or if heap allocation is unnecessary:

```cpp
Battery battery(100);
battery.charge(20, 1);
```

---

## Exercise 2 — Make Function Const-Correct

Before:

```cpp
double getCapacity() {
    return capacityKWh_;
}
```

After:

```cpp
double getCapacity() const {
    return capacityKWh_;
}
```

---

## Exercise 3 — Avoid Copy

Before:

```cpp
void printRecords(std::vector<DemandRecord> records);
```

After:

```cpp
void printRecords(const std::vector<DemandRecord>& records);
```

---

## Exercise 4 — Use Algorithm

Before:

```cpp
double total = 0;
for (const auto& record : records) {
    total += record.demandKW;
}
```

After:

```cpp
double total = std::accumulate(records.begin(), records.end(), 0.0,
    [](double sum, const DemandRecord& record) {
        return sum + record.demandKW;
    });
```

---

# Essential C++ Checklist Before First Week

You are ready when you can explain and use:

- [ ] Reference vs pointer
- [ ] Stack vs heap
- [ ] RAII
- [ ] `const` correctness
- [ ] Constructors and initialization lists
- [ ] Destructor basics
- [ ] Rule of Zero / Three / Five
- [ ] `unique_ptr`
- [ ] `shared_ptr`
- [ ] `std::vector`
- [ ] `std::map`
- [ ] `std::unordered_map`
- [ ] Lambdas
- [ ] STL algorithms
- [ ] Exceptions
- [ ] `std::optional`
- [ ] Header/source split
- [ ] Namespaces
- [ ] CMake
- [ ] GoogleTest
- [ ] Debugging with GDB/lldb
- [ ] Reading compiler errors
- [ ] Writing small testable classes

---

# Common Mistakes to Avoid

## Mistake 1 — Thinking Everything Needs `new`

Most objects should be stack objects.

```cpp
Battery battery(100);
```

not:

```cpp
Battery* battery = new Battery(100);
```

---

## Mistake 2 — Overusing `shared_ptr`

Use `shared_ptr` only when ownership is truly shared.

Default:

```cpp
std::unique_ptr<T>
```

or plain object/reference.

---

## Mistake 3 — Ignoring `const`

If a function should not modify state, mark it `const`.

---

## Mistake 4 — Mixing IO and Business Logic

Bad:

```cpp
void dispatch() {
    readFile();
    calculate();
    print();
}
```

Better:

```cpp
auto records = loadDemandProfile(path);
auto results = dispatcher.run(records);
printResults(results);
```

---

## Mistake 5 — Testing Only Happy Path

Always test:

- Empty input
- Invalid input
- Boundary values
- Max/min values
- Null/optional cases
- Floating point tolerance
- Error paths

---

# Final Advice

Your fastest path is not to memorize C++.

Your fastest path is to build one small tested project that forces you to touch:

- Classes
- Ownership
- STL
- CMake
- GoogleTest
- Debugging
- Refactoring

After 4 days, you do not need to be a C++ expert. You need to be fluent enough to read the team’s code, make small changes safely, and ask sharper questions during onboarding.
