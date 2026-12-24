#include <resopt/optimizer/ga.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <numeric>
#include <chrono>
#include <limits>

namespace resopt {

GAOptimizer::GAOptimizer(GAParams params) : params_(params) {}

OptimizationResult GAOptimizer::optimize(OptimizationProblem& problem,
                                          std::mt19937& rng) const {
  Index dim = problem.dim();
  const auto& bounds = problem.bounds();
  Index pop = params_.population_size;
  Index elite_count = static_cast<Index>(static_cast<Real>(pop) * params_.elite_ratio);
  if (elite_count < 1) elite_count = 1;

  auto start_time = std::chrono::steady_clock::now();

  std::uniform_real_distribution<Real> dist(0.0, 1.0);
  std::vector<std::vector<Real>> population(pop, std::vector<Real>(dim));
  std::vector<Real> fitness(pop);

  for (Index i = 0; i < pop; ++i) {
    for (Index j = 0; j < dim; ++j) {
      Real lo = j < bounds.size() ? bounds[j].lower : 0.0;
      Real hi = j < bounds.size() ? bounds[j].upper : 1.0;
      population[i][j] = lo + dist(rng) * (hi - lo);
    }
  }

  OptimizationResult result;
  result.history.reserve(params_.max_generations);
  Real gbest_val = std::numeric_limits<Real>::max();
  std::vector<Real> gbest(dim);
  Index stagnation = 0;

  for (Index gen = 0; gen < params_.max_generations; ++gen) {
    for (Index i = 0; i < pop; ++i) {
      fitness[i] = problem.evaluate(population[i]);
    }

    std::vector<Index> idx(pop);
    std::iota(idx.begin(), idx.end(), 0);
    std::sort(idx.begin(), idx.end(), [&](Index a, Index b) {
      return fitness[a] < fitness[b];
    });

    if (fitness[idx[0]] < gbest_val) {
      gbest_val = fitness[idx[0]];
      gbest = population[idx[0]];
      stagnation = 0;
    } else {
      ++stagnation;
    }

    result.history.push_back(gbest_val);

    if (params_.verbose && gen % 25 == 0) {
      std::cout << "  GA gen " << gen << "/" << params_.max_generations
                << " best=" << gbest_val << "\n";
    }

    if (stagnation >= params_.patience) {
      if (params_.verbose) {
        std::cout << "  GA converged at gen " << gen << " (best=" << gbest_val << ")\n";
      }
      result.converged = true;
      break;
    }

    std::vector<std::vector<Real>> next_pop;
    next_pop.reserve(pop);

    for (Index e = 0; e < elite_count; ++e) {
      next_pop.push_back(population[idx[e]]);
    }

    while (next_pop.size() < static_cast<std::size_t>(pop)) {
      Index p1_idx = idx[static_cast<Index>(dist(rng) * static_cast<Real>(pop) * 0.3)];
      Index p2_idx = idx[static_cast<Index>(dist(rng) * static_cast<Real>(pop) * 0.3)];
      if (p2_idx == p1_idx) p2_idx = (p2_idx + 1) % pop;

      if (dist(rng) < params_.crossover_rate) {
        auto child = crossover(population[p1_idx], population[p2_idx], rng);
        next_pop.push_back(child);
      } else {
        next_pop.push_back(population[p1_idx]);
      }
    }

    for (auto& ind : next_pop) {
      if (dist(rng) < params_.mutation_rate) {
        mutate(ind, bounds, rng);
      }
    }

    population = std::move(next_pop);
  }

  auto end_time = std::chrono::steady_clock::now();
  result.best_position = gbest;
  result.best_value = gbest_val;
  result.iterations = result.history.size();
  result.wall_time_s = std::chrono::duration<Real>(end_time - start_time).count();

  return result;
}

std::vector<Real> GAOptimizer::crossover(const std::vector<Real>& p1,
                                          const std::vector<Real>& p2,
                                          std::mt19937& rng) const {
  Index dim = static_cast<Index>(p1.size());
  std::vector<Real> child(dim);

  std::uniform_int_distribution<Index> point_dist(1, dim - 1);
  Index cross_point = point_dist(rng);

  for (Index i = 0; i < dim; ++i) {
    child[i] = (i < cross_point) ? p1[i] : p2[i];
  }

  return child;
}

void GAOptimizer::mutate(std::vector<Real>& individual,
                          const std::vector<Bounds>& bounds,
                          std::mt19937& rng) const {
  std::uniform_int_distribution<Index> gene_dist(0, static_cast<Index>(individual.size()) - 1);
  std::normal_distribution<Real> noise_dist(0.0, 0.05);

  Index gene = gene_dist(rng);
  Real range = (gene < static_cast<Index>(bounds.size()))
               ? bounds[gene].upper - bounds[gene].lower : 1.0;
  individual[gene] += noise_dist(rng) * range;

  if (gene < static_cast<Index>(bounds.size())) {
    individual[gene] = std::clamp(individual[gene], bounds[gene].lower, bounds[gene].upper);
  }
}

} // namespace resopt
