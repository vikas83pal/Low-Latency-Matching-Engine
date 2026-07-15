#pragma once
#include <cstddef>

namespace llme {

/**
 * @struct Config
 * @brief Global configuration constants.
 */
struct Config {
    static constexpr size_t QUEUE_CAPACITY = 65536;
    static constexpr bool ASYNC_LOGGING = true;
};

} // namespace llme
