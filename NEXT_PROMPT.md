# Where we are, and the next prompt

Updated 2026-12-14, 16:20. Project: Echo GPPC for SAPI 5 (Windows). Session: the
fixes of audit findings W1, W2 and W7, version 1.0.1. The session is finished.

## Where we are

Version 1.0.1, a test build, is fixed, built, tested, published and installed on the
owner's PC:

- Repository: <https://github.com/joshknnd1982/echogppc-sapi5>, branch `main`, commit
  61fb30a ("Fix saved Monotone, Compressed and Raw being ignored; version 1.0.1"),
  then the commit that holds this file.
- Test build (a pre-release, tag `v1.0.1` on 61fb30a):
  <https://github.com/joshknnd1982/echogppc-sapi5/releases/tag/v1.0.1>
  with `EchoGPPC_SAPI5_Setup.exe`, `checksums_test_1.0.1.txt` and `CHANGELOG-1.0.1.md`.
  SHA-256 of the installer:
  CD3F28046D01C67FF6B5ADA24B25178B0FDC86F5EA96204BB3343292AAEBF35D.
- Version 1.0.0 is still the release GitHub marks "Latest".
- The owner ran the 1.0.1 installer on his PC on 2026-12-14 at 16:11. It is installed.

The working copy is `C:\Users\joshk\OneDrive\dev\sapivoice\upstream-echogppc-sapi5`.
The owner has no other copy of this repository under `C:\Users\joshk\OneDrive\dev`.
The audit is in `C:\Users\joshk\OneDrive\dev\sapivoice\echogppc-android\AUDIT.md`
(sections W1 to W9).

## What this session did

1. W1 (the important one). `src/echo_settings.cpp`, `parse_ini`: a value now ends at
   the first `;`. Before, the note the settings program writes after each value
   (`Monotone=1          ; 0 or 1`) was read as part of the value, so Monotone,
   Compressed and Raw were saved and then read back as off, by the engine and by the
   settings program. Files that 1.0.0 saved work as they are.
2. W2. `CREDITS.md` links to <https://github.com/jaybird110127/echotalk>. The old
   address was in no other file.
3. W7. `.gitattributes`: the line `* text=auto` is first. `git check-attr text
   bin/textalker.ram.bin` answers `unset` (it was `auto`). No file's content changed.
4. New: `src/settings_selftest.cpp` (the program `EchoGPPCSettingsTest.exe`, in the
   build, not in the installer) and `tools/check_saved_settings.py`.
5. New: `CHANGELOG.md`, linked from the top of the README, put beside the program by
   the installer, with a Start menu entry. Version 1.0.1 in `CMakeLists.txt` and
   `installer/echogppc.iss`.

## What was run, and what was not

Run on the owner's PC (Windows 11, 64-bit; Visual Studio Build Tools 2022, CMake 4.4.2,
Inno Setup 6), all passed:

- Before the fix, on the installed 1.0.0: Monotone, Compressed and Raw written with
  the settings program's note gave the same audio as off; written without the note
  they gave different audio.
- `EchoGPPCSettingsTest.exe`, 32-bit and 64-bit: 32 checks pass. Built against the
  code of 41abd07 (before the fix) the same program fails 11 of them.
- `python tools\check_saved_settings.py x64` and `x86`: each of the three switches,
  saved off and on by `save_settings()`, gives different audio through the new engine.
  The audio checksums equal those of 1.0.0 for the defaults and for each switch
  written by hand, so nothing else in the sound changed.
- The settings program of 1.0.0 and of 1.0.1, driven by window messages (minimized):
  tick Monotone and Compressed, close, open again. 1.0.0 shows the boxes empty, 1.0.1
  shows them ticked.
- The self-test (`EchoGPPCTest --wav`) and the stress test (`--stress 4`) on the new
  32-bit and 64-bit engines, before installing (through the registration-free copy
  that `check_saved_settings.py` makes) and after installing.
