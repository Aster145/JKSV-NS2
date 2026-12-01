#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <switch.h>

namespace config::language
{
    inline constexpr uint8_t SYSTEM = 0;

    struct Choice
    {
        uint8_t value;       // Stored in JKSV.json, independent of display order.
        SetLanguage locale;
        const char *name;    // Native name, or nullptr for the translated system option.
    };

    inline constexpr auto CHOICES = std::to_array<Choice>({
        {SYSTEM, SetLanguage_Total, nullptr},
        {3, SetLanguage_ZHCN, "简体中文"},
        {4, SetLanguage_ZHTW, "繁體中文"},
        {1, SetLanguage_ENUS, "English (US)"},
        {5, SetLanguage_ENGB, "English (UK)"},
        {2, SetLanguage_JA, "日本語"},
        {6, SetLanguage_KO, "한국어"},
        {7, SetLanguage_FR, "Français (France)"},
        {8, SetLanguage_FRCA, "Français (Canada)"},
        {9, SetLanguage_DE, "Deutsch"},
        {10, SetLanguage_IT, "Italiano"},
        {11, SetLanguage_ES, "Español (España)"},
        {12, SetLanguage_ES419, "Español (Latinoamérica)"},
        {13, SetLanguage_PT, "Português (Portugal)"},
        {14, SetLanguage_PTBR, "Português (Brasil)"},
        {15, SetLanguage_NL, "Nederlands"},
        {16, SetLanguage_RU, "Русский"},
    });
    inline constexpr uint8_t COUNT = CHOICES.size();

    constexpr std::size_t find_choice_index(uint8_t value) noexcept
    {
        for (std::size_t i = 0; i < CHOICES.size(); ++i)
        {
            if (CHOICES[i].value == value) { return i; }
        }
        return 0;
    }
}
