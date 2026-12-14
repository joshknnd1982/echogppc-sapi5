"""Show that Monotone, Compressed and Raw, saved the way the configuration
utility saves them, reach the audio of the engine that was just built.

    python tools/check_saved_settings.py [x64|x86]

For each of the three switches the settings file is written twice, once off
and once on, by save_settings() itself (through EchoGPPCSettingsTest --save),
the same sentence is rendered through real SAPI5 each time, and the two
recordings are compared.  A switch whose two recordings are the same is not
reaching the audio.  That was the fault in 1.0.0: the saved file carried a
note after each value and the note was read as part of the value.

It tests the build tree, not the installed engine, and needs no administrator
rights: it copies the test program beside the new engine DLL into a temporary
folder and gives that copy a manifest which sends the two Echo GPPC class IDs
to the DLL beside it (registration-free COM).  The Textalker files are copied
under the name "buildcheck", a voice that only the copied engine can offer, so
a recording of that voice proves which engine made it.

What it needs: some version of Echo GPPC installed (SAPI finds the voice list
through that registration), mt.exe from the Windows SDK, and the build.

The real %APPDATA%\\EchoGPPC\\settings.ini is used, because that is the only
place the engine reads.  It is copied first and put back at the end, even when
a step fails, and the log files this run makes are removed.
"""

import glob
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
import wave

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARCH = sys.argv[1] if len(sys.argv) > 1 else "x64"
BIN = os.path.join(ROOT, "build_" + ARCH, "bin", "Release")
EMULATOR = "echotalk64.dll" if ARCH == "x64" else "echotalk32.dll"
INI = os.path.join(os.environ["APPDATA"], "EchoGPPC", "settings.ini")
LOGS = os.path.join(os.environ["LOCALAPPDATA"], "EchoGPPC", "logs")
STEM = "buildcheck"

SENTENCE = "The quick brown fox jumps over the lazy dog."
# Raw only matters for text that is not plain ASCII: with Raw off the library
# turns curly quotes, dashes and accented letters into something Textalker can
# say, with Raw on it passes the bytes through.
RAW_SENTENCE = "Don’t stop — it’s a “quoted” café word."

CASES = [("Monotone", SENTENCE), ("Compressed", SENTENCE), ("Raw", RAW_SENTENCE)]

MANIFEST = """<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <assemblyIdentity type="win32" name="EchoGPPC.BuildCheck" version="1.0.0.0"/>
  <file name="EchoGPPCSAPI.dll">
    <comClass clsid="{FD596596-A8D9-4B75-A918-EEA08E836096}" threadingModel="Both"/>
    <comClass clsid="{E6B44E93-25DC-4907-BDF0-666F80A0D501}" threadingModel="Both"/>
  </file>
</assembly>
"""


def find_mt():
    found = shutil.which("mt.exe")
    if found:
        return found
    roots = [os.environ.get("ProgramFiles(x86)", ""), os.environ.get("ProgramFiles", "")]
    for root in roots:
        hits = sorted(glob.glob(os.path.join(root, "Windows Kits", "10", "bin", "*", "x64", "mt.exe")))
        if hits:
            return hits[-1]
    raise SystemExit("mt.exe (Windows SDK) was not found; it is needed to give the "
                     "copied test program its manifest.")


def make_rig(rig):
    """The new engine and a test program that can only reach that engine."""
    for name in ("EchoGPPCSAPI.dll", "EchoGPPCTest.exe", EMULATOR):
        shutil.copy2(os.path.join(BIN, name), rig)
    for part in ("ram", "obj"):
        shutil.copy2(os.path.join(ROOT, "bin", "textalker.%s.bin" % part),
                     os.path.join(rig, "%s.%s.bin" % (STEM, part)))
    manifest = os.path.join(rig, "rig.manifest")
    with open(manifest, "w", encoding="utf-8") as f:
        f.write(MANIFEST)
    exe = os.path.join(rig, "EchoGPPCTest.exe")
    done = subprocess.run([find_mt(), "-nologo", "-manifest", manifest,
                           "-outputresource:%s;#1" % exe], capture_output=True)
    if done.returncode != 0:
        raise SystemExit("mt.exe could not write the manifest:\n" +
                         done.stdout.decode("mbcs", "replace"))
    return exe


