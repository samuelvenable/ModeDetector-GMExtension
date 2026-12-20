/*

MIT License

Copyright © 2026 Samuel Venable

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

#if defined(_WIN32)
#include <windows.h>
#include <dwmapi.h>
#include <cstring>
#if defined(_MSC_VER)
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "advapi32.lib")
#endif
#if !defined(DWMWA_USE_IMMERSIVE_DARK_MODE)
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#elif defined(__APPLE__)
#include <AppKit/AppKit.h>
#elif defined(__linux__)
#include <dbus/dbus.h>
#include <cstdint>
#endif
#include <string>
#if defined(_WIN32)
#define EXPORTED_FUNCTION extern "C" __declspec(dllexport)
#else
#define EXPORTED_FUNCTION extern "C" __attribute__((visibility("default")))
#endif

EXPORTED_FUNCTION const char *SystemGetMode() {
  static std::string result;
  #if defined(_WIN32)
  DWORD value = 1;
  DWORD dataSize = sizeof(value);
  LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &dataSize);
  if (status == ERROR_SUCCESS) {
    result = ((value == 0) ? "dark" : "light");
    return result.c_str();
  }
  result = "light";
  return result.c_str();
  #elif defined(__APPLE__)
  NSAppearance *appearance = [NSApp effectiveAppearance];
  NSAppearanceName matchedAppearance = [appearance bestMatchFromAppearancesWithNames:@[NSAppearanceNameAqua, NSAppearanceNameDarkAqua]];
  result = (([matchedAppearance isEqualToString:NSAppearanceNameDarkAqua] == YES) ? "dark" : "light");
  return result.c_str();
  #elif defined(__linux__)
  DBusError err;
  dbus_error_init(&err);
  DBusConnection *conn = dbus_bus_get(DBUS_BUS_SESSION, &err);
  if (dbus_error_is_set(&err) || !conn) {
    dbus_error_free(&err);
    result = "light";
    return result.c_str();
  }
  DBusMessage *msg = dbus_message_new_method_call("org.freedesktop.portal.Desktop", "/org/freedesktop/portal/desktop", "org.freedesktop.portal.Settings", "Read");
  if (!msg) {
    result = "light";
    return result.c_str();
  }
  const char *ns = "org.freedesktop.appearance";
  const char *key = "color-scheme";
  dbus_message_append_args(msg, DBUS_TYPE_STRING, &ns, DBUS_TYPE_STRING, &key, DBUS_TYPE_INVALID);
  DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 1000, &err);
  dbus_message_unref(msg);
  if (dbus_error_is_set(&err) || !reply) {
    dbus_error_free(&err);
    result = "light";
    return result.c_str();
  }
  uint32_t color_scheme = 0;
  DBusMessageIter iter, outer_var, inner_var;
  if (dbus_message_iter_init(reply, &iter) && dbus_message_iter_get_arg_type(&iter) == DBUS_TYPE_VARIANT) {
    dbus_message_iter_recurse(&iter, &outer_var);
    if (dbus_message_iter_get_arg_type(&outer_var) == DBUS_TYPE_VARIANT) {
      dbus_message_iter_recurse(&outer_var, &inner_var);
      if (dbus_message_iter_get_arg_type(&inner_var) == DBUS_TYPE_UINT32) {
        dbus_message_iter_get_basic(&inner_var, &color_scheme);
      }
    }
  }
  dbus_message_unref(reply);
  result = ((color_scheme == 1) ? "dark" : "light");
  return result.c_str();
  #else
  result = "unknown";
  return result.c_str();
  #endif
}

#if defined(_WIN32)
static BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) {
  DWORD hWndProcessId = 0;
  GetWindowThreadProcessId(hWnd, &hWndProcessId);
  if (hWndProcessId == GetCurrentProcessId()) {
    BOOL useDarkMode = ((!strcmp(SystemGetMode(), "dark")) ? TRUE : FALSE);
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDarkMode, sizeof(useDarkMode));
  }
  return TRUE;
}
#endif

// This is only relevant on Windows:
EXPORTED_FUNCTION void SystemSetMode() {
  #if defined(_WIN32)
  EnumWindows(EnumWindowsProc, 0);
  #endif
}
