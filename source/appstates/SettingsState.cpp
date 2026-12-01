#include "build_options.hpp"

#include "appstates/SettingsState.hpp"

#include "appstates/BlacklistEditState.hpp"
#include "appstates/MainMenuState.hpp"
#include "appstates/MessageState.hpp"
#include "config/config.hpp"
#include "config/language.hpp"
#include "data/data.hpp"
#include "error.hpp"
#include "fs/fs.hpp"
#include "fslib.hpp"
#include "graphics/colors.hpp"
#include "input.hpp"
#include "keyboard/keyboard.hpp"
#include "logging/logger.hpp"
#include "strings/strings.hpp"
#include "stringutil.hpp"

#include <array>

namespace
{
    /// @brief Name of the target all "secondary" states share.
    constexpr std::string_view SECONDARY_TARGET = "SecondaryTarget";

    /// @brief This is used to place "NULL" keys in our local array
    constexpr std::string_view CONFIG_KEY_NULL = "NULL";

    /// @brief This makes it easier to work with key indexes. Anything NULL is something that is not easily toggled.
    constexpr std::array<std::string_view, 26> CONFIG_KEY_ARRAY = {CONFIG_KEY_NULL,
                                                                   CONFIG_KEY_NULL,
                                                                   config::keys::INCLUDE_DEVICE_SAVES,
                                                                   config::keys::AUTO_BACKUP_ON_RESTORE,
                                                                   config::keys::AUTO_NAME_BACKUPS,
                                                                   config::keys::AUTO_UPLOAD,
                                                                   config::keys::KEEP_LOCAL_BACKUPS,
                                                                   config::keys::USE_TITLE_IDS,
                                                                   config::keys::ENGLISH_SAFE_TITLES,
                                                                   config::keys::HOLD_FOR_DELETION,
                                                                   config::keys::HOLD_FOR_RESTORATION,
                                                                   config::keys::HOLD_FOR_OVERWRITE,
                                                                   config::keys::ONLY_LIST_MOUNTABLE,
                                                                   config::keys::LIST_ACCOUNT_SYS_SAVES,
                                                                   config::keys::ALLOW_WRITING_TO_SYSTEM,
                                                                   config::keys::EXPORT_TO_ZIP,
                                                                   config::keys::ZIP_COMPRESSION_LEVEL,
                                                                   config::keys::TITLE_SORT_TYPE,
                                                                   config::keys::JKSM_TEXT_MODE,
#ifdef __SWITCH2__
                                                                   config::keys::INTERFACE_LANGUAGE,
#else
                                                                   config::keys::FORCE_ENGLISH,
#endif
                                                                   config::keys::SHOW_DEVICE_USER,
                                                                   config::keys::SHOW_BCAT_USER,
                                                                   config::keys::SHOW_CACHE_USER,
                                                                   config::keys::SHOW_SYSTEM_USER,
                                                                   config::keys::ENABLE_TRASH_BIN,
                                                                   CONFIG_KEY_NULL};

    /// @brief These are the indexes used for case indexing.
    enum CaseIndexes
    {
        ChangeWorkDir = 0,
        EditBlacklist = 1,
        CycleZip      = 16,
        CycleSortType = 17,
        ToggleJKSM    = 18,
        CycleLanguage = 19,
        ToggleTrash   = 24,
        CycleScaling  = 25
    };

    // Keep the setting IDs stable for actions and translations while arranging the visible rows.
    constexpr auto MENU_SETTINGS = [] {
        std::array<int, CONFIG_KEY_ARRAY.size() - (JKSV_ENABLE_REMOTE ? 0 : 2)> settings{};
        size_t row{};
#ifdef __SWITCH2__
        settings[row++] = CycleLanguage;
#endif
        for (int setting = 0; setting < static_cast<int>(CONFIG_KEY_ARRAY.size()); ++setting)
        {
#ifdef __SWITCH2__
            if (setting == CycleLanguage) { continue; }
#endif
#if !JKSV_ENABLE_REMOTE
            if (setting == 5 || setting == 6) { continue; }
#endif
            settings[row++] = setting;
        }
        return settings;
    }();

#ifdef __SWITCH2__
    struct LanguageChoice
    {
        uint8_t value;
        const char *name;
    };

    constexpr std::array<LanguageChoice, config::language::COUNT> LANGUAGE_CHOICES = {{
        {config::language::SYSTEM, nullptr},
        {config::language::SIMPLIFIED_CHINESE, "简体中文"},
        {config::language::ENGLISH, "English"},
        {config::language::JAPANESE, "日本語"},
    }};

    size_t current_language_index()
    {
        const uint8_t value = config::get_by_key(config::keys::INTERFACE_LANGUAGE);
        for (size_t i = 0; i < LANGUAGE_CHOICES.size(); ++i)
        {
            if (LANGUAGE_CHOICES[i].value == value) { return i; }
        }
        return 0;
    }
#endif

} // namespace

//                      ---- Construction ----

