// From TRG Launcher 1.1.0 (MIT, TekRantGaming), src/platform.cpp: the three file calls settings.cpp makes.
#pragma once

#include <cstdio>
#include <filesystem>
#include <string>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace trg {

#if defined(_WIN32)
inline std::wstring Widen(const std::string& s) {
  if (s.empty()) return {};
  const int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), int(s.size()), nullptr, 0);
  std::wstring w(size_t(n), L'\0');
  MultiByteToWideChar(CP_UTF8, 0, s.c_str(), int(s.size()), w.data(), n);
  return w;
}
#endif

// fopen with UTF-8 paths on Windows.
inline FILE* OpenFile(const std::string& utf8_path, const char* mode) {
#if defined(_WIN32)
  return _wfopen(Widen(utf8_path).c_str(), Widen(mode).c_str());
#else
  return fopen(utf8_path.c_str(), mode);
#endif
}

inline bool RemoveFile(const std::string& utf8_path) {
  std::error_code ec;
  return std::filesystem::remove(std::filesystem::u8path(utf8_path), ec);
}

// Rename over an existing file.
inline bool MoveFileOver(const std::string& from, const std::string& to) {
#if defined(_WIN32)
  return MoveFileExW(Widen(from).c_str(), Widen(to).c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
  return rename(from.c_str(), to.c_str()) == 0;
#endif
}

}  // namespace trg
