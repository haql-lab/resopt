# resopt — Reservoir Optimization Library

**resopt** is a C++20 library for reservoir well placement and rate allocation optimization. It provides multiple optimization algorithms (particle swarm, genetic algorithm, gradient-based) with reservoir-specific objective functions (NPV, recovery factor) and constraints (well spacing, BHP limits). Designed to integrate with haql for physics-based forward modeling.

---

## Features

- **Well Placement Optimization** — Optimize injector and producer positions in 2D/3D domains using PSO or GA
- **Rate Allocation Optimization** — Optimize injection/production rates with voidage replacement constraints
- **BHP Control Optimization** — Optimize bottom-hole pressure targets
- **Objective Functions** — Net present value (NPV), recovery factor
- **Constraint Handling** — Well spacing, BHP limits, field-level constraints
- **Multiple Optimizers** — PSO (swarm = 50), Genetic Algorithm (population = 100), Gradient-based

---

## Build

Packaged on PyPI as **haql-resopt** (`pip install haql-resopt`, builds from source with CMake and a C++20 compiler).


```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

### Integration with haql

resopt optionally links against `libhaql_core.a` for physics-based forward modeling. Set `HAQL_DIR` in CMake or place the haql source/build tree adjacent to resopt (expects `${HAQL_DIR}/build/src/libhaql_core.a` and `${HAQL_DIR}/include`).

```bash
cmake .. -DCMAKE_BUILD_TYPE=Release -DHAQL_DIR=../haql
```

---

## Usage

### Well Placement Optimization (C++)

```cpp
#include "resopt/resopt.h"

// Define well candidates
resopt::WellCandidate injector{{0.05, 0.05}, resopt::WellType::INJECTOR, 10000.0};
resopt::WellCandidate producer{{0.95, 0.95}, resopt::WellType::PRODUCER, 20000.0};

// Create problem
resopt::NPVWellPlacement problem({injector, producer}, /*reservoir model*/);

// Optimize with PSO
resopt::PSO pso(50, 0.7, 1.5, 1.5);
auto result = pso.optimize(problem, 100);
```

### Rate Allocation Optimization

```cpp
resopt::NPVRateAllocation problem(/*reservoir model*/, oil_price, injection_cost, discount_rate);
resopt::GeneticAlgorithm ga(100, 0.1, 0.8);
auto result = ga.optimize(problem, 200);
```

### Examples

| Example | Description |
|---------|-------------|
| `examples/minimal_example.cpp` | Rastrigin 2D function optimization with PSO |
| `examples/optimize_well_placement.cpp` | Injector + producer placement optimization, PSO vs GA comparison |
| `examples/optimize_rate_allocation.cpp` | Rate optimization with voidage replacement |

---

## Architecture

```
include/resopt/
  resopt.h                    Umbrella header
  core/types.h                Real, Index, Bounds, WellCandidate, OptimizationResult
  core/problem.h              OptimizationProblem base class
  core/constraint.h           Constraint types (well spacing, BHP)
  objective/npv.h             NPV objective (well placement, rate allocation)
  objective/recovery.h        Recovery factor objective
  optimizer/pso.h             Particle swarm optimizer
  optimizer/ga.h              Genetic algorithm optimizer
  optimizer/gradient.h        Gradient-based optimizer
```

### Optimization Problem Types

| Type | Description |
|------|-------------|
| WELL_PLACEMENT | Optimize (x, y) positions of wells |
| RATE_ALLOCATION | Optimize injection/production rates |
| BHP_CONTROL | Optimize bottom-hole pressure targets |
| MIXED | Combined well placement + rate optimization |

### Default Parameters (NPV)

| Parameter | Value |
|-----------|-------|
| Oil price | $75/bbl |
| Injection cost | $5/bbl |
| Water treatment | $3/bbl |
| Discount rate | 10% |

---

## Dependencies

- C++20 compatible compiler
- CMake >= 3.20
- Optional: haql core library for physics-based forward modeling

---

## License

MIT. See [LICENSE](LICENSE).