#pragma once

#include <chrono>
#include "Types.hpp"

inline Timestamp getTimeStamp()
{
    return static_cast<Timestamp>(
        std::chrono::high_resolution_clock::now()
            .time_since_epoch()
            .count());
}