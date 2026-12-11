#include "receipt_tools.h"

namespace kmin {

std::string stampLine(int stamps) {
    return "Loyalty stamps: " + std::to_string(stamps);
}

}  // namespace kmin
