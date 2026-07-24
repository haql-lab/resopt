#ifndef RESOPT_OPTIMIZER_GRADIENT_H
#define RESOPT_OPTIMIZER_GRADIENT_H

#include <resopt/core/types.h>
#include <resopt/core/problem.h>
#include <random>

namespace resopt {

struct GradientParams {
  Real step_size{0.01};
  Real momentum{0.9};
  Index max_iterations{500};
  Real tolerance{1e-6};
  Real finite_diff_eps{1e-6};
  Index patience{30};
  bool use_finite_diff{true};
  bool verbose{true};
};

class GradientOptimizer {
public:
  explicit GradientOptimizer(GradientParams params = GradientParams{});

  OptimizationResult optimize(const OptimizationProblem& problem,
                              std::mt19937& rng) const;

private:
  GradientParams params_;
};

} // namespace resopt

#endif
