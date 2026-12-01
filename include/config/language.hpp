#pragma once
#include <cstdint>

namespace config::language
{
    // Older releases saved 0 even when the user never changed the Chinese default.
    inline constexpr uint8_t SYSTEM             = 0;
    inline constexpr uint8_t ENGLISH            = 1;
    inline constexpr uint8_t JAPANESE           = 2;
    inline constexpr uint8_t SIMPLIFIED_CHINESE = 3;
    inline constexpr uint8_t COUNT              = 4;
}
