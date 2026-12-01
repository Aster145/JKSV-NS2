#include "strings/strings.hpp"

#include "config/config.hpp"
#include "config/language.hpp"
#include "error.hpp"
#include "fslib.hpp"
#include "json.hpp"
#include "logging/logger.hpp"
#include "stringutil.hpp"
#include "sys/defines.hpp"

#include <array>
#include <cstdio>
#include <map>
#include <memory>
#include <string>
#include <zlib.h>

namespace
{
    // This is the actual map where the strings are.
    std::map<std::pair<std::string, int>, std::string> s_stringMap;

    constexpr std::array<std::string_view, SetLanguage_Total> PATH_ARRAY = {"JA.json.z",
                                                                            "ENUS.json.z",
                                                                            "FR.json.z",
                                                                            "DE.json.z",
                                                                            "IT.json.z",
                                                                            "ES.json.z",
                                                                            "ZHCN.json.z",
                                                                            "KO.json.z",
                                                                            "NL.json.z",
                                                                            "PT.json.z",
                                                                            "RU.json.z",
                                                                            "ZHTW.json.z",
                                                                            "ENGB.json.z",
                                                                            "FRCA.json.z",
                                                                            "ES419.json.z",
                                                                            "ZHCN.json.z",
                                                                            "ZHTW.json.z",
                                                                            "PTBR.json.z"};
} // namespace

// Definitions at bottom.
static SetLanguage get_interface_language();
static bool load_language_file(SetLanguage language);
static void replace_buttons_in_string(std::string &target);

bool strings::initialize()
{
    const SetLanguage language = get_interface_language();
#if defined(__SWITCH2__)
    // Some language packs omit NS2-specific strings. Overlay their translations on US English.
    if (!load_language_file(SetLanguage_ENUS)) { return false; }
    if (language != SetLanguage_ENUS && !load_language_file(language))
    {
        logger::log("Could not load selected interface language; using US English");
    }
#else
    if (!load_language_file(language)) { return false; }
#endif
    for (auto &[key, string] : s_stringMap) { replace_buttons_in_string(string); }
    return true;
}

static bool load_language_file(SetLanguage language)
{
    fslib::Path path{"romfs:/Text"};
    path /= PATH_ARRAY[language];
    const std::string stringPath = path.string();
    logger::log("Loading interface language file: %s", stringPath.c_str());

    // This is in the romfs, so fslib can't touch this.
    std::unique_ptr<std::FILE, decltype(&std::fclose)> textFile{std::fopen(stringPath.c_str(), "rb"), std::fclose};
    if (!textFile) { return false; }

    uLongf uncompressedSize{};
    uLongf compressedSize{};
    const bool readFullSize = std::fread(&uncompressedSize, sizeof(uint32_t), 1, textFile.get()) == 1;
    const bool readCompSize = std::fread(&compressedSize, sizeof(uint32_t), 1, textFile.get()) == 1;
    if (!readFullSize || !readCompSize) { return false; }

    auto readBuffer   = std::make_unique<sys::Byte[]>(compressedSize);
    // json_tokener_parse expects a NUL after the decompressed JSON.
    auto uncompBuffer = std::make_unique<sys::Byte[]>(uncompressedSize + 1);
    if (!readBuffer || !uncompBuffer) { return false; }

    const bool goodRead = std::fread(readBuffer.get(), 1, compressedSize, textFile.get()) == compressedSize;
    const bool decompressed =
        goodRead && uncompress(uncompBuffer.get(), &uncompressedSize, readBuffer.get(), compressedSize) == Z_OK;
    if (!goodRead || !decompressed) { return false; }

    json::Object stringJSON = json::new_object(json_tokener_parse, reinterpret_cast<const char *>(uncompBuffer.get()));
    if (!stringJSON) { return false; }

    json_object_iterator stringIterator = json::iter_begin(stringJSON);
    json_object_iterator stringEnd      = json::iter_end(stringJSON);
    while (!json_object_iter_equal(&stringIterator, &stringEnd))
    {
        // Get name of string(s) and pointer to array
        const char *name   = json_object_iter_peek_name(&stringIterator);
        json_object *array = json_object_iter_peek_value(&stringIterator);

        // Loop through array and add them to map so I can be lazier and not have to edit code or do anything to add more
        // strings.
        size_t length = json_object_array_length(array);
        for (size_t i = 0; i < length; i++)
        {
            json_object *string     = json_object_array_get_idx(array, i);
            std::string_view slicer = json_object_get_string(string);
            const auto mapPair      = std::make_pair(name, i);

            const size_t begin = slicer.find(": ");
            if (begin != slicer.npos) { slicer = slicer.substr(begin + 2); }

            s_stringMap[mapPair] = slicer;
        }
        json_object_iter_next(&stringIterator);
    }

    return true;
}

const char *strings::get_by_name(std::string_view name, int index) noexcept
{
    const auto mapPair  = std::make_pair(name.data(), index);
    const auto findPair = s_stringMap.find(mapPair);

    if (findPair == s_stringMap.end()) { return nullptr; }
    return findPair->second.c_str();
}

static SetLanguage get_interface_language()
{
#if defined(__SWITCH2__)
    switch (config::get_by_key(config::keys::INTERFACE_LANGUAGE))
    {
        case config::language::ENGLISH:            return SetLanguage_ENUS;
        case config::language::JAPANESE:           return SetLanguage_JA;
        case config::language::SIMPLIFIED_CHINESE: return SetLanguage_ZHCN;
    }
#else
    if (config::get_by_key(config::keys::FORCE_ENGLISH)) { return SetLanguage_ENUS; }
#endif
    uint64_t languageCode{};
    SetLanguage language{};
    if (error::libnx(setGetLanguageCode(&languageCode)) || error::libnx(setMakeLanguage(languageCode, &language)) ||
        static_cast<size_t>(language) >= PATH_ARRAY.size())
    {
        return SetLanguage_ENUS;
    }
    return language;
}

static void replace_buttons_in_string(std::string &target)
{
    stringutil::replace_in_string(target, "[A]", "\ue0a0");
    stringutil::replace_in_string(target, "[B]", "\ue0a1");
    stringutil::replace_in_string(target, "[X]", "\ue0a2");
    stringutil::replace_in_string(target, "[Y]", "\ue0a3");
    stringutil::replace_in_string(target, "[L]", "\ue0a4");
    stringutil::replace_in_string(target, "[R]", "\ue0a5");
    stringutil::replace_in_string(target, "[ZL]", "\ue0a6");
    stringutil::replace_in_string(target, "[ZR]", "\ue0a7");
    stringutil::replace_in_string(target, "[SL]", "\ue0a8");
    stringutil::replace_in_string(target, "[SR]", "\ue0a9");
    stringutil::replace_in_string(target, "[DPAD]", "\ue0d0");
    stringutil::replace_in_string(target, "[DUP]", "\ue0d1");
    stringutil::replace_in_string(target, "[DDOWN]", "\ue0d2");
    stringutil::replace_in_string(target, "[DLEFT]", "\ue0d3");
    stringutil::replace_in_string(target, "[DRIGHT]", "\ue0d4");
    stringutil::replace_in_string(target, "[+]", "\ue0b3");
    stringutil::replace_in_string(target, "[-]", "\ue0b4");
}
