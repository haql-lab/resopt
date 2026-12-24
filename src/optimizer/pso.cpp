#include <resopt/optimizer/pso.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <chrono>

namespace resopt {

PSOOptimizer::PSOOptimizer(PSOParams params) : params_(params) {}

OptimizationResult PSOOptimizer::optimize(OptimizationProblem& problem,
                                           std::mt19937& rng) const {
  Index dim = problem.dim();
  const auto& bounds = problem.bounds();

  auto start_time = std::chrono::steady_clock::now();

  Index swarm_size = params_.swarm_size;
  if (swarm_size < dim * 5) swarm_size = dim * 5;

  std::uniform_real_distribution<Real> pos_dist(0.0, 1.0);
  std::uniform_real_distribution<Real> vel_dist(-0.05, 0.05);

  std::vector<std::vector<Real>> positions(swarm_size, std::vector<Real>(dim));
  std::vector<std::vector<Real>> velocities(swarm_size, std::vector<Real>(dim, 0.0));
  std::vector<std::vector<Real>> pbest(swarm_size, std::vector<Real>(dim));
  std::vector<Real> pbest_val(swarm_size, std::numeric_limits<Real>::max());

  for (Index i = 0; i < swarm_size; ++i) {
    for (Index j = 0; j < dim; ++j) {
      Real lo = j < bounds.size() ? bounds[j].lower : 0.0;
      Real hi = j < bounds.size() ? bounds[j].upper : 1.0;
      positions[i][j] = lo + pos_dist(rng) * (hi - lo);
      velocities[i][j] = vel_dist(rng) * (hi - lo);
    }
    pbest[i] = positions[i];
  }

  std::vector<Real> gbest(dim);
  Real gbest_val = std::numeric_limits<Real>::max();
  OptimizationResult result;
  result.history.reserve(params_.max_iterations);

  Index stagnation = 0;

  for (Index iter = 0; iter < params_.max_iterations; ++iter) {
    Real current_best = std::numeric_limits<Real>::max();

    for (Index i = 0; i < swarm_size; ++i) {
      Real val = problem.evaluate(positions[i]);

      if (val < pbest_val[i]) {
        pbest_val[i] = val;
        pbest[i] = positions[i];
      }

      if (val < gbest_val) {
        gbest_val = val;
        gbest = positions[i];
      }

      if (val < current_best) current_best = val;
    }

    result.history.push_back(gbest_val);

    if (iter > 0 && std::abs(result.history[iter] - result.history[iter-1]) < params_.tolerance) {
      ++stagnation;
    } else {
      stagnation = 0;
    }

    if (params_.verbose && iter % 20 == 0) {
      std::cout << "  PSO iter " << iter << "/" << params_.max_iterations
                << " best=" << gbest_val << "\n";
    }

    if (stagnation >= params_.patience) {
      if (params_.verbose) {
        std::cout << "  PSO converged at iter " << iter << " (best=" << gbest_val << ")\n";
      }
      result.converged = true;
      break;
    }

    Real w = params_.inertia - static_cast<Real>(iter) * (params_.inertia - 0.2) / static_cast<Real>(params_.max_iterations);

    for (Index i = 0; i < swarm_size; ++i) {
      for (Index j = 0; j < dim; ++j) {
        Real r1 = pos_dist(rng);
        Real r2 = pos_dist(rng);

        velocities[i][j] = w * velocities[i][j]
                         + params_.cognitive_weight * r1 * (pbest[i][j] - positions[i][j])
                         + params_.social_weight * r2 * (gbest[j] - positions[i][j]);

        Real max_v = params_.max_velocity * (bounds[j].upper - bounds[j].lower);
        velocities[i][j] = std::clamp(velocities[i][j], -max_v, max_v);

        positions[i][j] += velocities[i][j];
        positions[i][j] = std::clamp(positions[i][j], bounds[j].lower, bounds[j].upper);
      }
    }
  }

  auto end_time = std::chrono::steady_clock::now();
  result.best_position = gbest;
  result.best_value = gbest_val;
  result.iterations = result.history.size();
  result.wall_time_s = std::chrono::duration<Real>(end_time - start_time).count();

  return result;
}

} // namespace resopt
