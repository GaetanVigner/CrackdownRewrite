#include <atomic>
#include <filesystem>
#include <string>
#include <system_error>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/runtime.h>

#include "guest_hooks.h"
#include "guest_layout.h"
#include "language_setting.h"
#include "settings.h"

namespace {

bool HasLocaleFiles(const char* key) {
  const rex::Runtime* runtime = rex::Runtime::instance();
  std::error_code ec;
  return runtime && std::filesystem::is_directory(runtime->game_data_root() / "Local" / key, ec);
}

}  // namespace

// A language the player set replaces the index of every caller. Without one, only the console path (D:\language.ini
// absent) is substituted, so a disc with that file keeps its own.
void crackdown::hooks::ApplyLanguage(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  const std::string value = REXCVAR_GET(crackdown_language);
  const bool set_by_player = rex::cvar::GetFlagSource("crackdown_language") != rex::cvar::Source::kDefault;
  const bool console_path = uint32_t(ctx.lr) == crackdown::Layout().console_language_return;
  const auto [language, reason] = crackdown::DecideLanguage(set_by_player, value, console_path, HasLocaleFiles);
  if (language) {
    ctx.r3.u64 = language->title_index;
  }
  if (reason != crackdown::LanguageReason::kGuestChoice) {
    static std::atomic<bool> logged{false};
    if (!logged.exchange(true)) {
      if (language) {
        REXLOG_INFO("Language: {} ({})", language->label, language->key);
      } else if (reason == crackdown::LanguageReason::kUnknown) {
        REXLOG_WARN("Language: '{}' is not a known language; the game keeps its own", value);
      } else {
        REXLOG_WARN("Language: the game files have no Local/{} folder; the game keeps its own", value);
      }
    }
  }
  original(ctx, base);
}
