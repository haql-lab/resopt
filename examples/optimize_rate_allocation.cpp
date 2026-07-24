#include <resopt/resopt.h>
#include <haql/pinn/reservoir.h>
#include <iostream>
#include <fstream>
#include <random>
#include <cmath>

struct RateAllocation : resopt::OptimizationProblem {
  haql::ReservoirParams rparams;
  haql::ReservoirPhysics physics;
  resopt::Real x_inj{0.2}, y_inj{0.5};
  resopt::Real x_prod{0.8}, y_prod{0.5};

  RateAllocation()
    : OptimizationProblem(resopt::ProblemType::RATE_ALLOCATION, 2,
        {{50.0, 500.0}, {100.0, 1000.0}}, {}),
      rparams{0.20, 100.0, 1.0, 1e-6, 4800.0, 100.0, 0.5, 0.5},
      physics(rparams)
  {
    name_ = "Rate Allocation Optimization";
  }

  resopt::Real compute_objective(const std::vector<resopt::Real>& x) override {
    resopt::Real q_inj = x[0];
    resopt::Real q_prod = -x[1];

    physics = haql::ReservoirPhysics(rparams);
    physics.add_well(q_prod, x_prod, y_prod);

    // Voidage replacement ratio
    resopt::Real vrr = q_inj / (-q_prod);

    // Evaluate pressure at t=100 days
    resopt::Real t = 100.0;
    resopt::Real p_inj = physics.analytic_pressure(x_inj, y_inj, t);
    resopt::Real p_prod = physics.analytic_pressure(x_prod, y_prod, t);

    // Objective: maximize oil rate while maintaining minimum pressure
    // Penalty if producer pressure drops below 2000 psi
    resopt::Real obj = q_prod;
    if (p_prod < 2000.0) {
      obj += 10.0 * (p_prod - 2000.0);  // penalty
    }
    if (p_inj > 6000.0) {
      obj += 5.0 * (6000.0 - p_inj);
    }
    if (vrr < 0.8 || vrr > 1.2) {
      obj += 200.0 * std::abs(vrr - 1.0);
    }

    if (verbose()) {
      std::cout << "  q_inj=" << q_inj << " q_prod=" << q_prod
                << " p_inj=" << p_inj << " p_prod=" << p_prod
                << " obj=" << obj << "\n";
    }

    return obj;
  }
};

int main() {
  std::mt19937 rng(42);
  RateAllocation problem;

  std::cout << "=== Rate Allocation Optimization ===" << "\n";
  std::cout << "Optimizing injection/production rates" << "\n";
  std::cout << "Injector at (0.2, 0.5), Producer at (0.8, 0.5)" << "\n";
  std::cout << "Objective: maximize oil rate with pressure + voidage constraints" << "\n\n";

  resopt::PSOOptimizer pso({
    .swarm_size = 30,
    .max_iterations = 80,
    .verbose = true
  });
  auto result = pso.optimize(problem, rng);

  std::cout << "\n=== Results ===" << "\n";
  result.print(std::cout);

  const auto& bx = result.best_position;
  std::cout << "\n=== Optimal Rates ===" << "\n";
  std::cout << "  Injection rate: " << bx[0] << " stb/day" << "\n";
  std::cout << "  Production rate: " << bx[1] << " stb/day" << "\n";
  std::cout << "  Voidage replacement: " << (bx[0] / bx[1]) << "\n";

  std::ofstream csv("rate_convergence.csv");
  csv << "iteration,best_value\n";
  for (resopt::Index i = 0; i < result.history.size(); ++i) {
    csv << i << "," << result.history[i] << "\n";
  }

  std::cout << "\nDone. Convergence data written to rate_convergence.csv" << "\n";
  return 0;
}