SettingsState::SettingsState()
    : m_settingsMenu(ui::Menu::create(32, 10, 1000, 23, 555))
    , m_controlGuide(ui::ControlGuide::create(strings::get_by_name(strings::names::CONTROL_GUIDES, 3)))
    , m_renderTarget(sdl::TextureManager::load(SECONDARY_TARGET, 1080, 555, SDL_TEXTUREACCESS_TARGET))
{
    SettingsState::load_extra_strings();
    SettingsState::load_settings_menu();
}

//                      ---- Public functions ----

void SettingsState::update()
{
    const bool hasFocus     = BaseState::has_focus();
    const bool aPressed     = input::button_pressed(HidNpadButton_A);
    const bool bPressed     = input::button_pressed(HidNpadButton_B);
    const bool xPressed     = input::button_pressed(HidNpadButton_X);
    const bool minusPressed = input::button_pressed(HidNpadButton_Minus);

    m_settingsMenu->update(hasFocus);
    if (aPressed) { SettingsState::toggle_options(); }
    else if (xPressed) { SettingsState::reset_settings(); }
    else if (minusPressed) { SettingsState::create_push_description_message(); }
    else if (bPressed) { BaseState::deactivate(); }

    m_controlGuide->update(hasFocus);
}

void SettingsState::sub_update() { m_controlGuide->sub_update(); }

void SettingsState::render()
{
    const bool hasFocus = BaseState::has_focus();

    m_renderTarget->clear(colors::TRANSPARENT);
    m_settingsMenu->render(m_renderTarget, hasFocus);
    m_renderTarget->render(sdl::Texture::Null, 201, 91);
    m_controlGuide->render(sdl::Texture::Null, hasFocus);
}

//                      ---- Private functions ----

void SettingsState::load_settings_menu()
{
    for (const int setting : MENU_SETTINGS)
    {
        std::string option = format_option(setting);
        m_settingsMenu->add_option(option);
    }
}

void SettingsState::load_extra_strings()
{
    const char *onOff{}, *sortType{};
    for (int i = 0; (onOff = strings::get_by_name(strings::names::ON_OFF, i)); i++) { m_onOff[i] = onOff; }
    for (int i = 0; (sortType = strings::get_by_name(strings::names::SORT_TYPES, i)); i++) { m_sortTypes[i] = sortType; }
}

void SettingsState::update_menu_options()
{
    for (size_t row = 0; row < MENU_SETTINGS.size(); ++row)
    {
        m_settingsMenu->edit_option(row, format_option(MENU_SETTINGS[row]));
    }
}

std::string SettingsState::format_option(int setting)
{
#ifdef __SWITCH2__
    if (setting == CaseIndexes::CycleLanguage)
    {
        const auto &choice = LANGUAGE_CHOICES[current_language_index()];
        const char *name = choice.name ? choice.name : strings::get_by_name(strings::names::INTERFACE_LANGUAGE, 2);
        const char *format = strings::get_by_name(strings::names::INTERFACE_LANGUAGE, 0);
        // JKSV's bright red (#FF4444) marker works in both ordinary rows and the selected text scroller.
        return "^" + stringutil::get_formatted_string(format, name) + "^";
    }
#endif

    const char *format = strings::get_by_name(strings::names::SETTINGS_MENU, setting);
    if (setting == CaseIndexes::ChangeWorkDir || setting == CaseIndexes::EditBlacklist) { return format; }
    if (setting == CaseIndexes::CycleScaling)
    {
        return stringutil::get_formatted_string(format, config::get_animation_scaling());
    }

    const uint8_t value = config::get_by_key(CONFIG_KEY_ARRAY[setting]);
    if (setting == CaseIndexes::CycleZip) { return stringutil::get_formatted_string(format, value); }
    if (setting == CaseIndexes::CycleSortType)
    {
        return stringutil::get_formatted_string(format, get_sort_type_text(value));
    }
    return stringutil::get_formatted_string(format, get_status_text(value));
}

void SettingsState::change_working_directory()
{
    const int popTicks           = ui::PopMessageManager::DEFAULT_TICKS;
    const char *inputHeader      = strings::get_by_name(strings::names::KEYBOARD, 2);
    const char *popSuccessFormat = strings::get_by_name(strings::names::SETTINGS_POPS, 1);
    const char *popFailed        = strings::get_by_name(strings::names::SETTINGS_POPS, 2);

    std::array<char, FS_MAX_PATH> pathBuffer = {0};
    const fslib::Path oldPath                = config::get_working_directory();

    const bool input =
        keyboard::get_input(SwkbdType_Normal, oldPath.string().c_str(), inputHeader, pathBuffer.data(), FS_MAX_PATH);
    if (!input) { return; }

    const fslib::Path newPath{pathBuffer.data()};
    if (!newPath.is_valid())
    {
        ui::PopMessageManager::push_message(popTicks, popFailed);
        return;
    }

    const bool exists = fslib::directory_exists(newPath);
    bool moved{};
    if (exists)
    {
        moved = fs::move_directory_recursively(oldPath, newPath);
        error::fslib(fslib::delete_directory_recursively(oldPath));
    }
    else { moved = fslib::rename_directory(oldPath, newPath); }

    if (!moved)
    {
        ui::PopMessageManager::push_message(popTicks, popFailed);
        return;
    }

    // Since the path was validated before, this shouldn't need to be checked.
    config::set_working_directory(newPath);

    const std::string newPathString = newPath.string();
    std::string popMessage          = stringutil::get_formatted_string(popSuccessFormat, newPathString.c_str());
    ui::PopMessageManager::push_message(popTicks, popMessage);
}

