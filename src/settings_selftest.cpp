// Check of the settings file code (echo_settings.cpp), with no SAPI, no
// emulator and no registration, so it runs straight out of the build tree.
//
//   EchoGPPCSettingsTest
//       Saves and loads settings files in the TEMP folder and checks that
//       every value comes back as it was written. The real settings file is
//       not touched. Exit code 0 means every check passed.
//
//   EchoGPPCSettingsTest --save <file> <voice stem> [Name=0|1 ...]
//       Writes <file> through save_settings(), the same code the
//       configuration utility saves with, after setting Monotone, Compressed
//       or Raw for one voice. tools/check_saved_settings.py uses this to show
//       that a saved setting reaches the audio.
//
// It exists because of the fault fixed in 1.0.1: save_settings() wrote a note
// after each value and load_settings() kept the note as part of the value, so
// Monotone, Compressed and Raw were saved and then read back as off. Nothing
// had ever loaded a file that the program itself had saved.

#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <string>

#include "echo_settings.h"

using namespace EchoGPPC;

namespace {

int g_checks = 0;
int g_failures = 0;

void check(bool ok, const wchar_t* what)
{
    ++g_checks;
    if (!ok) {
        ++g_failures;
        wprintf(L"  FAIL: %ls\n", what);
    }
}

std::wstring temp_file(const wchar_t* name)
{
    wchar_t dir[MAX_PATH];
    const DWORD n = GetTempPathW(MAX_PATH, dir);
    std::wstring path = (n > 0 && n < MAX_PATH) ? std::wstring(dir) : std::wstring(L".\\");
    wchar_t tail[96];
    _snwprintf_s(tail, _countof(tail), _TRUNCATE, L"echogppc_settings_selftest_%lu_%ls",
                 GetCurrentProcessId(), name);
    return path + tail;
}

// Writes `text` as UTF-8, byte for byte, the way an editor would.
bool write_raw(const std::wstring& path, const std::string& bytes)
{
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    const bool ok = WriteFile(h, bytes.data(), static_cast<DWORD>(bytes.size()), &written,
                              nullptr) && written == bytes.size();
    CloseHandle(h);
    return ok;
}

std::string read_raw(const std::wstring& path)
{
    std::string bytes;
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return bytes;
    }
    char buf[4096];
    DWORD got = 0;
    while (ReadFile(h, buf, sizeof(buf), &got, nullptr) && got > 0) {
        bytes.append(buf, got);
    }
    CloseHandle(h);
    return bytes;
}

bool same(const VoiceSettings& a, const VoiceSettings& b)
{
    return a.pitch == b.pitch && a.volume == b.volume && a.word_delay == b.word_delay &&
           a.repeat_filter == b.repeat_filter && std::fabs(a.speed - b.speed) < 0.00006 &&
           std::fabs(a.clock - b.clock) < 0.00006 && a.sample_rate == b.sample_rate &&
           a.monotone == b.monotone && a.compressed == b.compressed &&
           a.frame_rate == b.frame_rate && a.raw == b.raw && a.letter_mode == b.letter_mode &&
           a.punctuation == b.punctuation && a.chunk_size == b.chunk_size &&
           a.index_break == b.index_break;
}