- `build_all.bat`: both builds with no compiler warning, the staged `output\` folder
  and the installer.
- After the owner's install: every installed file has the SHA-256 of the tested build,
  both engines are registered (32-bit and 64-bit view), Windows lists version 1.0.1,
  the Start menu has the changelog entry, no file waits for a restart, the installed
  engines obey the three saved switches, and `tools\check_settings.py x64` and `x86`
  say "Every setting changed the rendered audio."
- The release: `release_notes.py --check 1.0.1` and `--verify-release` pass; the
  installer downloaded from GitHub has the same SHA-256 as the one that was installed.

Not run:

- Nobody has listened to 1.0.1. Every check compares recordings by program.
- Not tried with NVDA, JAWS or Narrator speaking through the engine.
- Not installed on a second PC, on Windows 10 or on a 32-bit Windows. Uninstalling
  was not tried. An install while a program holds the engine (the restart case) was
  not tried.
- `tools\check_config_ui.py`, `check_installer_a11y.py`, `check_msaa.py` and
  `render_samples.py` were not run. `check_config_ui.py` opens windows, speaks aloud
  and opens the log folder, which would have disturbed the owner at the keyboard.

## Decisions made automatically

- The version is 1.0.1: a build that only fixes faults.
- It is published as a pre-release marked "test build" (rule 0.37), because the agent
  built the installer and nobody has listened to it. A full release waits for the
  owner's word.
- W1 is fixed where the file is read, not where it is written, so files saved by
  1.0.0 work unchanged. The one value that could hold a `;` of its own is `Voice=` in
  `[General]` when a ROM pair has `;` in its file name; only the settings program reads
  it, to remember the voice shown last, and that voice's own section still works.
- `CHANGELOG.md` goes into the installer with a Start menu entry (rules 0.29 and 0.39).
  `.gitattributes` keeps it with LF line ends, because `release_notes.py --check`
  refuses CRLF.
- `tools\check_settings.py` and `tools\check_config_ui.py` were left as they are
  (finding W8 is not fixed); the README now warns that they overwrite the real
  settings file.
- The installer was checked by the owner's own install, at his request. It needs
  administrator rights, so the agent cannot install it silently.

## For the next agent on this PC

- Build from PowerShell with `cmd /c ".\build_all.bat"` in the repository folder.
  A bare `build_all.bat` is not found by `cmd` in this environment.
- The Claude desktop app gives the agent a private copy of `%APPDATA%\EchoGPPC` and
  `%LOCALAPPDATA%\EchoGPPC` (under `%LOCALAPPDATA%\Packages\Claude_...\LocalCache`;
  lesson B-T194 in `fixesforgames`). Tests started by the agent read and write that
  copy, not the owner's real settings file. The real file is only seen from the app's
  Terminal panel. On 2026-12-14 the real file had Monotone, Compressed and Raw off for
  both voices.
- `tools\check_saved_settings.py` tests the build tree without administrator rights,
  but some version of Echo GPPC must be installed.

## Owner-needed items

1. Listen to 1.0.1. Open "Echo GPPC Configuration" from the Start menu, tick
   "Monotone", press "Speak test" (the voice should be flat), close the program, open
   it again (the box should still be ticked), then clear the box. Do the same with
   "Compressed speech". Recommended answer: do this before anything else, it takes
   two minutes.
2. Should 1.0.1 become the full release that GitHub marks "Latest"? Recommended
   answer: yes, once it sounds right. The agent then runs
   `gh release edit v1.0.1 -R joshknnd1982/echogppc-sapi5 --prerelease=false --latest --title "Echo GPPC SAPI5 1.0.1"`.

## What comes next

The other findings of the audit: W3 (say which EchoTalk commit the DLL files were
built from, and how), W4 (a failed save is forgotten), W5 (the status line of the
settings program may not be spoken; needs the owner with NVDA), W6 (log files are
never removed; this PC has several thousand), W8 (two test scripts overwrite the
real settings) and W9 (smaller points). Each with its test and its CHANGELOG item,
as version 1.0.2.

Recommended model: Opus 5.5 (Tier 3). Reason: this code is loaded into screen readers
and goes to a public release, and W5 and W6 need design judgment.
Recommended effort: high. Reason: each fix is small, but a silent mistake would reach
users; raise it only if a check fails twice.
Start a fresh session.

```
Follow C:\Users\joshk\OneDrive\dev\AGENTS.md and its parts. Project: Echo GPPC for
SAPI 5 (Windows), folder C:\Users\joshk\OneDrive\dev\sapivoice\upstream-echogppc-sapi5,
its origin is joshknnd1982/echogppc-sapi5, branch main. Read NEXT_PROMPT.md and
CHANGELOG.md in that folder, and sections W3 to W9 of
C:\Users\joshk\OneDrive\dev\sapivoice\echogppc-android\AUDIT.md. Do not change the
echogppc-android folder. First read the comments on the repository's issues and ask me
whether I have listened to version 1.0.1 and whether it should become the full release.
Then fix findings W4, W6, W8 and W9, and W3 and W5 as far as you can without me:
confirm each in the code before you change it, prove each fix by running something,
add a CHANGELOG item with "How to test" for each under "## Unreleased (since 1.0.1)",
run build_all.bat (from PowerShell: cmd /c ".\build_all.bat"),
build_x64\bin\Release\EchoGPPCSettingsTest.exe and
python tools\check_saved_settings.py x64 and x86, commit and push to main without a
force push, and rewrite NEXT_PROMPT.md. Build no installer and make no release unless
I ask. Say at the end what was run and what was not.
```
