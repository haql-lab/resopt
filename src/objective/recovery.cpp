#include <resopt/objective/recovery.h>

namespace resopt {

RecoveryFactor::RecoveryFactor(std::function<Real(const std::vector<Real>&)> cumulative_oil_fn,
                               RecoveryParams params)
  : OptimizationProblem(ProblemType::WELL_PLACEMENT, 4,
      {{0.05, 0.95}, {0.05, 0.95}, {0.05, 0.95}, {0.05, 0.95}},
      {Constraint(ConstraintType::WELL_SPACING, "Injector-producer spacing")}),
    cumulative_oil_fn_(std::move(cumulative_oil_fn)), params_(params)
{
  name_ = "Recovery Factor Optimization";
  constraints()[0].set_min_spacing(0.15);
}

Real RecoveryFactor::compute_objective(const std::vector<Real>& x) {
  Real cum_oil = cumulative_oil_fn_(x);
  return -cum_oil / params_.ooip;
}

} // namespace resopt
