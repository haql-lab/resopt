#include <resopt/objective/npv.h>
#include <cmath>

namespace resopt {

NPVWellPlacement::NPVWellPlacement(ReservoirForwardModel model, NPVParams params)
  : OptimizationProblem(ProblemType::WELL_PLACEMENT, 4,
      {{0.05, 0.95}, {0.05, 0.95}, {0.05, 0.95}, {0.05, 0.95}},
      {Constraint(ConstraintType::WELL_SPACING, "Injector-producer spacing")}),
    model_(std::move(model)), params_(params)
{
  name_ = "NPV Well Placement (inj_x, inj_y, prod_x, prod_y)";
  constraints()[0].set_min_spacing(0.15);
}

Real NPVWellPlacement::compute_objective(const std::vector<Real>& x) {
  Real x_inj = x[0], y_inj = x[1];
  Real x_prod = x[2], y_prod = x[3];

  Real npv = 0.0;
  Real dt = 30.0;
  Index n_steps = static_cast<Index>(params_.years * 365.0 / dt);

  for (Index i = 0; i < n_steps; ++i) {
    Real t = static_cast<Real>(i) * dt + dt;
    Real qo = model_.oil_rate_at_time(x_inj, y_inj, x_prod, y_prod, 200.0, -500.0, t);
    Real qw = model_.water_rate_at_time(x_inj, y_inj, x_prod, y_prod, 200.0, -500.0, t);

    Real revenue = qo * params_.oil_price * dt;
    Real inj_cost = 200.0 * params_.injection_cost * dt;
    Real prod_cost = qw * params_.water_treatment_cost * dt;

    Real discount = std::pow(1.0 + params_.discount_rate, -t / 365.0);
    npv += (revenue - inj_cost - prod_cost) * discount;
  }

  return -npv;
}

NPVRateAllocation::NPVRateAllocation(ReservoirForwardModel model, Index n_wells,
                                     NPVParams params)
  : OptimizationProblem(ProblemType::RATE_ALLOCATION, n_wells, {}, {}),
    model_(std::move(model)), params_(params), n_wells_(n_wells)
{
  name_ = "NPV Rate Allocation";

  std::vector<Bounds> b(n_wells);
  for (Index i = 0; i < n_wells; ++i) {
    b[i] = Bounds{-2000.0, 2000.0};
  }
  set_bounds(b);
}

Real NPVRateAllocation::compute_objective(const std::vector<Real>& x) {
  Real npv = 0.0;
  Real dt = 30.0;
  Index n_steps = static_cast<Index>(params_.years * 365.0 / dt);

  Real q_inj = 0.0, q_prod = 0.0;
  for (Index w = 0; w < n_wells_; ++w) {
    if (x[w] > 0.0) q_inj += x[w];
    else q_prod -= x[w];
  }

  for (Index i = 0; i < n_steps; ++i) {
    Real t = static_cast<Real>(i) * dt + dt;

    Real qo = model_.oil_rate_at_time(0.2, 0.5, 0.8, 0.5, q_inj, q_prod, t);
    Real qw = model_.water_rate_at_time(0.2, 0.5, 0.8, 0.5, q_inj, q_prod, t);

    Real revenue = qo * params_.oil_price * dt;
    Real inj_cost = q_inj * params_.injection_cost * dt;
    Real prod_cost = qw * params_.water_treatment_cost * dt;

    Real discount = std::pow(1.0 + params_.discount_rate, -t / 365.0);
    npv += (revenue - inj_cost - prod_cost) * discount;
  }

  return -npv;
}

} // namespace resopt
