#ifndef RESOPT_CORE_TYPES_H
#define RESOPT_CORE_TYPES_H

#include <cstddef>
#include <vector>
#include <string>
#include <ostream>

namespace resopt {

using Real = double;
using Index = std::size_t;

struct Bounds {
  Real lower;
  Real upper;
};

struct OptimizationResult {
  std::vector<Real> best_position;
  Real best_value;
  std::vector<Real> history;       // best value per iteration
  std::vector<std::vector<Real>> population_history; // all candidates per iteration
  Index iterations;
  bool converged;
  Real wall_time_s;

  void print(std::ostream& os) const;
};

struct WellCandidate {
  std::string label;
  Real x;        // fraction [0,1]
  Real y;        // fraction [0,1]
  Real rate;     // stb/day or scf/day (positive = injector, negative = producer)
  Real bhp_min;  // minimum BHP for producers (psia)
  Real bhp_max;  // maximum BHP for injectors (psia)
};

struct FieldConstraints {
  Real min_well_spacing{0.1};     // fraction of domain
  Real max_total_injection{1e10};
  Real max_total_production{1e10};
  Real x_min{0.0}, x_max{1.0};
  Real y_min{0.0}, y_max{1.0};
};

} // namespace resopt

#endif