void SettingsState::create_push_blacklist_edit()
{
    const bool isEmpty = config::blacklist_is_empty();
    if (isEmpty)
    {
        const int popTicks   = ui::PopMessageManager::DEFAULT_TICKS;
        const char *popEmpty = strings::get_by_name(strings::names::SETTINGS_POPS, 0);
        ui::PopMessageManager::push_message(popTicks, popEmpty);
        return;
    }

    BlacklistEditState::create_and_push();
}

void SettingsState::toggle_options()
{
    const int selected = MENU_SETTINGS[m_settingsMenu->get_selected()];

    switch (selected)
    {
        case CaseIndexes::ChangeWorkDir: SettingsState::change_working_directory(); break;
        case CaseIndexes::EditBlacklist: SettingsState::create_push_blacklist_edit(); break;
        case CaseIndexes::CycleZip:      SettingsState::cycle_zip_level(); break;
        case CaseIndexes::CycleSortType: SettingsState::cycle_sort_type(); break;
        case CaseIndexes::ToggleJKSM:    SettingsState::toggle_jksm_mode(); break;
#ifdef __SWITCH2__
        case CaseIndexes::CycleLanguage: SettingsState::cycle_interface_language(); break;
#endif
        case CaseIndexes::ToggleTrash:   SettingsState::toggle_trash_folder(); break;
        case CaseIndexes::CycleScaling:  SettingsState::cycle_anim_scaling(); break;
        default:                         config::toggle_by_key(CONFIG_KEY_ARRAY[selected]); break;
    }

    SettingsState::update_menu_options();
}

void SettingsState::reset_settings()
{
    config::reset_to_default();
    SettingsState::update_menu_options();
}

void SettingsState::create_push_description_message()
{
    const int selected = MENU_SETTINGS[m_settingsMenu->get_selected()];
    const char *description;
#ifdef __SWITCH2__
    if (selected == CaseIndexes::CycleLanguage)
    {
        description = strings::get_by_name(strings::names::INTERFACE_LANGUAGE, 1);
    }
    else
#endif
    {
        description = strings::get_by_name(strings::names::SETTINGS_DESCRIPTIONS, selected);
    }

    MessageState::create_push_fade(description);
}

void SettingsState::cycle_zip_level()
{
    uint8_t zipLevel = config::get_by_key(config::keys::ZIP_COMPRESSION_LEVEL);
    if (++zipLevel % 10 == 0) { zipLevel = 0; }

    config::set_by_key(config::keys::ZIP_COMPRESSION_LEVEL, zipLevel);
}

void SettingsState::cycle_sort_type()
{
    uint8_t sortType = config::get_by_key(config::keys::TITLE_SORT_TYPE);
    if (++sortType % 3 == 0) { sortType = 0; }
    config::set_by_key(config::keys::TITLE_SORT_TYPE, sortType);

    data::UserList users{};
    data::get_users(users);
    for (data::User *user : users) { user->sort_data(); }

    MainMenuState::refresh_view_states();
}

#ifdef __SWITCH2__
void SettingsState::cycle_interface_language()
{
    const size_t next = (current_language_index() + 1) % LANGUAGE_CHOICES.size();
    config::set_by_key(config::keys::INTERFACE_LANGUAGE, LANGUAGE_CHOICES[next].value);
    config::save();
}
#endif

void SettingsState::toggle_jksm_mode()
{
    config::toggle_by_key(config::keys::JKSM_TEXT_MODE);

    MainMenuState::initialize_view_states();
}

void SettingsState::toggle_trash_folder()
{
    const bool trashEnabled = config::get_by_key(config::keys::ENABLE_TRASH_BIN);
    const fslib::Path trashPath{config::get_working_directory() / "_TRASH_"};
    config::toggle_by_key(config::keys::ENABLE_TRASH_BIN);

    if (trashEnabled) { error::fslib(fslib::delete_directory_recursively(trashPath)); }
    else { error::fslib(fslib::create_directory(trashPath)); }
}

void SettingsState::cycle_anim_scaling()
{
    double scaling = config::get_animation_scaling();
    if ((scaling += 0.25f) > 4.0f) { scaling = 1.0f; }

    config::set_animation_scaling(scaling);
    ui::Transition::update_scaling();
}

const char *SettingsState::get_status_text(uint8_t value)
{
    if (value > 1) { return nullptr; }

    return m_onOff[value];
}

const char *SettingsState::get_sort_type_text(uint8_t value)
{
    if (value > 2) { return nullptr; }

    return m_sortTypes[value];
}
