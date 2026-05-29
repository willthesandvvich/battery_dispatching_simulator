# C++ 4-Day Project Path

**Purpose:** Restart C++ syntax, logic, testing, CMake workflow, and debugging through one practical mini project.

This file is separated from the C++ language review guide. Use it as your hands-on practice plan.

---

# C++ 4-Day Review Project — Battery Dispatch Simulator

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
