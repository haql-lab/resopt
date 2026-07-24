#include <resopt/optimizer/gradient.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <chrono>
#include <limits>

namespace resopt {

GradientOptimizer::GradientOptimizer(GradientParams params) : params_(params) {}

OptimizationResult GradientOptimizer::optimize(const OptimizationProblem& problem,
                                                std::mt19937& rng) const {
  Index dim = problem.dim();
  const auto& bounds = problem.bounds();

  auto start_time = std::chrono::steady_clock::now();

  std::uniform_real_distribution<Real> dist(0.0, 1.0);
  std::vector<Real> x(dim);
  for (Index j = 0; j < dim; ++j) {
    Real lo = j < bounds.size() ? bounds[j].lower : 0.0;
    Real hi = j < bounds.size() ? bounds[j].upper : 1.0;
    x[j] = lo + dist(rng) * (hi - lo);
  }

  OptimizationResult result;
  result.history.reserve(params_.max_iterations);

  Real prev_val = std::numeric_limits<Real>::max();
  std::vector<Real> velocity(dim, 0.0);
  Index stagnation = 0;

  for (Index iter = 0; iter < params_.max_iterations; ++iter) {
    Real val = problem.evaluate(x);
    result.history.push_back(val);

    if (iter > 0 && std::abs(val - prev_val) < params_.tolerance) {
      ++stagnation;
    } else {
      stagnation = 0;
    }

    if (params_.verbose && iter % 50 == 0) {
      std::cout << "  GD iter " << iter << "/" << params_.max_iterations
                << " val=" << val << "\n";
    }

    if (stagnation >= params_.patience) {
      if (params_.verbose) {
        std::cout << "  GD converged at iter " << iter << " (val=" << val << ")\n";
      }
      result.converged = true;
      break;
    }

    prev_val = val;

    std::vector<Real> grad;
    if (params_.use_finite_diff) {
      grad = problem.compute_gradient(x);
    }

    for (Index j = 0; j < dim; ++j) {
      velocity[j] = params_.momentum * velocity[j] + params_.step_size * grad[j];
      x[j] -= velocity[j];

      if (j < bounds.size()) {
        x[j] = std::clamp(x[j], bounds[j].lower, bounds[j].upper);
      }
    }
  }

  auto end_time = std::chrono::steady_clock::now();
  result.best_position = x;
  result.best_value = prev_val;
  result.iterations = result.history.size();
  result.wall_time_s = std::chrono::duration<Real>(end_time - start_time).count();

  return result;
}

} // namespace resopt
