// src/labterm_dll.cpp
#define LABTERM_BUILD_DLL
#include "../include/labterm.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static std::string to_lower_copy(const char* s) {
    std::string out(s ? s : "");
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

static bool is_supported_wake_key(const std::string& key) {
    static const char* kAllowed[] = {
        "f1", "f2", "f3", "f4", "f5", "f12",
        "a", "n", "c", "d", "e", "f", "g",
        "ctrl", "shift"
    };
    for (const char* item : kAllowed) {
        if (key == item) return true;
    }
    return false;
}

static int run_cmd_capture(const char* cmd) {
    FILE* pipe = _popen(cmd, "r");
    if (!pipe) {
        std::fprintf(stderr, "[LabTerm] Komut baslatilamadi: %s\n", cmd);
        return 1;
    }
    char buf[512];
    while (std::fgets(buf, sizeof(buf), pipe) != nullptr) {
        std::fputs(buf, stdout);
    }
    return _pclose(pipe);
}

static int handle_scan_pc(int argc, char** argv) {
    bool scan_windows = false;
    bool scan_defender = false;
    bool scan_disks = false;

    for (int i = 3; i < argc; ++i) {
        const char* arg = argv[i];
        if (std::strcmp(arg, "/w") == 0) {
            scan_windows = true;
        } else if (std::strcmp(arg, "/-wd") == 0) {
            scan_defender = true;
        } else if (std::strcmp(arg, "-ds") == 0) {
            scan_disks = true;
        } else {
            std::fprintf(stderr, "[LabTerm] Bilinmeyen scan bayragi: %s\n", arg);
            return 2;
        }
    }

    if (!scan_windows && !scan_defender && !scan_disks) {
        scan_windows = scan_defender = scan_disks = true;
    }

    std::printf("=== LabTerm .1.0 beta: Tam PC Taramasi ===\n");
    if (scan_windows) {
        std::printf("\n[1/3] Windows & Arac Tarama (/w)\n");
        run_cmd_capture("cmd /c ver && where g++ ffmpeg adb 2>nul");
    }
    if (scan_defender) {
        std::printf("\n[2/3] Windows Defender Durumu (/-wd)\n");
        run_cmd_capture(
            "powershell -NoProfile -Command "
            "\"Get-MpComputerStatus | Select-Object AMServiceEnabled,AntivirusEnabled,RealTimeProtectionEnabled\""
        );
    }
    if (scan_disks) {
        std::printf("\n[3/3] Disk Alanlari (-ds)\n");
        run_cmd_capture(
            "powershell -NoProfile -Command "
            "\"Get-PSDrive -PSProvider FileSystem | Format-Table Name,Used,Free -AutoSize\""
        );
    }
    std::printf("\n[LabTerm] Tarama tamamlandi.\n");
    return 0;
}

static void arm_wake_hint(const std::string& key) {
    std::printf("[LabTerm] Uyandirma tusu istegi: %s\n", key.c_str());

    // Klavye/HID aygitlarinin wake durumunu listele (bilgi amacli)
    run_cmd_capture("powercfg /devicequery wake_armed");

    if (key == "ctrl" || key == "shift") {
        std::printf(
            "[LabTerm] Not: '%s' icin Windows tek basina tus bazli ACPI filtresi vermez; "
            "USB/klavye aygitinin 'wake_armed' olmasi gerekir.\n",
            key.c_str()
        );
    } else if (key.size() == 1) {
        std::printf(
            "[LabTerm] Not: Harf tusu ('%s') uyandirmasi anakart/BIOS ve klavye "
            "surucusunun wake-from-key destegine baglidir.\n",
            key.c_str()
        );
    } else {
        std::printf(
            "[LabTerm] Not: '%s' fonksiyon tusu icin BIOS/UEFI Wake-on-USB/Keyboard "
            "acik olmalidir.\n",
            key.c_str()
        );
    }
}

static int handle_pc_command(int argc, char** argv) {
    if (argc < 3) {
        std::fprintf(stderr, "Kullanim: labterm /pc [/-poweroff | /-restart | /sleep /<tus>]\n");
        return 2;
    }

    const char* action = argv[2];

    if (std::strcmp(action, "/-poweroff") == 0) {
        std::printf("[LabTerm] Bilgisayar kapatiliyor...\n");
        return std::system("shutdown /s /t 0");
    }

    if (std::strcmp(action, "/-restart") == 0 || std::strcmp(action, "/-rerstrar") == 0) {
        std::printf("[LabTerm] Bilgisayar yeniden baslatiliyor...\n");
        return std::system("shutdown /r /t 0");
    }

    if (std::strcmp(action, "/sleep") == 0) {
        std::string wake_key;
        if (argc >= 4) {
            const char* raw_key = argv[3];
            if (raw_key[0] == '/') {
                raw_key += 1; // "/f5" -> "f5"
            }
            wake_key = to_lower_copy(raw_key);
            if (!is_supported_wake_key(wake_key)) {
                std::fprintf(
                    stderr,
                    "[LabTerm] Desteklenmeyen uyandirma tusu: %s\n"
                    "Desteklenenler: f1, f2, f3, f4, f5, f12, a, n, c, d, e, f, g, ctrl, shift\n",
                    argv[3]
                );
                return 2;
            }
            arm_wake_hint(wake_key);
        } else {
            std::printf("[LabTerm] Uyandirma tusu belirtilmedi, varsayilan uyku moduna geciliyor.\n");
        }

        std::printf("[LabTerm] Uyku moduna geciliyor...\n");
        // Hibernation kapaliysa Sleep, aciksa sistem politikasina gore uyku
        return std::system("rundll32.exe powrprof.dll,SetSuspendState 0,1,0");
    }

    std::fprintf(stderr, "[LabTerm] Bilinmeyen /pc komutu: %s\n", action);
    return 2;
}

extern "C" {

LABTERM_API const char* labterm_version(void) {
    return "LabTerm .1.0 beta";
}

LABTERM_API int labterm_exec(int argc, char** argv) {
    if (argc < 2) {
        std::printf(
            "LabTerm .1.0 beta\n"
            "  labterm version\n"
            "  labterm scan pc [/w] [/-wd] [-ds]\n"
            "  labterm /pc /-poweroff\n"
            "  labterm /pc /-restart\n"
            "  labterm /pc /sleep /<f1..f5|f12|a|n|c|d|e|f|g|ctrl|shift>\n"
        );
        return 0;
    }

    if (std::strcmp(argv[1], "version") == 0) {
        std::printf("%s\n", labterm_version());
        return 0;
    }

    if (std::strcmp(argv[1], "scan") == 0 && argc >= 3 && std::strcmp(argv[2], "pc") == 0) {
        return handle_scan_pc(argc, argv);
    }

    if (std::strcmp(argv[1], "/pc") == 0) {
        return handle_pc_command(argc, argv);
    }

    std::fprintf(stderr, "Bilinmeyen komut.\n");
    return 2;
}

}