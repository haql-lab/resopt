#include <resopt/core/problem.h>
#include <cmath>
#include <iostream>

namespace resopt {

OptimizationProblem::OptimizationProblem(ProblemType type, Index dim,
                                         std::vector<Bounds> bounds,
                                         std::vector<Constraint> constraints)
  : type_(type), dim_(dim), bounds_(std::move(bounds)), constraints_(std::move(constraints))
{
  if (bounds_.empty()) {
    bounds_.resize(dim_, Bounds{0.0, 1.0});
  }
}

Real OptimizationProblem::evaluate(const std::vector<Real>& x) {
  Real obj = compute_objective(x);
  Real pen = evaluate_penalty(x);
  Real total = obj + pen;

  if (verbose_) {
    std::cout << "  [eval] obj=" << obj << " penalty=" << pen << " total=" << total << "\n";
  }
  return total;
}

Real OptimizationProblem::evaluate_penalty(const std::vector<Real>& x) {
  Real penalty = 0.0;
  for (const auto& c : constraints_) {
    Real v = c.violation(x);
    if (v > 0.0) {
      penalty += 1000.0 * v * v;
    }
  }

  for (Index i = 0; i < dim_ && i < bounds_.size(); ++i) {
    if (x[i] < bounds_[i].lower) penalty += 1000.0 * std::pow(bounds_[i].lower - x[i], 2);
    if (x[i] > bounds_[i].upper) penalty += 1000.0 * std::pow(x[i] - bounds_[i].upper, 2);
  }

  return penalty;
}

std::vector<Real> OptimizationProblem::compute_gradient(const std::vector<Real>& x) {
  Real eps = 1e-6;
  Real fx = compute_objective(x);
  std::vector<Real> grad(dim_);
  for (Index i = 0; i < dim_; ++i) {
    std::vector<Real> xp = x;
    xp[i] += eps;
    grad[i] = (compute_objective(xp) - fx) / eps;
  }
  return grad;
}

} // namespace resopt