// 1. What the program saves, the program reads back.
void test_round_trip()
{
    wprintf(L"Save, then load: every value comes back\n");
    const std::wstring path = temp_file(L"roundtrip.ini");

    VoiceSettings on;
    on.pitch = 40;
    on.volume = 9;
    on.word_delay = 3;
    on.repeat_filter = 7;
    on.speed = 1.75;
    on.clock = 0.85;
    on.sample_rate = 44100;
    on.monotone = true;
    on.compressed = true;
    on.frame_rate = 2;
    on.raw = true;
    on.letter_mode = 1;
    on.punctuation = 2;
    on.chunk_size = 40;
    on.index_break = 1;

    VoiceSettings off;   // the defaults: all three switches off

    Settings out;
    out.default_voice = L"textalker_v13";
    out.log_level = log::Level::Debug;
    out.set_for_voice(L"textalker", on);
    out.set_for_voice(L"textalker_v13", off);
    check(save_settings(path, out), L"save_settings wrote the file");

    // The point of the test is the format the program really writes, so make
    // sure that format still has the notes this fault was about.
    const std::string bytes = read_raw(path);
    check(bytes.find("Monotone=1          ; 0 or 1") != std::string::npos,
          L"the saved file has a note after the value, as the utility writes it");

    Settings in;
    check(load_settings(path, &in), L"load_settings read the file");
    check(in.default_voice == L"textalker_v13", L"[General] Voice");
    check(in.log_level == log::Level::Debug, L"[General] LogLevel");
    check(in.voices.count(L"textalker") == 1 && in.voices.count(L"textalker_v13") == 1,
          L"both voice sections were found");

    const VoiceSettings got_on = in.for_voice(L"textalker");
    const VoiceSettings got_off = in.for_voice(L"textalker_v13");
    check(got_on.monotone, L"Monotone saved as on is read as on");
    check(got_on.compressed, L"Compressed saved as on is read as on");
    check(got_on.raw, L"Raw saved as on is read as on");
    check(same(got_on, on), L"every value of the changed voice is unchanged");
    check(!got_off.monotone && !got_off.compressed && !got_off.raw,
          L"the three switches saved as off are read as off");
    check(same(got_off, off), L"every value of the default voice is unchanged");

    // Save what was loaded: the file must not drift.
    const std::wstring again = temp_file(L"roundtrip2.ini");
    check(save_settings(again, in), L"save_settings wrote the second file");
    check(read_raw(again) == bytes, L"saving what was loaded gives the same file, byte for byte");

    DeleteFileW(path.c_str());
    DeleteFileW(again.c_str());
}

// 2. A file exactly as version 1.0.0 wrote it starts to work.
void test_file_from_1_0_0()
{
    wprintf(L"A file that version 1.0.0 saved\n");
    const std::wstring path = temp_file(L"v100.ini");
    const std::string text =
        "; Echo GPPC SAPI5 settings.\r\n"
        "; Written by the Echo GPPC Configuration utility; safe to edit by hand.\r\n"
        "; Changes take effect on the next utterance -- no restart needed.\r\n"
        "\r\n[General]\r\n"
        "Voice=textalker\r\n"
        "LogLevel=info\r\n"
        "\r\n[Voice.textalker]\r\n"
        "Pitch=30          ; 0-63\r\n"
        "Volume=12          ; 0-15\r\n"
        "WordDelay=0          ; 0-15, Textalker 3 only\r\n"
        "RepeatFilter=99          ; 0-99, Textalker 3 only\r\n"
        "Speed=1.5          ; 0.25-4.0, pitch preserved\r\n"
        "ChipClock=1          ; 0.25-4.0, speed and pitch\r\n"
        "SampleRate=22050          ; 8000/11025/16000/22050/32000/44100/48000\r\n"
        "Monotone=1          ; 0 or 1\r\n"
        "Compressed=1          ; 0 or 1\r\n"
        "FrameRate=0          ; 0-3, the chip's own four-step rate\r\n"
        "; --- advanced ---\r\n"
        "Raw=1          ; 1 disables UTF-8/typographic folding\r\n"
        "LetterMode=0          ; 0-1 (no audible effect in ABI 6)\r\n"
        "Punctuation=1          ; 0-2 (no audible effect in ABI 6)\r\n"
        "ChunkSize=80          ; 8-80, Textalker's text buffer\r\n"
        "IndexBreak=0          ; 0-1\r\n";
    check(write_raw(path, text), L"wrote the sample file");

    Settings in;
    check(load_settings(path, &in), L"load_settings read the file");
    const VoiceSettings v = in.for_voice(L"textalker");
    check(v.monotone, L"Monotone=1 with its note is read as on");
    check(v.compressed, L"Compressed=1 with its note is read as on");
    check(v.raw, L"Raw=1 with its note is read as on");
    check(v.pitch == 30, L"Pitch with its note");
    check(std::fabs(v.speed - 1.5) < 0.00006, L"Speed with its note");
    check(v.sample_rate == 22050 && v.chunk_size == 80 && v.punctuation == 1,
          L"the other numbers with their notes");
    DeleteFileW(path.c_str());
}

