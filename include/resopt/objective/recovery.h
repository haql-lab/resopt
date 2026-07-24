#ifndef RESOPT_OBJECTIVE_RECOVERY_H
#define RESOPT_OBJECTIVE_RECOVERY_H

#include <resopt/core/problem.h>
#include <functional>

namespace resopt {

struct RecoveryParams {
  Real ooip{1.0};   // stb, original oil in place
};

class RecoveryFactor : public OptimizationProblem {
public:
  RecoveryFactor(std::function<Real(const std::vector<Real>&)> cumulative_oil_fn,
                 RecoveryParams params = RecoveryParams{});

  Real compute_objective(const std::vector<Real>& x) override;

private:
  std::function<Real(const std::vector<Real>&)> cumulative_oil_fn_;
  RecoveryParams params_;
};

} // namespace resopt

#endif
