#include <resopt/core/types.h>
#include <iostream>
#include <iomanip>

namespace resopt {

void OptimizationResult::print(std::ostream& os) const {
  os << "  Best value: " << best_value << "\n";
  os << "  Best position: [";
  for (Index i = 0; i < best_position.size(); ++i) {
    if (i > 0) os << ", ";
    os << std::fixed << std::setprecision(4) << best_position[i];
  }
  os << "]\n";
  os << "  Iterations: " << iterations << "\n";
  os << "  Converged: " << (converged ? "yes" : "no") << "\n";
  os << "  Wall time: " << std::fixed << std::setprecision(2) << wall_time_s << " s\n";
}

} // namespace resopt
