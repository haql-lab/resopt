#include <resopt/resopt.h>
#include <haql/pinn/reservoir.h>
#include <haql/core/math.h>
#include <iostream>
#include <fstream>
#include <random>
#include <cmath>

struct WellPlacementNPV : resopt::OptimizationProblem {
  haql::ReservoirParams rparams;
  haql::ReservoirPhysics physics;
  resopt::Real q_inj{200.0};
  resopt::Real q_prod{-500.0};
  resopt::Real oil_price{75.0};
  resopt::Real inj_cost{5.0};
  resopt::Real discount{0.10};

  WellPlacementNPV()
    : OptimizationProblem(resopt::ProblemType::WELL_PLACEMENT, 4,
        {{0.05, 0.95}, {0.05, 0.95}, {0.05, 0.95}, {0.05, 0.95}},
        {resopt::Constraint(resopt::ConstraintType::WELL_SPACING, "Min 0.15 spacing")}),
      rparams{0.20, 100.0, 1.0, 1e-6, 4800.0, 100.0, 0.5, 0.5},
      physics(rparams)
  {
    name_ = "Well Placement NPV (haql analytic)";
    constraints_[0].set_min_spacing(0.15);
  }

  resopt::Real compute_objective(const std::vector<resopt::Real>& x) override {
    resopt::Real x_inj = x[0], y_inj = x[1];
    resopt::Real x_prod = x[2], y_prod = x[3];

    physics = haql::ReservoirPhysics(rparams);
    physics.add_well(q_prod, x_prod, y_prod);

    // Evaluate pressure at injector and producer at t=100 days
    resopt::Real t = 100.0;
    resopt::Real p_inj = physics.analytic_pressure(x_inj, y_inj, t);
    resopt::Real p_prod = physics.analytic_pressure(x_prod, y_prod, t);

    resopt::Real dp = p_inj - p_prod;

    // Simple NPV proxy: value proportional to drawdown
    // Actual NPV would integrate over time, but drawdown is a good proxy
    resopt::Real npv_proxy = dp * 100.0;

    if (verbose()) {
      std::cout << "  (inj=(" << x_inj << "," << y_inj << ")"
                << " prod=(" << x_prod << "," << y_prod << "))"
                << " p_inj=" << p_inj << " p_prod=" << p_prod
                << " dp=" << dp << " -> " << -npv_proxy << "\n";
    }

    return -npv_proxy;
  }
};

int main() {
  std::mt19937 rng(42);
  WellPlacementNPV problem;

  std::cout << "=== haql Well Placement Optimization ===" << "\n";
  std::cout << "Optimizing injector + producer positions in [0,1]² domain" << "\n";
  std::cout << "Reservoir: k=100 md, φ=0.20, μ=1.0 cp, c_t=1e-6 psi⁻¹, p_i=4800 psi" << "\n";
  std::cout << "Injector: +200 stb/day  |  Producer: -500 stb/day" << "\n";
  std::cout << "Objective: maximize Δp = p_inj - p_prod at t=100 days" << "\n\n";

  std::cout << "--- PSO Optimizer ---" << "\n";
  resopt::PSOOptimizer pso({
    .swarm_size = 40,
    .inertia = 0.7,
    .cognitive_weight = 1.5,
    .social_weight = 1.5,
    .max_velocity = 0.15,
    .max_iterations = 100,
    .tolerance = 1e-6,
    .patience = 15,
    .verbose = true
  });
  auto result_pso = pso.optimize(problem, rng);

  std::cout << "\n=== PSO Results ===" << "\n";
  result_pso.print(std::cout);

  // Evaluate best solution
  const auto& bx = result_pso.best_position;
  problem.physics = haql::ReservoirPhysics(problem.rparams);
  problem.physics.add_well(problem.q_prod, bx[2], bx[3]);
  resopt::Real t = 100.0;
  resopt::Real p_inj = problem.physics.analytic_pressure(bx[0], bx[1], t);
  resopt::Real p_prod = problem.physics.analytic_pressure(bx[2], bx[3], t);

  std::cout << "\n=== Best Well Configuration ===" << "\n";
  std::cout << "  Injector: (" << bx[0] << ", " << bx[1] << ")  → " << p_inj << " psi" << "\n";
  std::cout << "  Producer: (" << bx[2] << ", " << bx[3] << ")  → " << p_prod << " psi" << "\n";
  std::cout << "  Δp = " << (p_inj - p_prod) << " psi" << "\n";
  std::cout << "  Spacing = " << std::sqrt(std::pow(bx[0]-bx[2],2)+std::pow(bx[1]-bx[3],2)) << "\n";

  // Output convergence history
  std::ofstream csv("pso_convergence.csv");
  csv << "iteration,best_value\n";
  for (resopt::Index i = 0; i < result_pso.history.size(); ++i) {
    csv << i << "," << result_pso.history[i] << "\n";
  }

  std::cout << "\n--- GA Optimizer ---" << "\n";
  resopt::GAOptimizer ga({
    .population_size = 60,
    .mutation_rate = 0.15,
    .crossover_rate = 0.8,
    .elite_ratio = 0.05,
    .max_generations = 100,
    .tolerance = 1e-6,
    .patience = 25,
    .verbose = true
  });
  rng.seed(42);
  auto result_ga = ga.optimize(problem, rng);

  std::cout << "\n=== GA Results ===" << "\n";
  result_ga.print(std::cout);

  // Output GA convergence
  std::ofstream ga_csv("ga_convergence.csv");
  ga_csv << "generation,best_value\n";
  for (resopt::Index i = 0; i < result_ga.history.size(); ++i) {
    ga_csv << i << "," << result_ga.history[i] << "\n";
  }

  std::cout << "\nDone. Convergence data written to pso_convergence.csv, ga_convergence.csv" << "\n";
  return 0;
}
