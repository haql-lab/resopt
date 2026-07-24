#ifndef RESOPT_OPTIMIZER_PSO_H
#define RESOPT_OPTIMIZER_PSO_H

#include <resopt/core/types.h>
#include <resopt/core/problem.h>
#include <random>

namespace resopt {

struct PSOParams {
  Index swarm_size{50};
  Real inertia{0.7};
  Real cognitive_weight{1.5};
  Real social_weight{1.5};
  Real max_velocity{0.2};
  Index max_iterations{200};
  Real tolerance{1e-6};
  Index patience{20};
  bool verbose{true};
};

class PSOOptimizer {
public:
  explicit PSOOptimizer(PSOParams params = PSOParams{});

  OptimizationResult optimize(const OptimizationProblem& problem,
                              std::mt19937& rng) const;

private:
  PSOParams params_;
};

} // namespace resopt

#endif
