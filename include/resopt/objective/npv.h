#ifndef RESOPT_OBJECTIVE_NPV_H
#define RESOPT_OBJECTIVE_NPV_H

#include <resopt/core/problem.h>
#include <functional>

namespace resopt {

struct NPVParams {
  Real oil_price{75.0};             // USD/stb
  Real injection_cost{5.0};         // USD/stb injected
  Real water_treatment_cost{3.0};   // USD/stb produced water
  Real discount_rate{0.10};         // annual
  Real years{5.0};
};

struct ReservoirForwardModel {
  std::function<Real(Real x_inj, Real y_inj, Real x_prod, Real y_prod,
                     Real q_inj, Real q_prod, Real t_days)>
    oil_rate_at_time;

  std::function<Real(Real x_inj, Real y_inj, Real x_prod, Real y_prod,
                     Real q_inj, Real q_prod, Real t_days)>
    water_rate_at_time;
};

class NPVWellPlacement : public OptimizationProblem {
public:
  NPVWellPlacement(ReservoirForwardModel model, NPVParams params = NPVParams{});

  Real compute_objective(const std::vector<Real>& x) override;

private:
  ReservoirForwardModel model_;
  NPVParams params_;
};

class NPVRateAllocation : public OptimizationProblem {
public:
  NPVRateAllocation(ReservoirForwardModel model, Index n_wells,
                    NPVParams params = NPVParams{});

  Real compute_objective(const std::vector<Real>& x) override;

private:
  ReservoirForwardModel model_;
  NPVParams params_;
  Index n_wells_;
};

} // namespace resopt

#endif