// 3. Files written by hand, in the ways a person might.
void test_hand_written()
{
    wprintf(L"Files written by hand\n");
    const std::wstring path = temp_file(L"hand.ini");
    const std::string text =
        "\xEF\xBB\xBF"                       // a UTF-8 byte order mark, as Notepad may add
        "# a comment line\n"
        "; another comment line\n"
        "[General]\n"
        "Voice = textalker_v13   ; the voice shown last\n"
        "LogLevel=debug;note right after the value\n"
        "\n"
        "[Voice.plain]\n"                    // no notes at all
        "Monotone=1\n"
        "Compressed=yes\n"
        "Raw=on\n"
        "\n"
        "[Voice.tight]\n"                    // a note with no space before it
        "Monotone=1;flat\n"
        "Compressed=true;\n"
        "Raw=TRUE ; capitals\n"
        "Pitch=12;low\n"
        "\n"
        "[Voice.off]\n"
        "Monotone=0 ; 0 or 1\n"
        "Compressed=no ; note\n"
        "Raw=off;note\n"
        "\n"
        "[Voice.empty]\n"                    // only a note: the default stays
        "Monotone=   ; nothing before the note\n"
        "Pitch=      ; nothing before the note\n"
        "\n"
        "[Voice.junk]\n"                     // not a yes or a no: the default stays
        "Monotone=maybe ; note\n";
    check(write_raw(path, text), L"wrote the sample file");

    Settings in;
    check(load_settings(path, &in), L"load_settings read the file");
    check(in.default_voice == L"textalker_v13", L"Voice with a note and spaces");
    check(in.log_level == log::Level::Debug, L"LogLevel with a note right after the value");

    const VoiceSettings plain = in.for_voice(L"plain");
    check(plain.monotone && plain.compressed && plain.raw, L"1, yes and on without notes are on");

    const VoiceSettings tight = in.for_voice(L"tight");
    check(tight.monotone && tight.compressed && tight.raw,
          L"1, true and TRUE with a note and no space before it are on");
    check(tight.pitch == 12, L"a number with a note and no space before it");

    const VoiceSettings off = in.for_voice(L"off");
    check(!off.monotone && !off.compressed && !off.raw, L"0, no and off with notes are off");

    const VoiceSettings empty = in.for_voice(L"empty");
    check(!empty.monotone && empty.pitch == VoiceSettings{}.pitch,
          L"a value that is only a note keeps the default");

    const VoiceSettings junk = in.for_voice(L"junk");
    check(!junk.monotone, L"a value that is not a yes or a no keeps the default");
    DeleteFileW(path.c_str());
}

int run_tests()
{
    wprintf(L"Echo GPPC SAPI5 settings file check (%d-bit)\n\n",
            static_cast<int>(sizeof(void*) * 8));
    test_round_trip();
    test_file_from_1_0_0();
    test_hand_written();
    wprintf(L"\n%d checks, %d failed.\n%ls\n", g_checks, g_failures,
            g_failures ? L"SETTINGS CHECK FAILED" : L"Settings check passed.");
    return g_failures ? 1 : 0;
}

bool parse_switch(const wchar_t* arg, const wchar_t* name, bool* out)
{
    const size_t n = wcslen(name);
    if (_wcsnicmp(arg, name, n) != 0 || arg[n] != L'=') {
        return false;
    }
    *out = arg[n + 1] == L'1';
    return true;
}

int run_save(int argc, wchar_t** argv)
{
    if (argc < 4) {
        wprintf(L"usage: EchoGPPCSettingsTest --save <file> <voice stem> [Monotone=0|1] "
                L"[Compressed=0|1] [Raw=0|1]\n");
        return 2;
    }
    const std::wstring path = argv[2];
    const std::wstring stem = argv[3];

    Settings settings;
    VoiceSettings v;   // defaults, so each run starts from the same place
    for (int i = 4; i < argc; ++i) {
        if (!parse_switch(argv[i], L"Monotone", &v.monotone) &&
            !parse_switch(argv[i], L"Compressed", &v.compressed) &&
            !parse_switch(argv[i], L"Raw", &v.raw)) {
            wprintf(L"Unknown setting: %ls\n", argv[i]);
            return 2;
        }
    }
    settings.default_voice = stem;
    settings.set_for_voice(stem, v);
    if (!save_settings(path, settings)) {
        wprintf(L"Could not write %ls\n", path.c_str());
        return 1;
    }
    wprintf(L"Saved %ls for voice '%ls': Monotone=%d Compressed=%d Raw=%d\n", path.c_str(),
            stem.c_str(), v.monotone ? 1 : 0, v.compressed ? 1 : 0, v.raw ? 1 : 0);
    return 0;
}

}  // namespace

int wmain(int argc, wchar_t** argv)
{
    if (argc >= 2 && wcscmp(argv[1], L"--save") == 0) {
        return run_save(argc, argv);
    }
    if (argc >= 2) {
        wprintf(L"Unknown argument: %ls\n", argv[1]);
        return 2;
    }
    return run_tests();
}
