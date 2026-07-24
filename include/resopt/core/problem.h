#ifndef RESOPT_CORE_PROBLEM_H
#define RESOPT_CORE_PROBLEM_H

#include <resopt/core/types.h>
#include <resopt/core/constraint.h>
#include <vector>
#include <functional>
#include <string>

namespace resopt {

enum class ProblemType {
  WELL_PLACEMENT,
  RATE_ALLOCATION,
  BHP_CONTROL,
  MIXED
};

class OptimizationProblem {
public:
  OptimizationProblem(ProblemType type, Index dim,
                      std::vector<Bounds> bounds,
                      std::vector<Constraint> constraints = {});

  virtual ~OptimizationProblem() = default;

  Real evaluate(const std::vector<Real>& x);
  Real evaluate_penalty(const std::vector<Real>& x);

  virtual Real compute_objective(const std::vector<Real>& x) = 0;
  virtual std::vector<Real> compute_gradient(const std::vector<Real>& x);

  Index dim() const noexcept { return dim_; }
  ProblemType type() const noexcept { return type_; }
  const std::vector<Bounds>& bounds() const noexcept { return bounds_; }
  const std::vector<Constraint>& constraints() const noexcept { return constraints_; }

  void set_bounds(const std::vector<Bounds>& b) { bounds_ = b; }
  void set_verbose(bool v) noexcept { verbose_ = v; }
  bool verbose() const noexcept { return verbose_; }

  std::string name_{"OptimizationProblem"};

  std::vector<Constraint>& constraints() noexcept { return constraints_; }
  const std::vector<Constraint>& constraints() const noexcept { return constraints_; }

private:
  ProblemType type_;
  Index dim_;
  std::vector<Bounds> bounds_;
  std::vector<Constraint> constraints_;
  bool verbose_{false};
};

} // namespace resopt

#endif
