Crackdown (Xbox 360) - PC port, version @VERSION@
==================================================

This is an unofficial recompiled port. It does NOT include the game. You need
your own copy of Crackdown for Xbox 360 (disc image or extracted files).

First start
-----------
1. Put your copy of the game in the "game" folder next to crackdown.exe: either
   activate it with your disc in Any360Launcher, which checks and copies the
   files, or copy the extracted disc files there yourself.
2. Start crackdown.exe, or start it from Any360Launcher, which also sets the
   options (resolution scale, frame rate, anti-aliasing, controls).

Without usable game files the program says what is missing and exits.

Where your data lives
---------------------
  game\        game files
  user_data\   saves, profile, cache, DLC, the title update and settings.toml
  logs\        log files

Everything is kept next to crackdown.exe. If that folder is read-only, the
program uses a per-user folder and says so in its log. Delete
user_data\settings.toml to reset your settings; a damaged settings file is
set aside as settings.toml.invalid and replaced automatically.

Settings
--------
user_data\settings.toml holds your settings, as key = value lines that
override crackdown.toml. Any360Launcher passes the options it offers as
command-line arguments instead. Keyboard and mouse play is mnk_mode = true;
the mouse sensitivity is mnk_sensitivity.

DLC and Title Update 6 already installed in user_data keep working. This
package has no installer for new ones.

Keys
----
  F11    toggle fullscreen / windowed
  F2     show or hide the frame counter
  F7     achievements
  F10    cheats menu (its changes last for this session)

Xbox controllers keep working.

Needs
-----
Windows 10 or 11 (64-bit), a GPU with Direct3D 12 support and the Microsoft
Visual C++ 2015-2022 Redistributable (x64). On laptops with two GPUs the
high-performance one is preferred.

Known issue
-----------
Background music may occasionally stop during gameplay while sound effects and
voices continue.

Licenses
--------
See LICENSE and the licenses folder. Crackdown is the property of its owners.
