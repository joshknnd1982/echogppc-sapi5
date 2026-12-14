# Where we are, and the next prompt

Updated 2026-12-14, 17:20. Project: Echo GPPC for SAPI 5 (Windows). Last prompt: the
owner asked that every release be a full release and easy to find and download. For
this repository that meant a Download section in the README and a pointer to the
Android version; the release itself was already a full release. The prompt is
finished.

## Where we are

Version 1.0.1 is the full release, the one GitHub marks "Latest":

- Release: <https://github.com/joshknnd1982/echogppc-sapi5/releases/tag/v1.0.1>
  with `EchoGPPC_SAPI5_Setup.exe`, `checksums_1.0.1.txt` and `CHANGELOG-1.0.1.md`.
  SHA-256 of the installer:
  CD3F28046D01C67FF6B5ADA24B25178B0FDC86F5EA96204BB3343292AAEBF35D.
- Direct link that always gives the newest installer (the README uses it):
  <https://github.com/joshknnd1982/echogppc-sapi5/releases/latest/download/EchoGPPC_SAPI5_Setup.exe>.
  It works as long as every release names its installer `EchoGPPC_SAPI5_Setup.exe`.
- Version 1.0.0 is also a full release, older, with two sample recordings.
- Repository: <https://github.com/joshknnd1982/echogppc-sapi5>, branch `main`. The tag
  `v1.0.1` is on 61fb30a.
- Version 1.0.1 is installed on the owner's PC. He listened to it on 2026-12-14 and
  said "Sounds right, release".

The working copy is `C:\Users\joshk\OneDrive\dev\sapivoice\upstream-echogppc-sapi5`.
The audit is in `C:\Users\joshk\OneDrive\dev\sapivoice\echogppc-android\AUDIT.md`
(sections W1 to W9; W1, W2 and W7 are fixed in 1.0.1).

## What the last prompt did

- `README.md`: a Download section at the top, with the direct link of the installer,
  the page of the newest release, all releases, the changelog, the Android version
  (Echo GPPC for Android) and the owner's other speech engines (Keynote Gold,
  Infovox 230 Reborn). The old sentence that pointed to the Releases page is part of
  it now.
- The notes of release 1.0.1 end with a short section "Echo on Android" that links
  Echo GPPC for Android. Nothing else in the notes changed, and no file of the
  release changed.
- The repository's website field on GitHub points at the newest release, and the
  repository's topics are as before.
- No code changed, so `CHANGELOG.md` has no new item (a change of the README alone
  needs none, rule 0.39).

## What was run, and what was not

Run, all passed:

- `release_notes.py --game . --check 1.0.1` and `1.0.1 --verify-release --repo
  joshknnd1982/echogppc-sapi5` after the notes were changed.
- Every link of the new Download section was fetched after the push: each answered
  with the page or the file (the installer with its full size).

Not run: nothing was built and no test of the engine was run; nothing in the engine
changed. What 1.0.1 itself was tested with is in its `CHANGELOG.md` section and in the
release notes.

## Decisions made automatically

- Every release of this repository is a full release from now on (the owner,
  2026-12-14: "I want everything to be a full release. ... I'll fix bugs later.").
  This replaces the "pre-release first" step of rule 0.37 for this repository.
- The installer keeps the name `EchoGPPC_SAPI5_Setup.exe` in every release, so that
  the README's direct link keeps working.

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
- The release notes are made by
  `C:\Users\joshk\OneDrive\dev\games\collegefootball\game\tools\release_notes.py`
  with `--game <this folder>`.

## Owner-needed items

None now. In the next session, finding W5 needs the owner once: whether NVDA speaks
the settings program's status line ("Saved. The change applies to the next ...").

## What comes next

The other findings of the audit: W3 (say which EchoTalk commit the DLL files were
built from, and how), W4 (a failed save is forgotten), W5 (the status line of the
settings program may not be spoken; needs the owner with NVDA), W6 (log files are
never removed; this PC has several thousand), W8 (two test scripts overwrite the
real settings) and W9 (smaller points). Each with its test and its CHANGELOG item,
as version 1.0.2, published as a full release.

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
echogppc-android folder. Version 1.0.1 is released. First read the comments on the
repository's issues. Then fix findings W4, W6, W8 and W9, and W3 and W5 as far as you
can without me: confirm each in the code before you change it, prove each fix by
running something, add a CHANGELOG item with "How to test" for each under
"## Unreleased (since 1.0.1)", run build_all.bat (from PowerShell:
cmd /c ".\build_all.bat"), build_x64\bin\Release\EchoGPPCSettingsTest.exe and
python tools\check_saved_settings.py x64 and x86, commit and push to main without a
force push, and rewrite NEXT_PROMPT.md. Build no installer and make no release unless
I ask; a release, when I ask for one, is a full release, and its installer keeps the
name EchoGPPC_SAPI5_Setup.exe. Say at the end what was run and what was not.
```
