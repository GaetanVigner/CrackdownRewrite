#include <cstdint>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <string_view>

#include "check.h"
#include "keybinds.h"

using namespace crackdown;

namespace {

std::string ReadSource(const char* name) {
  std::ifstream in(std::string(CRACKDOWN_SRC_DIR) + "/" + name, std::ios::binary);
  std::ostringstream text;
  text << in.rdbuf();
  return text.str();
}

bool Has(const std::string& text, const char* needle) {
  return text.find(needle) != std::string::npos;
}

void TestSources() {
  const std::string app = ReadSource("crackdown_app.h");
  CHECK(Has(app, "SetDeviceAssignment(std::make_unique<rex::input::SharedAssignment>())"));
}

void TestKeyboardToggle() {
  const std::string config = check::ReadText(std::string(CRACKDOWN_SRC_DIR) + "/../config/crackdown.toml");
  CHECK(Has(config, "mnk_mouse = true"));
  CHECK(Has(config, "keybind_right_trigger = \"E,O,LMB\""));
  CHECK(Has(config, "keybind_left_trigger = \"Q,I,RMB\""));
}

void TestHotkeySeparation() {
  CHECK(Has(ReadSource("cheat_menu_key.h"), "VirtualKey::kF10"));
  CHECK(Has(ReadSource("window_host.cpp"), "VirtualKey::kF11"));
  CHECK(Has(ReadSource("crackdown_app.h"), "CreateAchievementsOverlay"));
  for (const char* file : {"cheat_menu_key.h", "achievements_overlay.cpp", "crackdown_app.h"}) {
    CHECK(!Has(ReadSource(file), "mnk_mode"));
  }
}

}  // namespace

using rex::ui::VirtualKey;

VirtualKey ParseTestKey(std::string_view name) {
  static const std::map<std::string_view, VirtualKey> kKeys = {
      {"X", VirtualKey::kX},     {"Z", VirtualKey::kZ},   {"P", VirtualKey::kP},
      {"Tab", VirtualKey::kTab}, {"Up", VirtualKey::kUp}, {"Return", VirtualKey::kReturn}};
  const auto found = kKeys.find(name);
  return found == kKeys.end() ? VirtualKey::kNone : found->second;
}

bool ReleasesCapture(VirtualKey key, const std::map<std::string, std::string>& binds, KeyModifiers held = {}) {
  return IsMenuIntentKey(
      key, held, [&](std::string_view name) { return binds.at(std::string(name)); }, ParseTestKey);
}

// Capture follows the Start and Back bindings, not fixed physical keys. The defaults are the runtime's: crackdown.toml
// sets neither.
void TestMenuIntentFollowsBindings() {
  const std::map<std::string, std::string> defaults = {{"keybind_start", "X,Return"}, {"keybind_back", "Z,Tab"}};
  for (const VirtualKey key : {VirtualKey::kEscape, VirtualKey::kX, VirtualKey::kReturn, VirtualKey::kZ,
                               VirtualKey::kTab}) {
    CHECK(ReleasesCapture(key, defaults));
  }
  CHECK(!ReleasesCapture(VirtualKey::kP, defaults));
  CHECK(!ReleasesCapture(VirtualKey::kX, defaults, {.shift = true}));

  const std::map<std::string, std::string> remapped = {{"keybind_start", "P"}, {"keybind_back", "Shift+Up"}};
  CHECK(!ReleasesCapture(VirtualKey::kX, remapped));
  CHECK(!ReleasesCapture(VirtualKey::kZ, remapped));
  CHECK(ReleasesCapture(VirtualKey::kP, remapped));
  CHECK(ReleasesCapture(VirtualKey::kUp, remapped, {.shift = true}));
  CHECK(!ReleasesCapture(VirtualKey::kUp, remapped));
  CHECK(ReleasesCapture(VirtualKey::kEscape, remapped));

  const std::map<std::string, std::string> unbound = {{"keybind_start", ""}, {"keybind_back", ""}};
  CHECK(ReleasesCapture(VirtualKey::kEscape, unbound));
  CHECK(!ReleasesCapture(VirtualKey::kX, unbound));

  const std::string host = ReadSource("window_host.cpp");
  CHECK(Has(host, "crackdown::IsMenuIntentKey("));
  CHECK(!Has(host, "case rex::ui::VirtualKey::kX:"));
}

int main() {
  TestMenuIntentFollowsBindings();
  TestSources();
  TestKeyboardToggle();
  TestHotkeySeparation();
  return check::Finish("keyboard_tests");
}
