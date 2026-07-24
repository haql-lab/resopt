#include <resopt/core/constraint.h>
#include <cmath>
#include <algorithm>

namespace resopt {

Constraint::Constraint(ConstraintType type, const std::string& desc)
  : type_(type), desc_(desc) {}

Real Constraint::violation(const std::vector<Real>& x) const {
  switch (type_) {
    case ConstraintType::WELL_SPACING: {
      if (x.size() < 4) return 0.0;
      Real dx = x[0] - x[2];
      Real dy = x[1] - x[3];
      Real dist = std::sqrt(dx*dx + dy*dy);
      Real v = std::max(0.0, min_spacing_ - dist);
      last_violation_ = v;
      return v;
    }
    case ConstraintType::BOUNDARY:
    case ConstraintType::MIN_RATE:
    case ConstraintType::MAX_RATE:
    case ConstraintType::TOTAL_FIELD_RATE:
    case ConstraintType::BHP_LIMIT:
      last_violation_ = 0.0;
      return 0.0;
    case ConstraintType::CUSTOM:
      if (custom_fn_) {
        last_violation_ = custom_fn_(x);
        return last_violation_;
      }
      return 0.0;
  }
  return 0.0;
}

void Constraint::set_custom_fn(std::function<Real(const std::vector<Real>&)> fn) {
  custom_fn_ = std::move(fn);
}

void Constraint::set_min_spacing(Real spacing) noexcept {
  min_spacing_ = spacing;
}

void Constraint::set_boundary(Real xmin, Real xmax, Real ymin, Real ymax) noexcept {
  xmin_ = xmin; xmax_ = xmax; ymin_ = ymin; ymax_ = ymax;
}

void Constraint::set_rate_limits(Real min_rate, Real max_rate) noexcept {
  min_rate_ = min_rate; max_rate_ = max_rate;
}

void Constraint::set_field_rate_limit(Real max_total) noexcept {
  max_total_ = max_total;
}

} // namespace resopt
