#include "check.h"
#include "settings_file.h"

using crackdown::CheckPlayerSettings;
using crackdown::SavePlayerSetting;
using crackdown::SettingsFileState;

namespace {

void TestMissingAndValid() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  CHECK(CheckPlayerSettings(file).state == SettingsFileState::kMissing);

  const std::string text = "# header\nwindow_width = 1280\nfullscreen = true\nname = \"a b\"\n";
  check::WriteText(file, text);
  const auto result = CheckPlayerSettings(file);
  CHECK(result.state == SettingsFileState::kValid);
  CHECK(check::ReadText(file) == text);
  CHECK(!std::filesystem::exists(dir.path() / "settings.toml.bak"));
}

void TestBareWordsAreDroppedAndOthersKept() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  const std::string original = "window_width = 1280\nfullscreen = on\nmonitor = 2\nvsync = off\n";
  check::WriteText(file, original);
  const auto result = CheckPlayerSettings(file);
  CHECK(result.state == SettingsFileState::kRepaired);
  CHECK(result.dropped.size() == 2);
  CHECK(check::ReadText(file) == "window_width = 1280\nmonitor = 2\n");
  CHECK(check::ReadText(result.backup) == original);
  CHECK(CheckPlayerSettings(file).state == SettingsFileState::kValid);
}

void TestCommentsTablesAndLineEndingsSurvive() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "\xEF\xBB\xBF# note\r\n[display]\r\nwidth = 1920\r\nbroken = = 3\r\nheight = 1080\r\n");
  const auto result = CheckPlayerSettings(file);
  CHECK(result.state == SettingsFileState::kRepaired);
  CHECK(check::ReadText(file) == "\xEF\xBB\xBF# note\r\n[display]\r\nwidth = 1920\r\nheight = 1080\r\n");
}

void TestUnterminatedStringIsDropped() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "a = 1\nname = \"open\nb = 2\n");
  const auto result = CheckPlayerSettings(file);
  CHECK(result.state == SettingsFileState::kRepaired);
  CHECK(check::ReadText(file) == "a = 1\nb = 2\n");
}

void TestUnrepairableFileIsQuarantinedNotDeleted() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  const std::string original = "a = 1\na = 2\n";
  check::WriteText(file, original);
  const auto result = CheckPlayerSettings(file);
  CHECK(result.state == SettingsFileState::kQuarantined);
  CHECK(!std::filesystem::exists(file));
  CHECK(check::ReadText(result.backup) == original);
}

void TestBackupsAreNotOverwritten() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "a = on\n");
  const auto first = CheckPlayerSettings(file);
  check::WriteText(file, "b = off\n");
  const auto second = CheckPlayerSettings(file);
  CHECK(first.backup != second.backup);
  CHECK(check::ReadText(first.backup) == "a = on\n");
  CHECK(check::ReadText(second.backup) == "b = off\n");
}

void TestUnreadableFileIsLeftAlone() {
  check::TempDir dir;
  const auto folder = dir.path() / "settings.toml";
  std::filesystem::create_directories(folder);
  const auto result = CheckPlayerSettings(folder);
  CHECK(result.state == SettingsFileState::kUnreadable);
  CHECK(std::filesystem::is_directory(folder));
}

void TestAtomicWrite() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  std::string error;
  CHECK(crackdown::WriteFileAtomic(file, "x = 1\n", &error));
  CHECK(crackdown::WriteFileAtomic(file, "x = 2\n", &error));
  CHECK(check::ReadText(file) == "x = 2\n");
  CHECK(!std::filesystem::exists(dir.path() / "settings.toml.tmp"));
  CHECK(!crackdown::WriteFileAtomic(dir.path() / "missing" / "settings.toml", "x", &error));
  CHECK(!error.empty());
}

}  // namespace

// The written file must still parse, and the key must be there once.
void CheckSetOnce(const std::filesystem::path& file, const char* key) {
  CHECK(CheckPlayerSettings(file).state == SettingsFileState::kValid);
  const std::string text = check::ReadText(file);
  size_t count = 0;
  for (size_t at = text.find(std::string(key) + " ="); at != std::string::npos;
       at = text.find(std::string(key) + " =", at + 1)) {
    ++count;
  }
  CHECK(count == 1);
}

