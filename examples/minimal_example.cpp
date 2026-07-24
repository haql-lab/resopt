#include <resopt/resopt.h>
#include <iostream>
#include <random>
#include <cmath>

struct SimpleFuncProblem : resopt::OptimizationProblem {
  SimpleFuncProblem()
    : OptimizationProblem(resopt::ProblemType::WELL_PLACEMENT, 2,
        {{-5.0, 5.0}, {-5.0, 5.0}}, {})
  {
    name_ = "Rastrigin 2D";
  }

  resopt::Real compute_objective(const std::vector<resopt::Real>& x) override {
    // Rastrigin function: minimum at (0,0) = 0
    return 10.0 * 2.0 +
           (x[0]*x[0] - 10.0 * std::cos(2.0 * 3.14159 * x[0])) +
           (x[1]*x[1] - 10.0 * std::cos(2.0 * 3.14159 * x[1]));
  }
};

int main() {
  std::mt19937 rng(42);
  SimpleFuncProblem problem;

  std::cout << "=== Minimal Example: Rastrigin 2D ===" << "\n";
  std::cout << "Testing PSO optimizer on f(x,y) = sum(x_i^2 - 10*cos(2πx_i) + 10)" << "\n\n";

  resopt::PSOOptimizer pso({.swarm_size = 50, .max_iterations = 100, .verbose = true});
  auto result = pso.optimize(problem, rng);

  std::cout << "\n=== Results ===" << "\n";
  result.print(std::cout);
  std::cout << "Expected: (0, 0) = 0" << "\n";

  return 0;
}
