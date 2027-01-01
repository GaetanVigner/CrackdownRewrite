#pragma once

#include <cstdint>
#include <string_view>

namespace crackdown {

// title_index is the position of the locale in the title's own locale table, which names the Local folder.
struct GameLanguage {
  const char* key;
  const char* label;
  uint32_t title_index;
};

inline constexpr GameLanguage kGameLanguages[] = {
    {"en-US", "English", 0},
    {"fr-FR", "French", 1},
    {"de-DE", "German", 3},
    {"it-IT", "Italian", 2},
    {"es-ES", "Spanish (Spain)", 4},
    {"es-LA", "Spanish (Latin America)", 5},
    {"cs-CZ", "Czech", 6},
    {"pl-PL", "Polish", 7},
    {"hu-HU", "Hungarian", 8},
    {"ja-JP", "Japanese", 9},
};

// Null for a value that names no language.
constexpr const GameLanguage* FindLanguage(std::string_view key) {
  for (const GameLanguage& language : kGameLanguages) {
    if (key == language.key) {
      return &language;
    }
  }
  return nullptr;
}

// An unknown value selects English.
constexpr const GameLanguage& LanguageFor(std::string_view key) {
  const GameLanguage* language = FindLanguage(key);
  return language ? *language : kGameLanguages[0];
}

enum class LanguageReason {
  kGuestChoice,   // Not set by the player: the guest keeps its own index.
  kDefault,       // Not set by the player, console language path: the cvar's default.
  kPlayerChoice,  // Set by the player.
  kUnknown,       // Set by the player to a value that names no language.
  kMissingFiles,  // Set by the player to a language whose Local folder is absent.
};

struct LanguageDecision {
  const GameLanguage* language;  // Null: leave the guest's index alone.
  LanguageReason reason;
};

// A value the player set applies to every caller; otherwise only the console language path is substituted.
// has_files takes a locale key and is asked only for a known language the player set.
template <typename HasFiles>
constexpr LanguageDecision DecideLanguage(bool set_by_player, std::string_view value, bool console_path,
                                          HasFiles&& has_files) {
  if (!set_by_player) {
    if (console_path) {
      return {&LanguageFor(value), LanguageReason::kDefault};
    }
    return {nullptr, LanguageReason::kGuestChoice};
  }
  const GameLanguage* language = FindLanguage(value);
  if (!language) {
    return {nullptr, LanguageReason::kUnknown};
  }
  if (!has_files(language->key)) {
    return {nullptr, LanguageReason::kMissingFiles};
  }
  return {language, LanguageReason::kPlayerChoice};
}

}  // namespace crackdown