void TestSaveCreatesTheFile() {
  check::TempDir dir;
  const auto file = dir.path() / "user" / "settings.toml";
  CHECK(SavePlayerSetting(file, "fullscreen", "true"));
  const std::string text = check::ReadText(file);
  CHECK(text.starts_with("# Crackdown player settings.\n"));
  CHECK(text.ends_with("\nfullscreen = true\n"));
  CheckSetOnce(file, "fullscreen");
}

void TestSaveReplacesInPlaceAndKeepsTheRest() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "# mine\nwindow_width = 1280\nfullscreen=false # was windowed\nmonitor = 2\n");
  CHECK(SavePlayerSetting(file, "fullscreen", "true"));
  CHECK(check::ReadText(file) == "# mine\nwindow_width = 1280\nfullscreen = true\nmonitor = 2\n");
  CHECK(SavePlayerSetting(file, "fullscreen", "false"));
  CHECK(check::ReadText(file) == "# mine\nwindow_width = 1280\nfullscreen = false\nmonitor = 2\n");
  CheckSetOnce(file, "fullscreen");
}

void TestSaveAppendsAndKeepsLineEndings() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "\xEF\xBB\xBF# note\r\nwindow_width = 1280");
  CHECK(SavePlayerSetting(file, "fullscreen", "true"));
  CHECK(check::ReadText(file) == "\xEF\xBB\xBF# note\r\nwindow_width = 1280\r\nfullscreen = true\r\n");
  CHECK(SavePlayerSetting(file, "window_width", "1920"));
  CHECK(check::ReadText(file) == "\xEF\xBB\xBF# note\r\nwindow_width = 1920\r\nfullscreen = true\r\n");
}

void TestSaveRemovesDuplicatesAndStaysOutOfTables() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "fullscreen = false\nmonitor = 1\nfullscreen = false\n[display]\nfullscreen = 3\n");
  CHECK(SavePlayerSetting(file, "fullscreen", "true"));
  CHECK(check::ReadText(file) == "fullscreen = true\nmonitor = 1\n[display]\nfullscreen = 3\n");
  CHECK(SavePlayerSetting(file, "window_width", "1280"));
  CHECK(check::ReadText(file) ==
        "fullscreen = true\nmonitor = 1\nwindow_width = 1280\n[display]\nfullscreen = 3\n");
  CHECK(CheckPlayerSettings(file).state == SettingsFileState::kValid);
}

void TestSaveFindsTheKeyAfterAByteOrderMark() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "\xEF\xBB\xBF" "fullscreen = false\nmonitor = 1\n");
  CHECK(SavePlayerSetting(file, "fullscreen", "true"));
  CHECK(check::ReadText(file) == "\xEF\xBB\xBF" "fullscreen = true\nmonitor = 1\n");
  CheckSetOnce(file, "fullscreen");
}

void TestSaveLeavesSimilarKeysAndCommentsAlone() {
  check::TempDir dir;
  const auto file = dir.path() / "settings.toml";
  check::WriteText(file, "# fullscreen = false\nfullscreen_mode = 2\n");
  CHECK(SavePlayerSetting(file, "fullscreen", "true"));
  CHECK(check::ReadText(file) == "# fullscreen = false\nfullscreen_mode = 2\nfullscreen = true\n");
  CHECK(SavePlayerSetting(file, "crackdown_language", "\"fr-FR\""));
  CheckSetOnce(file, "crackdown_language");
}

int main() {
  TestMissingAndValid();
  TestBareWordsAreDroppedAndOthersKept();
  TestCommentsTablesAndLineEndingsSurvive();
  TestUnterminatedStringIsDropped();
  TestUnrepairableFileIsQuarantinedNotDeleted();
  TestBackupsAreNotOverwritten();
  TestUnreadableFileIsLeftAlone();
  TestAtomicWrite();
  TestSaveCreatesTheFile();
  TestSaveReplacesInPlaceAndKeepsTheRest();
  TestSaveAppendsAndKeepsLineEndings();
  TestSaveRemovesDuplicatesAndStaysOutOfTables();
  TestSaveLeavesSimilarKeysAndCommentsAlone();
  TestSaveFindsTheKeyAfterAByteOrderMark();
  return check::Finish("settings_file_tests");
}
