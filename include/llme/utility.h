#pragma once
#include <string>
#include <sstream>
#include <iomanip>

namespace llme {

/**
 * @class Utility
 * @brief Helper methods for price formatting, utility functions.
 */
class Utility {
public:
    static std::string formatPrice(double price) {
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << price;
        return ss.str();
    }
};

} // namespace llme
