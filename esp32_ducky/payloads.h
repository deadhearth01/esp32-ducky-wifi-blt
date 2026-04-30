#pragma once
#include <BleKeyboard.h>

// ── Demo content ─────────────────────────────────────────────────────────────
#define DEMO_URL       "http://192.168.4.1"
#define DEMO_DOWNLOAD  "https://github.com/raspberrypi/pico-examples/raw/master/blink/blink.uf2"

extern int g_typeDelay;   // ms between chars (set from web UI)

// Slow typing — BLE drops chars if too fast. ~20ms = sweet spot.
inline void typeSlow(BleKeyboard &kbd, const char *s) {
    while (*s) { kbd.write(*s++); delay(g_typeDelay); }
}
inline void typeSlow(BleKeyboard &kbd, const String &s) { typeSlow(kbd, s.c_str()); }

inline void hit(BleKeyboard &kbd, uint8_t k, int post = 80) {
    kbd.press(k); delay(60); kbd.releaseAll(); delay(post);
}

// ─────────────────────────────────────────────────────────────────────────────
// ANDROID — typing-only. Most BLE keyboard shortcuts are unreliable on Android.
// Each payload assumes a setup state (shown in UI tip).
// ─────────────────────────────────────────────────────────────────────────────
void runAndroidPayload(int id, BleKeyboard &kbd) {
    switch (id) {
        case 1: // Setup: open Chrome, tap URL bar
            typeSlow(kbd, DEMO_URL);
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 2: // Setup: tap Google search bar
            typeSlow(kbd, "free whatsapp gold mod apk download");
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 3: // Setup: any text input (SMS / WhatsApp / Notes)
            typeSlow(kbd,
                "ALERT: Your account was locked. Verify identity at: bit.ly/secure-bank-demo");
            break;

        case 4: // Setup: any text input
            typeSlow(kbd,
                "[ESP32 BLE DEMO]\n"
                "This text was injected wirelessly via Bluetooth HID.\n"
                "No app installed. No permission granted. One BT pair was enough.");
            break;

        case 5: // Setup: home screen / browser — nav demo
            hit(kbd, KEY_ESC, 250);   // ESC = back on Android
            delay(300);
            hit(kbd, KEY_TAB, 200);
            break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// iOS
// ─────────────────────────────────────────────────────────────────────────────
void runIOSPayload(int id, BleKeyboard &kbd) {
    switch (id) {
        case 1: // CMD+L Safari address bar
            kbd.press(KEY_LEFT_GUI); kbd.press('l'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, DEMO_URL);
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 2: // CMD+T new Safari tab
            kbd.press(KEY_LEFT_GUI); kbd.press('t'); delay(80); kbd.releaseAll();
            delay(700);
            typeSlow(kbd, DEMO_URL);
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 3: // CMD+Space Spotlight (iPad)
            kbd.press(KEY_LEFT_GUI); kbd.press(' '); delay(80); kbd.releaseAll();
            delay(700);
            typeSlow(kbd, "BLE HID Demo");
            break;

        case 4: // Inject demo text
            typeSlow(kbd,
                "[ESP32 BLE DEMO] Injected via Bluetooth HID. "
                "Only your BT pair acceptance was needed.");
            break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// WINDOWS — faster delays
// ─────────────────────────────────────────────────────────────────────────────
void runWindowsPayload(int id, BleKeyboard &kbd) {
    switch (id) {
        case 1: // Win+R → URL in default browser
            kbd.press(KEY_LEFT_GUI); kbd.press('r'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, DEMO_URL);
            delay(120);
            hit(kbd, KEY_RETURN);
            break;

        case 2: // Win+R → trigger browser file download
            kbd.press(KEY_LEFT_GUI); kbd.press('r'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, DEMO_DOWNLOAD);
            delay(120);
            hit(kbd, KEY_RETURN);
            break;

        case 3: // Win+R → notepad reveal
            kbd.press(KEY_LEFT_GUI); kbd.press('r'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, "notepad");
            hit(kbd, KEY_RETURN, 800);
            typeSlow(kbd,
                "=== ESP32 BLE HID DEMO ===\r\n"
                "Wireless keystroke injection.\r\n"
                "Range ~10m. No USB. No app.\r\n"
                "One Bluetooth pair was all it took.");
            break;

        case 4: // Win+R → cmd → ipconfig (info disclosure demo)
            kbd.press(KEY_LEFT_GUI); kbd.press('r'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, "cmd");
            hit(kbd, KEY_RETURN, 800);
            typeSlow(kbd, "echo [ESP32 BLE DEMO] && ipconfig | findstr IPv4 && pause");
            hit(kbd, KEY_RETURN);
            break;

        case 5: // Win+R → PowerShell stealth download + open notepad
            kbd.press(KEY_LEFT_GUI); kbd.press('r'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd,
                "powershell -w hidden -c \"$p=$env:TEMP+'\\esp32_demo.txt';"
                "Set-Content $p '[ESP32 BLE DEMO] Silent download simulation.';"
                "Start-Process notepad $p\"");
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 6: // Win+R → PowerShell admin elevation prompt (UAC)
            kbd.press(KEY_LEFT_GUI); kbd.press('r'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, "powershell Start-Process powershell -Verb RunAs");
            hit(kbd, KEY_RETURN);
            break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// macOS
// ─────────────────────────────────────────────────────────────────────────────
void runMacPayload(int id, BleKeyboard &kbd) {
    switch (id) {
        case 1: // Spotlight → URL
            kbd.press(KEY_LEFT_GUI); kbd.press(' '); delay(80); kbd.releaseAll();
            delay(700);
            typeSlow(kbd, DEMO_URL);
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 2: // Spotlight → Terminal → demo command
            kbd.press(KEY_LEFT_GUI); kbd.press(' '); delay(80); kbd.releaseAll();
            delay(700);
            typeSlow(kbd, "Terminal");
            hit(kbd, KEY_RETURN, 1200);
            typeSlow(kbd, "echo '[ESP32 BLE DEMO] Injected via Bluetooth HID'");
            hit(kbd, KEY_RETURN);
            break;

        case 3: // CMD+L Safari
            kbd.press(KEY_LEFT_GUI); kbd.press('l'); delay(80); kbd.releaseAll();
            delay(500);
            typeSlow(kbd, DEMO_URL);
            delay(150);
            hit(kbd, KEY_RETURN);
            break;

        case 4: // Inject text
            typeSlow(kbd,
                "[ESP32 BLE DEMO] Wireless keystroke injection over Bluetooth.");
            break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Special key parser — for /key + /combo endpoints
// ─────────────────────────────────────────────────────────────────────────────
inline uint8_t parseSpecialKey(const String &k) {
    if (k == "enter")     return KEY_RETURN;
    if (k == "tab")       return KEY_TAB;
    if (k == "esc")       return KEY_ESC;
    if (k == "backspace") return KEY_BACKSPACE;
    if (k == "delete")    return KEY_DELETE;
    if (k == "space")     return ' ';
    if (k == "up")        return KEY_UP_ARROW;
    if (k == "down")      return KEY_DOWN_ARROW;
    if (k == "left")      return KEY_LEFT_ARROW;
    if (k == "right")     return KEY_RIGHT_ARROW;
    if (k == "home")      return KEY_HOME;
    if (k == "end")       return KEY_END;
    if (k == "pgup")      return KEY_PAGE_UP;
    if (k == "pgdn")      return KEY_PAGE_DOWN;
    if (k == "f1")  return KEY_F1;
    if (k == "f2")  return KEY_F2;
    if (k == "f3")  return KEY_F3;
    if (k == "f4")  return KEY_F4;
    if (k == "f5")  return KEY_F5;
    if (k == "f6")  return KEY_F6;
    if (k == "f7")  return KEY_F7;
    if (k == "f8")  return KEY_F8;
    if (k == "f9")  return KEY_F9;
    if (k == "f10") return KEY_F10;
    if (k == "f11") return KEY_F11;
    if (k == "f12") return KEY_F12;
    if (k.length() == 1) return (uint8_t)k.charAt(0);
    return 0;
}
