#ifndef RESOPT_CORE_CONSTRAINT_H
#define RESOPT_CORE_CONSTRAINT_H

#include <resopt/core/types.h>
#include <string>
#include <functional>

namespace resopt {

enum class ConstraintType {
  WELL_SPACING,
  BOUNDARY,
  MIN_RATE,
  MAX_RATE,
  TOTAL_FIELD_RATE,
  BHP_LIMIT,
  CUSTOM
};

class Constraint {
public:
  Constraint(ConstraintType type, const std::string& desc = "");

  Real violation(const std::vector<Real>& x) const;

  void set_custom_fn(std::function<Real(const std::vector<Real>&)> fn);
  void set_min_spacing(Real spacing) noexcept;
  void set_boundary(Real xmin, Real xmax, Real ymin, Real ymax) noexcept;
  void set_rate_limits(Real min_rate, Real max_rate) noexcept;
  void set_field_rate_limit(Real max_total) noexcept;

  ConstraintType type() const noexcept { return type_; }
  const std::string& description() const noexcept { return desc_; }
  Real violation() const noexcept { return last_violation_; }

private:
  mutable Real last_violation_;
  ConstraintType type_;
  std::string desc_;
  Real min_spacing_{0.1};
  Real xmin_{0.0}, xmax_{1.0}, ymin_{0.0}, ymax_{1.0};
  Real min_rate_{-1e10}, max_rate_{1e10};
  Real max_total_{1e10};
  Real last_violation_{0.0};
  std::function<Real(const std::vector<Real>&)> custom_fn_;
};

} // namespace resopt

#endif
