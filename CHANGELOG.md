# Changelog: what is new, and how to test it

This file lists everything new in each build of Echo GPPC for SAPI 5, newest first, so that users and testers know what changed and what to try. The installers are on the [Releases page](https://github.com/joshknnd1982/echogppc-sapi5/releases).

## Before you start

- **To install**, download `EchoGPPC_SAPI5_Setup.exe` from the release and run it. It asks for administrator rights, because Windows keeps its list of voices in a place only an administrator may write. Installing over an older version keeps your settings.
- **If a program is speaking with the Echo voice while you install** (your screen reader, for example), the installer does not close it. The new engine files are then put in place the next time Windows restarts, and the installer's last page asks whether to restart now. To get the new engine at once, switch that program to another voice before you run the installer, and switch back afterwards.
- **Report a problem** as an [issue on GitHub](https://github.com/joshknnd1982/echogppc-sapi5/issues). Say: your Windows version, the program that was speaking and its version, what you did, what you heard, and what you expected. The engine's log files help: in the configuration utility, the button "Open log folder" shows them.
- **Your settings** are in the file `%APPDATA%\EchoGPPC\settings.ini`. Uninstalling leaves that file where it is.
- Where an item says "Tell us", that is a question the maker wants answered.

## 1.0.1 (2026-12-14, release)

A release that fixes one fault a user can hear and two faults in the project's files. It was first published as a test build. The checks below under "How to test" that name a command were run on the maker's PC for the 32-bit and the 64-bit build and passed. Then the maker installed it, listened to it and found that it sounds right, and it became the release the same day. The installer is the same file as the test build's, so the changelog inside it still says "test build".

### Monotone, Compressed speech and Raw now stay on after you save them
In version 1.0.0 the configuration utility saved these three settings, but the engine never obeyed them, and the utility showed the boxes empty again the next time it was opened. The cause: the utility writes a short note after each value in the settings file, for example `Monotone=1          ; 0 or 1`, and the code that reads the file took the note for part of the value. Numbers such as pitch and speed were not harmed, only these three on-or-off settings. Now a value ends where its note begins. A settings file that version 1.0.0 already saved works as it is; nothing has to be saved again.

**One thing to know:** if you ticked Monotone or Compressed speech in version 1.0.0 and never opened the utility again, your file may still say "on". After this update the voice then does what the file says: flat, or compressed. Open the configuration utility and clear the box if you do not want it.

**How to test:** open "Echo GPPC Configuration" from the Start menu. Tick "Monotone". Press "Speak test": the voice is flat, with no rise and fall. Close the utility and open it again: "Monotone" is still ticked. Clear it, press "Speak test": the voice rises and falls again. Do the same with "Compressed speech": ticked, the same words are spoken much faster (in the maker's test one sentence took 2.5 seconds instead of 4). With a screen reader that uses the Echo voice, the change is heard at the next thing it says, with no restart.

**How to test from the source:** after `build_all.bat`, run `build_x64\bin\Release\EchoGPPCSettingsTest.exe` (it saves and loads settings files in the TEMP folder and must end with "Settings check passed."), then `python tools\check_saved_settings.py x64` (it saves each of the three settings off and on, speaks through SAPI 5 with the engine just built, and must end with "Monotone, Compressed and Raw all reach the audio after a save."). Use `build_x86` and `x86` for the 32-bit build.

**Tell us:** do Monotone and Compressed speech now stay as you set them, in the configuration utility and in your screen reader?

### The credit for the emulator points at the right page
`CREDITS.md` named an address for the EchoTalk project, the emulator that makes every sound of this engine, that GitHub answers with "Not Found". It now names the project's real address, <https://github.com/jaybird110127/echotalk>.

**How to test:** open [CREDITS.md](CREDITS.md) on GitHub and follow the link under "EchoTalk, the emulator". The EchoTalk project's page opens.

### Git no longer guesses whether the Textalker files are text
For people who work with the source. The file `.gitattributes` marked the Textalker files, the emulator DLL files, the icon and the sample recordings as binary, and then a line further down gave them back to Git's guessing. The line now stands first, so nothing overrides the binary marks. No file in the repository changed because of this.

**How to test:** in a clone of the repository, run `git check-attr text bin/textalker.ram.bin`. The answer is `text: unset`. Before, it was `text: auto`.

### Two new checks for people who build from source
`EchoGPPCSettingsTest.exe` checks the code that reads and writes the settings file, without SAPI and without touching your real settings. `tools\check_saved_settings.py` tests the engine you just built without installing it and without administrator rights; it uses your real settings file for a moment and puts it back unchanged.

**How to test:** the two commands under "How to test from the source" above.

### This changelog is installed with the program
The installer now puts this file beside the program and adds "Echo GPPC changes (changelog)" to the Start menu group.

**How to test:** after installing, open the Start menu, "Echo GPPC SAPI5", "Echo GPPC changes (changelog)". Notepad opens this file.

## 1.0.0 (2026-08-21, release)

The first public release: the Echo II speech synthesizer as a SAPI 5 voice for 32-bit and 64-bit programs, with two voices (Textalker 3.1.3 and Textalker 1.3), a configuration utility and an installer. This file did not exist yet; [README.md](README.md) describes everything that release has.

**How to test:** install it, then choose "Echo GPPC Textalker 3.1.3" as the voice in any program that speaks through SAPI 5, or press "Speak test" in the configuration utility.