def remove_log(pid):
    for path in glob.glob(os.path.join(LOGS, "echogppc-sapi*-%d.log" % pid)):
        try:
            os.remove(path)
        except OSError:
            pass


def render(exe, out, text):
    """Speak `text` to a wave file; the samples' checksum and the length."""
    wav = os.path.join(out, "sapi_%s.wav" % STEM)
    if os.path.exists(wav):
        os.remove(wav)
    child = subprocess.Popen([exe, "--wav", out, "--say", text],
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    output = child.communicate()[0].decode("mbcs", "replace")
    remove_log(child.pid)
    if not os.path.exists(wav):
        raise SystemExit(
            "The copied engine did not speak as voice '%s'. Either no Echo GPPC is\n"
            "installed (SAPI then never asks for the voice list), or the manifest\n"
            "was not used. The test program said:\n%s" % (STEM, output[-1500:]))
    with wave.open(wav) as w:
        frames = w.readframes(w.getnframes())
        seconds = w.getnframes() / float(w.getframerate())
    return hashlib.sha256(frames).hexdigest(), seconds


def saved_line(key):
    with open(INI, "r", encoding="utf-8") as f:
        for line in f:
            if line.startswith(key + "="):
                return line.rstrip("\r\n")
    return "(no %s line)" % key


def main():
    saver = os.path.join(BIN, "EchoGPPCSettingsTest.exe")
    for needed in (saver, os.path.join(BIN, "EchoGPPCSAPI.dll"), os.path.join(BIN, "EchoGPPCTest.exe")):
        if not os.path.isfile(needed):
            raise SystemExit("not built: " + needed)

    original = None
    if os.path.isfile(INI):
        with open(INI, "rb") as f:
            original = f.read()
    work = tempfile.mkdtemp(prefix="echo_saved_settings_")
    failures = []
    try:
        rig = os.path.join(work, "rig")
        out = os.path.join(work, "out")
        os.makedirs(rig)
        os.makedirs(out)
        exe = make_rig(rig)
        print("Engine under test: %s (%s), copied to a temporary folder." %
              (os.path.join(BIN, "EchoGPPCSAPI.dll"), ARCH))
        print("Each setting is saved by save_settings(), then spoken through SAPI5.\n")

        for key, text in CASES:
            results = {}
            for value in ("0", "1"):
                done = subprocess.run([saver, "--save", INI, STEM, "%s=%s" % (key, value)],
                                      capture_output=True)
                if done.returncode != 0:
                    raise SystemExit("could not save the settings file: " +
                                     done.stdout.decode("mbcs", "replace"))
                line = saved_line(key)
                digest, seconds = render(exe, out, text)
                results[value] = digest
                print("  saved line: %-45s audio %s  %.2f s" % (line, digest[:16], seconds))
            if results["0"] == results["1"]:
                print("%-10s NO EFFECT: on and off gave the same audio\n" % key)
                failures.append(key)
            else:
                print("%-10s on and off gave different audio\n" % key)
    finally:
        if original is None:
            if os.path.exists(INI):
                os.remove(INI)
        else:
            with open(INI, "wb") as f:
                f.write(original)
        shutil.rmtree(work, ignore_errors=True)
        if original is None:
            print("There was no settings file before; the test's file was removed.")
        else:
            with open(INI, "rb") as f:
                print("Your settings file was put back unchanged: %s" % (f.read() == original))

    if failures:
        print("Saved settings that did not reach the audio: " + ", ".join(failures))
        return 1
    print("Monotone, Compressed and Raw all reach the audio after a save.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
