# Where we are, and the next prompt

Updated 2026-12-14, 16:45. Project: Echo GPPC for SAPI 5 (Windows). Session: the
fixes of audit findings W1, W2 and W7, version 1.0.1. The session is IN THE MIDDLE:
the fixes are committed and pushed; the installer is built but not yet published.

## Where we are

- The three fixes are in the source and tested (see CHANGELOG.md, section 1.0.1).
- `build_all.bat` built both engines and `output\EchoGPPC_SAPI5_Setup.exe` (1.0.1).
- Not done yet: the tag `v1.0.1`, the GitHub pre-release with the installer, the
  install on the owner's PC and the checks of the installed engine.

## The next prompt, if this session stops here

```
Follow C:\Users\joshk\OneDrive\dev\AGENTS.md and its parts. Project: Echo GPPC for
SAPI 5, folder C:\Users\joshk\OneDrive\dev\sapivoice\upstream-echogppc-sapi5 (its
origin is joshknnd1982/echogppc-sapi5). Read NEXT_PROMPT.md and CHANGELOG.md there.
Version 1.0.1 is committed and pushed but not released. Run build_all.bat, run
build_x64\bin\Release\EchoGPPCSettingsTest.exe and
python tools\check_saved_settings.py x64 (and x86), then publish
output\EchoGPPC_SAPI5_Setup.exe as the pre-release v1.0.1 by rule 0.37, start the
installer for the owner, and rewrite NEXT_PROMPT.md.
```
