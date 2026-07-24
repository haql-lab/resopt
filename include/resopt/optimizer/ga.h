#ifndef RESOPT_OPTIMIZER_GA_H
#define RESOPT_OPTIMIZER_GA_H

#include <resopt/core/types.h>
#include <resopt/core/problem.h>
#include <random>

namespace resopt {

struct GAParams {
  Index population_size{100};
  Real mutation_rate{0.1};
  Real crossover_rate{0.8};
  Real elite_ratio{0.05};
  Index max_generations{200};
  Real tolerance{1e-6};
  Index patience{30};
  bool verbose{true};
};

class GAOptimizer {
public:
  explicit GAOptimizer(GAParams params = GAParams{});

  OptimizationResult optimize(const OptimizationProblem& problem,
                              std::mt19937& rng) const;

private:
  GAParams params_;

  std::vector<Real> crossover(const std::vector<Real>& p1,
                              const std::vector<Real>& p2,
                              std::mt19937& rng) const;

  void mutate(std::vector<Real>& individual, const std::vector<Bounds>& bounds,
              std::mt19937& rng) const;
};

} // namespace resopt

#endif
