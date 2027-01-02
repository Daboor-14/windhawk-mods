// ==WindhawkMod==
// @id              peek-desktop
// @name            Peek Desktop
// @description     Click empty wallpaper to reveal your desktop, macOS style: windows pour into the taskbar (Genie), slide to the edges or minimize. Extras: hold to peek, per-monitor peek, middle-click Task View, scroll to switch desktops.
// @version         1.3
// @author          Daboor
// @github          https://github.com/Daboor-14
// @include         explorer.exe
// @license         MIT
// @compilerOptions -lcomctl32 -lshell32 -ldwmapi -ladvapi32 -lgdi32 -ld3d11 -ldxgi -ld2d1 -ldcomp -lole32 -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Peek Desktop

Click empty desktop wallpaper to reveal your desktop — just like macOS
Sonoma. Click or drag desktop icons normally without triggering peek.
When you're done, click any window or the wallpaper again and
everything comes right back where it was.

This is a Windhawk port of [PeekDesktop](https://github.com/shanselman/PeekDesktop)
by Scott Hanselman (MIT). It implements the default "Show Desktop
(Explorer)" mode: the mod runs inside `explorer.exe`, subclasses the
desktop windows to detect clicks on empty wallpaper, and triggers
Explorer's native Show Desktop toggle. The experimental "Fly Away"
style, the tray icon, and the auto-updater from the original app are
not included — Windhawk itself is the on/off switch.

For peeking from empty taskbar space, see the
[Click on empty taskbar space](https://windhawk.net/mods/taskbar-empty-space-clicks)
mod, which has a "Show desktop" action.

## macOS animations

Set **Peek style** to one of the macOS looks:

- **Suck into the taskbar (Genie)** — click the wallpaper and each
  window narrows from the bottom and pours down into the taskbar, like
  the Genie effect on macOS. Click the wallpaper again (or an app's
  taskbar button) and it pours back out.
- **Slide to the screen edges** — windows glide to the sides of the
  screen, leaving a sliver of each in view, like macOS Sonoma. Click a
  sliver to bring that app back.

Windows of apps running as administrator can't be moved by Explorer, so
they are minimized instead. If Explorer crashes while windows are
hidden by the Genie style, they are put back the next time the mod
starts.

## Extras

Each extra has its own setting and is off by default.

- **Hold to peek** — press and hold on empty wallpaper and your windows
  turn see-through. Let go and they come back. Nothing is minimized, so
  no window moves.
- **Peek only the monitor you clicked** — with several monitors, only
  the windows on the monitor you clicked are hidden. The other
  monitors stay as they are.
- **Middle-click the wallpaper** — open Task View, or peek.
- **Scroll on the wallpaper** — switch to the next or previous virtual
  desktop. Needs "Scroll inactive windows when hovering over them"
  (on by default in Windows settings).
- **Alt+click a taskbar app to hide others** — hold Alt and click an
  app's taskbar button: it comes to the front and every other window
  is minimized, like Option+click on macOS.

## Settings

- **Peek style** — Windows' own Show Desktop (windows are minimized),
  the macOS Genie effect into the taskbar, or a slide to the screen
  edges.
- **Animation duration** — how long the Genie or slide animation takes;
  0 hides the windows at once.
- **Peek scope** — all monitors, or only the monitor you clicked.
- **Require double-click** — require a double-click on the desktop
  instead of a single click to peek. A single click still ends an
  active peek.
- **Pause while full-screen app is active** — don't peek while a
  full-screen game, video or presentation is in front.
- **Restore all windows on app switch** — when you click an app while
  peeking, restore the other hidden windows behind it too.

## Notes

- Runs inside `explorer.exe`. If Explorer restarts, Windhawk reinjects
  the mod automatically.
- Ctrl/Shift/Alt+click on the desktop is left alone, so selection
  gestures keep working. Ctrl+scroll still resizes desktop icons.
- Works whether desktop icons are shown or hidden.
- A click that closes Start, Search, the notification center or another
  shell flyout doesn't peek, and neither does a click that ends renaming
  a desktop icon.
- Dialogs from the desktop itself, such as a delete confirmation or
  Properties, don't end a peek.
- Desktop replacements such as Coodesker take over the desktop window,
  so the mod can't see clicks on it.
- Clicking the wallpaper when there's nothing to hide (for example right
  after Win+D) does nothing, instead of bringing hidden windows back.
- Hold to peek can't fade windows of apps running as administrator,
  windows that draw their own transparency, and some Store apps.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- PeekStyle: showDesktop
  $name: Peek style
  $description: How windows get out of the way
  $options:
  - showDesktop: Windows Show Desktop (minimize)
  - genie: Suck into the taskbar (macOS Genie)
  - flyAway: Slide to the screen edges (macOS Sonoma)
- AnimationDuration: 450
  $name: Animation duration (ms)
  $description: How long the Genie and slide animations take, 0 for no animation (0-1500)
- PeekScope: allMonitors
  $name: Peek scope
  $description: Which windows a peek hides
  $options:
  - allMonitors: All monitors
  - clickedMonitor: Only the monitor you clicked
- RequireDoubleClick: false
  $name: Require double-click
  $description: Require a double-click instead of a single click to peek. A single click still ends an active peek
- PauseWhileFullscreen: true
  $name: Pause while full-screen app is active
  $description: Don't peek while a full-screen game, video or presentation is in front
- RestoreAllOnAppSwitch: true
  $name: Restore all windows on app switch
  $description: When you click an app while peeking, restore the other hidden windows behind it
- HoldToPeek: false
  $name: Hold to peek
  $description: Press and hold on empty wallpaper to make windows see-through until you let go
- HoldDelay: 400
  $name: Hold to peek delay (ms)
  $description: How long to hold before windows turn see-through (150-3000)
- HoldOpacity: 10
  $name: Hold to peek window opacity (%)
  $description: How visible windows stay while holding, 0 for invisible (0-90)
- MiddleClickAction: none
  $name: Middle-click on wallpaper
  $options:
  - none: Do nothing
  - taskView: Open Task View
  - peek: Peek
- ScrollSwitchesDesktops: false
  $name: Scroll on wallpaper switches virtual desktops
  $description: Scroll down for the next virtual desktop, up for the previous one
- AltClickHidesOthers: false
  $name: Alt+click a taskbar app to hide others
  $description: Hold Alt and click an app on the taskbar to bring it to the front and minimize every other window
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dxgi1_3.h>
#include <shellapi.h>
#include <propsys.h>
#include <uiautomation.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <windhawk_api.h>
#include <windhawk_utils.h>

namespace {

// ---------------------------------------------------------------- settings

enum PeekScope { kScopeAllMonitors = 0, kScopeClickedMonitor = 1 };
enum PeekStyle { kStyleShowDesktop = 0, kStyleFlyAway = 1, kStyleGenie = 2 };
enum MiddleClickAction { kMiddleNone = 0, kMiddleTaskView = 1, kMiddlePeek = 2 };

struct Settings {
    std::atomic<int> peekStyle{kStyleShowDesktop};
    std::atomic<int> animationMs{450};
    std::atomic<int> peekScope{kScopeAllMonitors};
    std::atomic<bool> requireDoubleClick{false};
    std::atomic<bool> pauseWhileFullscreen{true};
    std::atomic<bool> restoreAllOnAppSwitch{true};
    std::atomic<bool> holdToPeek{false};
    std::atomic<int> holdDelayMs{400};
    std::atomic<int> holdOpacityPercent{10};
    std::atomic<int> middleClickAction{kMiddleNone};
    std::atomic<bool> scrollSwitchesDesktops{false};
    std::atomic<bool> altClickHidesOthers{false};
};

Settings g_settings;

void LoadSettings() {
    PCWSTR style = Wh_GetStringSetting(L"PeekStyle");
    g_settings.peekStyle = wcscmp(style, L"flyAway") == 0 ? kStyleFlyAway
                           : wcscmp(style, L"genie") == 0 ? kStyleGenie
                                                          : kStyleShowDesktop;
    Wh_FreeStringSetting(style);
    g_settings.animationMs =
        std::clamp(Wh_GetIntSetting(L"AnimationDuration"), 0, 1500);

    PCWSTR scope = Wh_GetStringSetting(L"PeekScope");
    g_settings.peekScope = wcscmp(scope, L"clickedMonitor") == 0
                               ? kScopeClickedMonitor
                               : kScopeAllMonitors;
    Wh_FreeStringSetting(scope);

    g_settings.requireDoubleClick =
        Wh_GetIntSetting(L"RequireDoubleClick") != 0;
    g_settings.pauseWhileFullscreen =
        Wh_GetIntSetting(L"PauseWhileFullscreen") != 0;
    g_settings.restoreAllOnAppSwitch =
        Wh_GetIntSetting(L"RestoreAllOnAppSwitch") != 0;

    g_settings.holdToPeek = Wh_GetIntSetting(L"HoldToPeek") != 0;
    g_settings.holdDelayMs =
        std::clamp(Wh_GetIntSetting(L"HoldDelay"), 150, 3000);
    g_settings.holdOpacityPercent =
        std::clamp(Wh_GetIntSetting(L"HoldOpacity"), 0, 90);

    PCWSTR middle = Wh_GetStringSetting(L"MiddleClickAction");
    if (wcscmp(middle, L"taskView") == 0) {
        g_settings.middleClickAction = kMiddleTaskView;
    } else if (wcscmp(middle, L"peek") == 0) {
        g_settings.middleClickAction = kMiddlePeek;
    } else {
        g_settings.middleClickAction = kMiddleNone;
    }
    Wh_FreeStringSetting(middle);

    g_settings.scrollSwitchesDesktops =
        Wh_GetIntSetting(L"ScrollSwitchesDesktops") != 0;
    g_settings.altClickHidesOthers =
        Wh_GetIntSetting(L"AltClickHidesOthers") != 0;
}

// ------------------------------------------------------------------- state

constexpr ULONGLONG kPostPeekGraceMs = 300;
constexpr UINT kReraiseDelayMs = 350;
constexpr UINT kHoldPollMs = 30;
constexpr ULONGLONG kWheelSwitchIntervalMs = 500;
// A desktop click this soon after a shell flyout lost the foreground is
// the click that closed it.
constexpr ULONGLONG kFlyoutDismissMs = 500;
// How long Explorer gets to carry out a Show Desktop toggle before the
// mod checks that it did what was expected.
constexpr UINT kVerifyDelayMs = 700;

// What the desktop thread knows about a click, handed to the worker.
struct ClickInfo {
    POINT screenPoint{};
    HWND foregroundAtDown = nullptr;
    QUERY_USER_NOTIFICATION_STATE quns = QUNS_ACCEPTS_NOTIFICATIONS;
};

// Read from the desktop thread (subclass proc), written by the worker.
std::atomic<bool> g_peeking{false};

// Touched only from the worker thread.
ULONGLONG g_ignoreRestoreUntil = 0;
std::vector<HWND> g_trackedWindows;
HWINEVENTHOOK g_foregroundHook = nullptr;
HWINEVENTHOOK g_moveSizeHook = nullptr;
HWND g_lastForeground = nullptr;
// How the current peek hid the windows: Explorer's Show Desktop toggle
// (all monitors), or minimizing the clicked monitor's windows itself.
bool g_peekMinimizedItself = false;
// The current peek moved the windows itself: slid them to the screen
// edges, or (g_peekGenie) poured them into the taskbar and parked them
// off screen.
bool g_peekFlewAway = false;
bool g_peekGenie = false;
// The window to focus again when a per-monitor peek ends.
HWND g_refocusTarget = nullptr;
// After restoring, a window is raised (or focused) again once the
// restores settle: ShowWindowAsync only posts to each app's thread, so
// the restore order alone doesn't guarantee z-order.
HWND g_reraiseTarget = nullptr;
bool g_reraiseActivate = false;
UINT_PTR g_reraiseTimerId = 0;
// When a shell flyout (Start, Search, ...) last lost the foreground.
ULONGLONG g_flyoutClosedAt = 0;
// Explorer keeps its own Show Desktop state, which can drift from what
// is on screen (Win+D, the Show Desktop button, an app restoring
// itself). After each toggle the mod checks the windows and fixes up
// what the toggle didn't do.
enum class VerifyKind { kNone, kAfterStart, kAfterRestore };
VerifyKind g_verifyKind = VerifyKind::kNone;
std::vector<HWND> g_verifyWindows;
UINT_PTR g_verifyTimerId = 0;

HANDLE g_workerThread = nullptr;
HANDLE g_workerReady = nullptr;
DWORD g_workerThreadId = 0;  // written once by CreateThread

constexpr UINT WM_PEEK_STOP = WM_APP + 1;
constexpr UINT WM_PEEK_TOGGLE = WM_APP + 2;       // lParam: ClickInfo*
constexpr UINT WM_PEEK_HOLD_START = WM_APP + 3;   // lParam: ClickInfo*
constexpr UINT WM_PEEK_HOLD_CANCEL = WM_APP + 4;
constexpr UINT WM_PEEK_TASK_VIEW = WM_APP + 5;
constexpr UINT WM_PEEK_SWITCH_DESKTOP = WM_APP + 6;  // wParam: 1 = next

// Post a copy of the click to the worker, which deletes it.
bool PostClickToWorker(UINT msg, const ClickInfo& info) {
    ClickInfo* copy = new ClickInfo(info);
    if (!PostThreadMessageW(g_workerThreadId, msg, 0, (LPARAM)copy)) {
        delete copy;
        return false;
    }
    return true;
}

// Click tracking for the subclass proc. Only the desktop windows are
// subclassed, and they live on Explorer's desktop thread, so this
// state is only ever touched from that one thread.
struct PendingDown {
    bool active = false;
    ClickInfo info;
    ULONGLONG downTime = 0;
    bool isDoubleClickEvent = false;
    bool holdArmed = false;  // the worker was told to start a hold timer
};

PendingDown g_pendingDown;

struct PendingMiddleDown {
    bool active = false;
    ClickInfo info;
};

PendingMiddleDown g_pendingMiddleDown;

// Captured in WM_MOUSEACTIVATE, which arrives before the click
// activates the desktop: at the button-down the desktop is already the
// foreground window, so a full-screen app that was in front would no
// longer be visible to GetForegroundWindow/SHQueryUserNotificationState.
HWND g_foregroundAtActivate = nullptr;
QUERY_USER_NOTIFICATION_STATE g_qunsAtActivate =
    QUNS_ACCEPTS_NOTIFICATIONS;
ULONGLONG g_activateTime = 0;
bool g_hasLastClick = false;
POINT g_lastClickPoint{};
ULONGLONG g_lastClickTime = 0;
// Whether the last click toggled the peek, so the second half of the
// same double-click can be ignored.
bool g_lastClickFired = false;

int g_wheelAccumulator = 0;
ULONGLONG g_lastWheelSwitch = 0;

// Every window actually subclassed, so unload cleanup doesn't depend
// on the desktop window layout (which changed as recently as Windows
// 11 24H2). Entries are removed in WM_NCDESTROY. The list is touched
// from the desktop thread, from Wh_ModAfterInit, and walked in
// Wh_ModUninit, hence the mutex; it is never held while removing a
// subclass, which waits on the desktop thread.
std::vector<HWND> g_subclassedWindows;
std::mutex g_subclassedMutex;

void TrackSubclassedWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_subclassedMutex);
    if (std::find(g_subclassedWindows.begin(), g_subclassedWindows.end(),
                  hwnd) == g_subclassedWindows.end()) {
        g_subclassedWindows.push_back(hwnd);
    }
}

void UntrackSubclassedWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_subclassedMutex);
    g_subclassedWindows.erase(
        std::remove(g_subclassedWindows.begin(),
                    g_subclassedWindows.end(), hwnd),
        g_subclassedWindows.end());
}

// ------------------------------------------------------------- class names

std::wstring GetClassNameStr(HWND hwnd) {
    wchar_t buffer[256];
    int len = GetClassNameW(hwnd, buffer, ARRAYSIZE(buffer));
    if (len <= 0) {
        return L"";
    }
    return std::wstring(buffer, len);
}

bool ClassIs(HWND hwnd, const wchar_t* name) {
    return _wcsicmp(GetClassNameStr(hwnd).c_str(), name) == 0;
}

bool IsDesktopParent(HWND hwnd) {
    return hwnd && (ClassIs(hwnd, L"Progman") || ClassIs(hwnd, L"WorkerW"));
}

// Start, Search, Task View and friends are hosted by shell experience
// processes in CoreWindow/XAML island windows. They shouldn't end a
// peek — the user hasn't picked an app yet.
bool IsShellHostProcess(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return false;
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }
    wchar_t path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != FALSE;
    CloseHandle(process);
    if (!ok) {
        return false;
    }
    const wchar_t* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    for (const wchar_t* name :
         {L"StartMenuExperienceHost.exe", L"SearchHost.exe",
          L"SearchApp.exe", L"SearchUI.exe", L"ShellExperienceHost.exe",
          L"ShellHost.exe", L"Widgets.exe", L"WidgetBoard.exe"}) {
        if (_wcsicmp(base, name) == 0) {
            return true;
        }
    }
    return false;
}

bool IsShellWindow(HWND hwnd) {
    if (!hwnd) {
        return true;
    }
    std::wstring cls = GetClassNameStr(hwnd);
    if (_wcsicmp(cls.c_str(), L"Windows.UI.Core.CoreWindow") == 0) {
        return IsShellHostProcess(hwnd);
    }
    return _wcsicmp(cls.c_str(), L"Progman") == 0 ||
           _wcsicmp(cls.c_str(), L"WorkerW") == 0 ||
           _wcsicmp(cls.c_str(), L"SHELLDLL_DefView") == 0 ||
           _wcsicmp(cls.c_str(), L"SysListView32") == 0 ||
           _wcsicmp(cls.c_str(), L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls.c_str(), L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(cls.c_str(), L"#32768") == 0 ||  // menus
           _wcsicmp(cls.c_str(), L"tooltips_class32") == 0 ||
           _wcsicmp(cls.c_str(),
                    L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           _wcsicmp(cls.c_str(), L"XamlExplorerHostIslandWindow") == 0 ||
           _wcsicmp(cls.c_str(), L"MultitaskingViewFrame") == 0;
}

// Start, Search, the notification center, quick settings, the tray
// overflow, menus and other shell popups. Clicking the wallpaper while
// one is open is how people close it, so that click mustn't peek.
bool IsShellFlyout(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    std::wstring cls = GetClassNameStr(hwnd);
    for (const wchar_t* name :
         {L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow",
          L"TopLevelWindowForOverflowXamlIsland", L"NotifyIconOverflowWindow",
          L"Xaml_WindowedPopupClass", L"#32768"}) {
        if (_wcsicmp(cls.c_str(), name) == 0) {
            return true;
        }
    }
    if (_wcsicmp(cls.c_str(), L"Progman") == 0 ||
        _wcsicmp(cls.c_str(), L"WorkerW") == 0 ||
        _wcsicmp(cls.c_str(), L"Shell_TrayWnd") == 0 ||
        _wcsicmp(cls.c_str(), L"Shell_SecondaryTrayWnd") == 0) {
        return false;
    }
    return IsShellHostProcess(hwnd);
}

// A dialog the desktop itself opened while peeking: delete
// confirmation, Properties, copy progress, a name conflict. Answering it
// isn't switching to an app, so it mustn't bring the windows back.
bool IsDesktopDialog(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return false;
    }
    std::wstring cls = GetClassNameStr(hwnd);
    if (_wcsicmp(cls.c_str(), L"#32770") == 0 ||
        _wcsicmp(cls.c_str(), L"OperationStatusWindow") == 0) {
        return true;
    }
    HWND owner = GetWindow(hwnd, GW_OWNER);
    return owner && IsDesktopParent(GetAncestor(owner, GA_ROOT));
}

// Alt+Tab and Task View hand the foreground to the picked app while
// Alt may still be held; those switches aren't taskbar clicks.
bool IsSwitcherWindow(HWND hwnd) {
    if (!hwnd) {
        return false;
    }
    std::wstring cls = GetClassNameStr(hwnd);
    return _wcsicmp(cls.c_str(), L"XamlExplorerHostIslandWindow") == 0 ||
           _wcsicmp(cls.c_str(), L"MultitaskingViewFrame") == 0 ||
           _wcsicmp(cls.c_str(), L"ForegroundStaging") == 0 ||
           _wcsicmp(cls.c_str(), L"TaskSwitcherWnd") == 0;
}

// ------------------------------------------------------------------- input

bool AnyModifierPhysicallyDown() {
    for (int vk : {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN}) {
        if (GetAsyncKeyState(vk) & 0x8000) {
            return true;
        }
    }
    return false;
}

// Press the keys in order, then release them in reverse. Called only
// when the user holds no modifier, so nothing combines with it.
void SendKeyCombo(std::initializer_list<WORD> keys) {
    std::vector<INPUT> inputs;
    auto add = [&inputs](WORD vk, bool up) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = vk;
        if (vk == VK_LWIN || vk == VK_LEFT || vk == VK_RIGHT) {
            input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
        }
        if (up) {
            input.ki.dwFlags |= KEYEVENTF_KEYUP;
        }
        inputs.push_back(input);
    };
    for (WORD vk : keys) {
        add(vk, false);
    }
    for (auto it = std::rbegin(keys); it != std::rend(keys); ++it) {
        add(*it, true);
    }
    SendInput((UINT)inputs.size(), inputs.data(), sizeof(INPUT));
}

bool IsPrimaryButtonPhysicallyDown() {
    int vk = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

bool BeyondDragThreshold(POINT a, POINT b) {
    return abs(a.x - b.x) > GetSystemMetrics(SM_CXDRAG) ||
           abs(a.y - b.y) > GetSystemMetrics(SM_CYDRAG);
}

// Rectangles only: unlike WindowFromPoint, nothing is sent to the
// taskbar thread.
bool IsCursorOverTaskbar() {
    POINT cursor;
    if (!GetCursorPos(&cursor)) {
        return false;
    }
    auto contains = [&cursor](HWND hwnd) {
        RECT rect;
        return hwnd && IsWindowVisible(hwnd) && GetWindowRect(hwnd, &rect) &&
               PtInRect(&rect, cursor);
    };
    if (contains(FindWindowW(L"Shell_TrayWnd", nullptr))) {
        return true;
    }
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary,
                                      L"Shell_SecondaryTrayWnd",
                                      nullptr)) != nullptr) {
        if (contains(secondary)) {
            return true;
        }
    }
    return false;
}

// ------------------------------------------------------------ toggle logic

// Post the tray's own Show Desktop toggle command. We run inside
// Explorer, so no synthesized Win+D (which would combine with held
// modifiers — Ctrl+Win+D creates a virtual desktop) and no clicking
// the Show Desktop button (a custom class that doesn't handle
// BM_CLICK). PostMessage keeps the worker from blocking on the
// taskbar thread.
bool ToggleDesktop() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    return tray && PostMessageW(tray, WM_COMMAND, MAKEWPARAM(407, 0), 0);
}

// Was a full-screen app in front when the mouse went down? The state
// is captured in the subclass proc at WM_MOUSEACTIVATE, before the
// click activates the desktop and the full-screen app loses the
// foreground.
bool IsFullscreenAtDown(HWND foreground,
                        QUERY_USER_NOTIFICATION_STATE quns) {
    // With the desktop or the taskbar in front, no full-screen app is
    // in front. QUNS_BUSY is left out: it is broader than "a
    // full-screen app is in front", and the window check below already
    // covers borderless full-screen.
    if (!foreground || !IsWindow(foreground) || IsShellWindow(foreground)) {
        return false;
    }
    if (quns == QUNS_RUNNING_D3D_FULL_SCREEN ||
        quns == QUNS_PRESENTATION_MODE) {
        return true;
    }
    // An ordinary maximized window with a title bar isn't full-screen,
    // even when it covers the whole monitor because the taskbar is set
    // to auto-hide.
    if (IsZoomed(foreground) &&
        (GetWindowLongW(foreground, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) {
        return false;
    }
    RECT rect;
    if (!GetWindowRect(foreground, &rect)) {
        return false;
    }
    HMONITOR monitor =
        MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    // Covers the whole monitor (borderless full-screen), as opposed to
    // a maximized window, which stops at the work area.
    return rect.left <= info.rcMonitor.left + 2 &&
           rect.top <= info.rcMonitor.top + 2 &&
           rect.right >= info.rcMonitor.right - 2 &&
           rect.bottom >= info.rcMonitor.bottom - 2;
}

// Whether the click on the wallpaper was the one that closed Start,
// Search or another shell flyout. Worker thread only.
bool ClickClosedFlyout(const ClickInfo& info) {
    if (IsShellFlyout(info.foregroundAtDown) ||
        GetTickCount64() - g_flyoutClosedAt < kFlyoutDismissMs) {
        Wh_Log(L"The click closed a shell flyout; ignoring it");
        return true;
    }
    return false;
}

// Whether a click (or hold) on the wallpaper should not start a peek.
// Worker thread only.
bool ShouldNotStartPeek(const ClickInfo& info) {
    if (ClickClosedFlyout(info)) {
        return true;
    }
    return g_settings.pauseWhileFullscreen &&
           IsFullscreenAtDown(info.foregroundAtDown, info.quns);
}

// ---------------------------------------------------------- window tracking

bool IsCloaked(HWND hwnd) {
    int cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked != 0;
}

struct CollectContext {
    HMONITOR monitor;   // only windows on this monitor; null for all
    bool includeOwned;  // owned popups (dialogs) too
    std::vector<HWND>* result;
};

BOOL CALLBACK CollectEnumProc(HWND hwnd, LPARAM lParam) {
    auto* context = (CollectContext*)lParam;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsCloaked(hwnd)) {
        return TRUE;
    }
    if (IsShellWindow(hwnd)) {
        return TRUE;
    }
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
        return TRUE;
    }
    if (!context->includeOwned && GetWindow(hwnd, GW_OWNER) &&
        !(exStyle & WS_EX_APPWINDOW)) {
        return TRUE;  // owned popup, follows its owner
    }
    if (context->monitor &&
        MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) !=
            context->monitor) {
        return TRUE;
    }
    context->result->push_back(hwnd);
    return TRUE;
}

// Top-to-bottom z-order, as EnumWindows returns them.
std::vector<HWND> CollectWindows(HMONITOR monitor, bool includeOwned) {
    std::vector<HWND> result;
    CollectContext context{monitor, includeOwned, &result};
    EnumWindows(CollectEnumProc, (LPARAM)&context);
    return result;
}

// Restore without activating, bottom-most first, so the original
// z-order is preserved and the app the user just switched to stays in
// front.
void RestoreTrackedWindows(HWND skip) {
    for (auto it = g_trackedWindows.rbegin(); it != g_trackedWindows.rend();
         ++it) {
        HWND hwnd = *it;
        if (hwnd != skip && IsWindow(hwnd) && IsIconic(hwnd)) {
            ShowWindowAsync(hwnd, SW_SHOWNOACTIVATE);
        }
    }
    g_trackedWindows.clear();
}

// ----------------------------------------------------------------- fly away
// The macOS Sonoma look: windows slide to the screen edges, leaving a
// sliver of each in view, and slide back when the peek ends. Worker
// thread only.
//
// While a window moves it is drawn by a DWM thumbnail on a transparent
// overlay, so the slide is smooth whatever the app is doing; the real
// window waits just off screen and is put in place when the slide ends.

constexpr int kSliverDip = 56;     // how much of a window stays in view
constexpr int kParkGapDip = 16;    // parked windows are this far off screen
constexpr wchar_t kOverlayClassName[] = L"WindhawkPeekDesktopSlideOverlay";

struct WindowImage;

struct FlownWindow {
    HWND hwnd;
    RECT original;  // where it was before the peek
    RECT target;    // at the screen edge
    RECT parked;    // fully off screen, past the target
    // Genie only: the window's picture from when the peek started,
    // drawn again when it pours back out.
    std::shared_ptr<WindowImage> image;
};

std::vector<FlownWindow> g_flown;
// Windows that couldn't be moved (elevated, hung, no free screen edge):
// minimized instead, and restored when the peek ends.
std::vector<HWND> g_flyMinimized;
bool g_overlayClassRegistered = false;

HMODULE GetThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&GetThisModule, &module);
    return module;
}

bool IsProcessElevated(HANDLE process) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token)) {
        return false;
    }
    TOKEN_ELEVATION elevation{};
    DWORD size = 0;
    bool elevated = GetTokenInformation(token, TokenElevation, &elevation,
                                        sizeof(elevation), &size) &&
                    elevation.TokenIsElevated;
    CloseHandle(token);
    return elevated;
}

// Explorer can't move windows of apps running as administrator (UIPI),
// and moving a hung window would never happen.
bool CanMoveWindow(HWND hwnd) {
    if (IsHungAppWindow(hwnd)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return false;
    }
    if (pid == GetCurrentProcessId()) {
        return true;
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }
    HANDLE token = nullptr;
    bool movable = false;
    if (OpenProcessToken(process, TOKEN_QUERY, &token)) {
        TOKEN_ELEVATION elevation{};
        DWORD size = 0;
        if (GetTokenInformation(token, TokenElevation, &elevation,
                                sizeof(elevation), &size)) {
            movable = !elevation.TokenIsElevated ||
                      IsProcessElevated(GetCurrentProcess());
        }
        CloseHandle(token);
    }
    CloseHandle(process);
    return movable;
}

BOOL CALLBACK CollectMonitorProc(HMONITOR, HDC, LPRECT rect, LPARAM lParam) {
    ((std::vector<RECT>*)lParam)->push_back(*rect);
    return TRUE;
}

bool OverlapsAnyMonitor(const RECT& area, const std::vector<RECT>& monitors) {
    for (const RECT& monitor : monitors) {
        RECT overlap;
        if (IntersectRect(&overlap, &area, &monitor)) {
            return true;
        }
    }
    return false;
}

// Slide toward the nearer side, leaving a sliver in view. A side only
// counts if the part pushed off the monitor doesn't land on another
// monitor; then the other side, the bottom and the top are tried.
bool ComputeFlyTarget(HWND hwnd, const RECT& rect,
                      const std::vector<RECT>& monitors, RECT* target,
                      RECT* parked) {
    HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    const RECT& mon = info.rcMonitor;
    const RECT& work = info.rcWork;
    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) {
        dpi = 96;
    }
    int sliver = MulDiv(kSliverDip, dpi, 96);
    int gap = MulDiv(kParkGapDip, dpi, 96);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    enum Edge { kLeft, kRight, kBottom, kTop };
    bool leftFirst = (rect.left + rect.right) / 2 < (mon.left + mon.right) / 2;
    Edge order[] = {leftFirst ? kLeft : kRight, leftFirst ? kRight : kLeft,
                    kBottom, kTop};
    for (Edge edge : order) {
        RECT to = rect;
        RECT park = rect;
        RECT offscreen;
        switch (edge) {
            case kLeft:
                to.left = work.left + sliver - width;
                to.right = to.left + width;
                park.right = mon.left - gap;
                park.left = park.right - width;
                offscreen = {park.left, rect.top, mon.left, rect.bottom};
                break;
            case kRight:
                to.left = work.right - sliver;
                to.right = to.left + width;
                park.left = mon.right + gap;
                park.right = park.left + width;
                offscreen = {mon.right, rect.top, park.right, rect.bottom};
                break;
            case kBottom:
                to.top = work.bottom - sliver;
                to.bottom = to.top + height;
                park.top = mon.bottom + gap;
                park.bottom = park.top + height;
                offscreen = {rect.left, mon.bottom, rect.right, park.bottom};
                break;
            case kTop:
                to.top = work.top + sliver - height;
                to.bottom = to.top + height;
                park.bottom = mon.top - gap;
                park.top = park.bottom - height;
                offscreen = {rect.left, park.top, rect.right, mon.top};
                break;
        }
        if (OverlapsAnyMonitor(offscreen, monitors)) {
            continue;
        }
        *target = to;
        *parked = park;
        return true;
    }
    return false;
}

// Position and size, so a window that resized itself meanwhile (e.g.
// a scaling change) comes back exactly as it was.
void MoveWindowAsync(HWND hwnd, const RECT& rect) {
    SetWindowPos(hwnd, nullptr, rect.left, rect.top,
                 rect.right - rect.left, rect.bottom - rect.top,
                 SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE |
                     SWP_ASYNCWINDOWPOS);
}

HWND CreateOverlay(RECT* bounds) {
    HMODULE module = GetThisModule();
    if (!g_overlayClassRegistered) {
        // DefWindowProcW as the window procedure: nothing of the mod
        // runs in the overlay, even if the class outlives it.
        WNDCLASSW wc{};
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = module;
        wc.lpszClassName = kOverlayClassName;
        if (!RegisterClassW(&wc) &&
            GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            return nullptr;
        }
        g_overlayClassRegistered = true;
    }
    bounds->left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    bounds->top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    bounds->right = bounds->left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    bounds->bottom = bounds->top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    // No redirection bitmap: the overlay itself is fully transparent, and
    // only the thumbnails on it are drawn.
    return CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
            WS_EX_NOREDIRECTIONBITMAP,
        kOverlayClassName, L"", WS_POPUP, bounds->left, bounds->top,
        bounds->right - bounds->left, bounds->bottom - bounds->top, nullptr,
        nullptr, module, nullptr);
}

void SetThumbnailRect(HTHUMBNAIL thumbnail, RECT rect, const RECT& bounds) {
    OffsetRect(&rect, -bounds.left, -bounds.top);
    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE |
                    DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
    props.rcDestination = rect;
    props.fVisible = TRUE;
    props.opacity = 255;
    props.fSourceClientAreaOnly = FALSE;
    DwmUpdateThumbnailProperties(thumbnail, &props);
}

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

// Paces the slide by the clock, one frame per display refresh. Not
// DwmFlush: it waits for DWM's next present, and when nothing changes
// on screen there may be none for a long time, which froze the worker
// and with it the whole mod.
class FrameClock {
   public:
    FrameClock() {
        timer_ = CreateWaitableTimerExW(
            nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_ALL_ACCESS);
        if (!timer_) {
            timer_ = CreateWaitableTimerW(nullptr, TRUE, nullptr);
        }
        QueryPerformanceFrequency(&frequency_);
        DWM_TIMING_INFO timing{};
        timing.cbSize = sizeof(timing);
        if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &timing)) &&
            timing.qpcRefreshPeriod > 0) {
            periodMs_ = (double)timing.qpcRefreshPeriod * 1000.0 /
                        (double)frequency_.QuadPart;
        }
        periodMs_ = std::clamp(periodMs_, 4.0, 34.0);
    }
    ~FrameClock() {
        if (timer_) {
            CloseHandle(timer_);
        }
    }
    FrameClock(const FrameClock&) = delete;
    FrameClock& operator=(const FrameClock&) = delete;

    void Wait(double ms) {
        if (timer_) {
            LARGE_INTEGER due;
            due.QuadPart = -(LONGLONG)(ms * 10000.0);
            if (SetWaitableTimer(timer_, &due, 0, nullptr, nullptr, FALSE)) {
                // Bounded, whatever the timer does.
                WaitForSingleObject(timer_, (DWORD)ms + 50);
                return;
            }
        }
        Sleep((DWORD)std::max(1.0, ms));
    }
    // Sleep until just after the screen's next refresh, so all of a
    // frame's updates are made early in the same refresh and are shown
    // together (thumbnail updates can't be batched: if a refresh falls
    // in the middle of them, some windows show the old frame, which
    // looks torn). Frames are also evenly spaced, whatever the updates
    // cost.
    void WaitFrame() {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        UINT64 t = (UINT64)now.QuadPart;
        DWM_TIMING_INFO timing{};
        timing.cbSize = sizeof(timing);
        double waitMs = periodMs_;
        if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &timing)) &&
            timing.qpcRefreshPeriod > 0 && timing.qpcVBlank > 0) {
            UINT64 period = timing.qpcRefreshPeriod;
            UINT64 vblank = timing.qpcVBlank;
            UINT64 next = vblank > t
                              ? vblank
                              : vblank + ((t - vblank) / period + 1) * period;
            // One update per refresh, never two in the same one.
            if (lastTarget_ && next < lastTarget_ + period / 2) {
                next += period;
            }
            lastTarget_ = next;
            UINT64 offset = (UINT64)frequency_.QuadPart / 1000;  // 1 ms
            waitMs = (double)(next + offset - t) * 1000.0 /
                     (double)frequency_.QuadPart;
        }
        Wait(std::clamp(waitMs, 0.5, 40.0));
    }

   private:
    HANDLE timer_ = nullptr;
    LARGE_INTEGER frequency_{};
    double periodMs_ = 1000.0 / 60.0;
    UINT64 lastTarget_ = 0;
};

double EaseInOutCubic(double t) {
    return t < 0.5 ? 4 * t * t * t : 1 - (-2 * t + 2) * (-2 * t + 2) *
                                             (-2 * t + 2) / 2;
}

struct SlideMove {
    HWND hwnd;
    RECT from;
    RECT to;
    RECT parked;
};

BOOL CALLBACK ZOrderEnumProc(HWND hwnd, LPARAM lParam) {
    ((std::vector<HWND>*)lParam)->push_back(hwnd);
    return TRUE;
}

// Slide the windows from `from` to `to`. Without an overlay (or with
// the animation turned off) they are simply moved.
void SlideWindows(std::vector<SlideMove> moves) {
    if (moves.empty()) {
        return;
    }
    int durationMs = g_settings.animationMs.load();
    RECT bounds{};
    HWND overlay = durationMs > 0 ? CreateOverlay(&bounds) : nullptr;
    if (!overlay) {
        for (const SlideMove& move : moves) {
            MoveWindowAsync(move.hwnd, move.to);
        }
        return;
    }

    // Current z-order, bottom-most first: later thumbnails are drawn on
    // top of earlier ones.
    std::vector<HWND> zOrder;
    EnumWindows(ZOrderEnumProc, (LPARAM)&zOrder);
    auto depth = [&zOrder](HWND hwnd) {
        return std::find(zOrder.begin(), zOrder.end(), hwnd) - zOrder.begin();
    };
    std::sort(moves.begin(), moves.end(),
              [&depth](const SlideMove& a, const SlideMove& b) {
                  return depth(a.hwnd) > depth(b.hwnd);
              });

    std::vector<HTHUMBNAIL> thumbnails(moves.size(), nullptr);
    for (size_t i = 0; i < moves.size(); i++) {
        if (SUCCEEDED(DwmRegisterThumbnail(overlay, moves[i].hwnd,
                                           &thumbnails[i]))) {
            SetThumbnailRect(thumbnails[i], moves[i].from, bounds);
        } else {
            thumbnails[i] = nullptr;
        }
    }
    FrameClock clock;
    SetWindowPos(overlay, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    clock.WaitFrame();
    clock.WaitFrame();

    // The thumbnails now cover the windows: park the real ones off
    // screen, so they don't show through while their thumbnails move.
    for (size_t i = 0; i < moves.size(); i++) {
        MoveWindowAsync(moves[i].hwnd,
                        thumbnails[i] ? moves[i].parked : moves[i].to);
    }
    clock.WaitFrame();
    clock.WaitFrame();

    LARGE_INTEGER frequency, start, now;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);
    for (;;) {
        QueryPerformanceCounter(&now);
        double t = (double)(now.QuadPart - start.QuadPart) * 1000.0 /
                   (double)frequency.QuadPart / durationMs;
        if (t >= 1) {
            break;
        }
        double e = EaseInOutCubic(t);
        for (size_t i = 0; i < moves.size(); i++) {
            if (!thumbnails[i]) {
                continue;
            }
            const RECT& a = moves[i].from;
            const RECT& b = moves[i].to;
            int dx = (int)((b.left - a.left) * e);
            int dy = (int)((b.top - a.top) * e);
            RECT rect = a;
            OffsetRect(&rect, dx, dy);
            SetThumbnailRect(thumbnails[i], rect, bounds);
        }
        clock.WaitFrame();
    }

    // Put the real windows where the thumbnails ended, give the apps a
    // moment to get there, then take the overlay away.
    for (size_t i = 0; i < moves.size(); i++) {
        if (thumbnails[i]) {
            SetThumbnailRect(thumbnails[i], moves[i].to, bounds);
            MoveWindowAsync(moves[i].hwnd, moves[i].to);
        }
    }
    clock.Wait(60);
    for (HTHUMBNAIL thumbnail : thumbnails) {
        if (thumbnail) {
            DwmUnregisterThumbnail(thumbnail);
        }
    }
    DestroyWindow(overlay);
}

// ------------------------------------------------------------------- genie
// The macOS Genie effect. When a peek starts, each window's picture is
// taken once (PrintWindow). The animation then draws that picture itself
// on the GPU (Direct2D on a DirectComposition overlay) in thin bands a
// couple of pixels tall, each with its own width: the sides curve
// smoothly, every frame is shown whole, and frames come at the display's
// own rate (Present waits for the next refresh). Meanwhile the real
// window waits off screen, where it stays while the peek lasts.

#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif

struct WindowImage {
    std::vector<uint32_t> pixels;  // premultiplied BGRA, top-down
    int width = 0;
    int height = 0;
    POINT offset{};  // the visible frame's top-left, from the window rect's
};

struct GenieMove {
    HWND hwnd;
    RECT window;  // where the window is shown when not in the taskbar
    RECT parked;  // off screen, while hidden
    // The picture to animate. Null for owned popups and shadow windows:
    // they vanish and come back with their owner instead of getting a
    // Genie of their own.
    std::shared_ptr<WindowImage> image;
};

// Where a window pours into: a spot on its monitor's taskbar, toward the
// middle (where Windows 11 puts the icons) and below the window.
struct GenieTarget {
    double iconLeft;
    double iconRight;
    double edge;  // the taskbar's middle line
    bool up;      // taskbar at the top
};

BOOL CALLBACK CollectTaskSwProc(HWND hwnd, LPARAM lParam) {
    WCHAR className[32];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"MSTaskSwWClass") == 0) {
        ((std::vector<HWND>*)lParam)->push_back(hwnd);
    }
    return TRUE;
}

// Where the window's taskbar button is, in screen pixels. Asks the
// taskbar the way Windows does for its own minimize animation: the
// shell hook's HSHELL_GETMINRECT, answered by the task band with the
// button's rectangle. We run inside Explorer, so the reply can be
// written straight into our struct. The taskbar on the window's own
// monitor is asked first.
bool GetTaskbarButtonRect(HWND hwnd, HMONITOR monitor, RECT* button) {
    static UINT shellHookMessage = RegisterWindowMessageW(L"SHELLHOOK");
    if (!shellHookMessage) {
        return false;
    }
    std::vector<HWND> trays;
    if (HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        trays.push_back(primary);
    }
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary,
                                      L"Shell_SecondaryTrayWnd",
                                      nullptr)) != nullptr) {
        trays.push_back(secondary);
    }
    std::stable_partition(trays.begin(), trays.end(), [monitor](HWND tray) {
        return MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST) == monitor;
    });
    for (HWND tray : trays) {
        DWORD pid = 0;
        GetWindowThreadProcessId(tray, &pid);
        if (pid != GetCurrentProcessId()) {
            continue;  // the reply would be written in another process
        }
        std::vector<HWND> targets;
        EnumChildWindows(tray, CollectTaskSwProc, (LPARAM)&targets);
        targets.push_back(tray);
        for (HWND target : targets) {
            // The reply is the rectangle filled in; the return value
            // isn't always set, so it isn't relied on.
            SHELLHOOKINFO info{hwnd, {}};
            DWORD_PTR result = 0;
            if (!SendMessageTimeoutW(target, shellHookMessage,
                                     HSHELL_GETMINRECT, (LPARAM)&info,
                                     SMTO_ABORTIFHUNG, 100, &result)) {
                continue;
            }
            const RECT& rc = info.rc;
            int width = rc.right - rc.left;
            int height = rc.bottom - rc.top;
            WCHAR className[32] = L"";
            GetClassNameW(target, className, ARRAYSIZE(className));
            Wh_Log(L"Genie: %s says %ld,%ld-%ld,%ld (returned %d)",
                   className, rc.left, rc.top, rc.right, rc.bottom,
                   (int)result);
            if (width > 0 && height > 0 && width < 600 && height < 600) {
                *button = rc;
                return true;
            }
        }
    }
    return false;
}

// The taskbar on this monitor, if it's shown along the top or bottom.
// Its window can be taller than what's drawn (a floating taskbar), but
// its middle is still the middle of the bar.
bool GetTaskbarRect(HMONITOR monitor, RECT* bar) {
    MONITORINFO info{sizeof(info)};
    GetMonitorInfoW(monitor, &info);
    const RECT& mon = info.rcMonitor;
    auto check = [&](HWND tray) {
        RECT rect, visible;
        if (!tray || !IsWindowVisible(tray) || !GetWindowRect(tray, &rect) ||
            MonitorFromWindow(tray, MONITOR_DEFAULTTONULL) != monitor ||
            !IntersectRect(&visible, &rect, &mon)) {
            return false;
        }
        int height = visible.bottom - visible.top;
        int width = visible.right - visible.left;
        // Only a horizontal bar that's on screen (not auto-hidden away).
        if (width < height || height < 8 ||
            height > (mon.bottom - mon.top) / 4) {
            return false;
        }
        *bar = visible;
        return true;
    };
    if (check(FindWindowW(L"Shell_TrayWnd", nullptr))) {
        return true;
    }
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary,
                                      L"Shell_SecondaryTrayWnd",
                                      nullptr)) != nullptr) {
        if (check(secondary)) {
            return true;
        }
    }
    return false;
}

// A taskbar button as it's drawn on screen, read through UI Automation:
// on Windows 11 the visible buttons are XAML, and only they know where
// they really are (the legacy task band can answer for a layout that
// isn't the one shown, e.g. with a restyled or floating taskbar).
struct TaskbarButton {
    std::wstring appId;  // AutomationId without its "Appid: " prefix
    std::wstring name;
    RECT rect;
};

template <typename T>
struct ComPtr {
    T* p = nullptr;
    ComPtr() = default;
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ~ComPtr() {
        if (p) {
            p->Release();
        }
    }
    T** put() { return &p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};

std::wstring TakeBstr(BSTR bstr) {
    std::wstring result = bstr ? bstr : L"";
    if (bstr) {
        SysFreeString(bstr);
    }
    return result;
}

std::vector<TaskbarButton> ReadTaskbarButtons() {
    std::vector<TaskbarButton> buttons;
    HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    {
        // CLSID_CUIAutomation
        static const CLSID kCUIAutomation = {
            0xff48dba4, 0x60ef, 0x4201,
            {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
        ComPtr<IUIAutomation> automation;
        if (SUCCEEDED(CoCreateInstance(kCUIAutomation, nullptr,
                                       CLSCTX_INPROC_SERVER,
                                       __uuidof(IUIAutomation),
                                       (void**)automation.put()))) {
            ComPtr<IUIAutomation2> automation2;
            if (SUCCEEDED(automation->QueryInterface(
                    __uuidof(IUIAutomation2), (void**)automation2.put()))) {
                automation2->put_ConnectionTimeout(300);
                automation2->put_TransactionTimeout(300);
            }
            VARIANT className;
            VariantInit(&className);
            className.vt = VT_BSTR;
            className.bstrVal =
                SysAllocString(L"Taskbar.TaskListButtonAutomationPeer");
            ComPtr<IUIAutomationCondition> condition;
            automation->CreatePropertyCondition(UIA_ClassNamePropertyId,
                                                className, condition.put());
            VariantClear(&className);

            std::vector<HWND> trays;
            if (HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr)) {
                trays.push_back(primary);
            }
            HWND secondary = nullptr;
            while ((secondary = FindWindowExW(nullptr, secondary,
                                              L"Shell_SecondaryTrayWnd",
                                              nullptr)) != nullptr) {
                trays.push_back(secondary);
            }
            for (HWND tray : trays) {
                ComPtr<IUIAutomationElement> root;
                ComPtr<IUIAutomationElementArray> found;
                if (!condition ||
                    FAILED(automation->ElementFromHandle(tray, root.put())) ||
                    !root ||
                    FAILED(root->FindAll(TreeScope_Descendants, condition.p,
                                         found.put())) ||
                    !found) {
                    continue;
                }
                int count = 0;
                found->get_Length(&count);
                for (int i = 0; i < count; i++) {
                    ComPtr<IUIAutomationElement> element;
                    if (FAILED(found->GetElement(i, element.put())) ||
                        !element) {
                        continue;
                    }
                    TaskbarButton button{};
                    BSTR text = nullptr;
                    element->get_CurrentAutomationId(&text);
                    button.appId = TakeBstr(text);
                    text = nullptr;
                    element->get_CurrentName(&text);
                    button.name = TakeBstr(text);
                    if (FAILED(element->get_CurrentBoundingRectangle(
                            &button.rect)) ||
                        IsRectEmpty(&button.rect)) {
                        continue;
                    }
                    if (_wcsnicmp(button.appId.c_str(), L"Appid: ", 7) == 0) {
                        button.appId.erase(0, 7);
                    }
                    buttons.push_back(std::move(button));
                }
            }
        }
    }
    if (SUCCEEDED(init)) {
        CoUninitialize();
    }
    return buttons;
}

// The app ID the taskbar groups a window under, if the window sets one
// (most don't: then the taskbar goes by the program file).
std::wstring GetWindowAppId(HWND hwnd) {
    // PKEY_AppUserModel_ID
    static const PROPERTYKEY kAppUserModelId = {
        {0x9F4C2855, 0x9F79, 0x4B39,
         {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        5};
    std::wstring result;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, __uuidof(IPropertyStore),
                                              (void**)&store)) &&
        store) {
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(kAppUserModelId, &value)) &&
            value.vt == VT_LPWSTR && value.pwszVal) {
            result = value.pwszVal;
        }
        PropVariantClear(&value);
        store->Release();
    }
    return result;
}

std::wstring GetWindowExePath(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring result;
    if (HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR path[MAX_PATH];
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            result.assign(path, size);
        }
        CloseHandle(process);
    }
    return result;
}

bool EndsWithNoCase(const std::wstring& text, const std::wstring& end) {
    return text.size() >= end.size() &&
           _wcsicmp(text.c_str() + text.size() - end.size(), end.c_str()) ==
               0;
}

// The window's own button: the one with its app ID, or else the one for
// its program file (the taskbar's IDs for those end in the file's path,
// like "{known folder}\Google\Chrome\Application\chrome.exe").
// Among several (buttons not combined), the one named after the window.
bool FindWindowButton(HWND hwnd, const std::vector<TaskbarButton>& buttons,
                      RECT* rect) {
    if (buttons.empty()) {
        return false;
    }
    std::wstring appId = GetWindowAppId(hwnd);
    std::wstring exePath = GetWindowExePath(hwnd);
    std::wstring exeName;
    size_t slash = exePath.find_last_of(L'\\');
    if (slash != std::wstring::npos) {
        exeName = exePath.substr(slash);  // with the backslash
    }
    WCHAR title[256] = L"";
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));

    const TaskbarButton* best = nullptr;
    int bestScore = 0;
    for (const TaskbarButton& button : buttons) {
        int score = 0;
        if (!appId.empty() && _wcsicmp(button.appId.c_str(), appId.c_str()) == 0) {
            score = 4;
        } else if (!exePath.empty() &&
                   (_wcsicmp(button.appId.c_str(), exePath.c_str()) == 0 ||
                    (!exeName.empty() && EndsWithNoCase(button.appId, exeName)))) {
            score = 2;
        }
        if (score && title[0] && wcsstr(button.name.c_str(), title)) {
            score++;
        }
        if (score > bestScore) {
            best = &button;
            bestScore = score;
        }
    }
    if (!best) {
        Wh_Log(L"Genie: no button matches app ID '%s' or %s",
               appId.c_str(), exeName.c_str());
        return false;
    }
    *rect = best->rect;
    Wh_Log(L"Genie: button '%s' (%s)", best->name.c_str(),
           best->appId.c_str());
    return true;
}

GenieTarget GetGenieTarget(HWND hwnd, const RECT& rect,
                           const std::vector<TaskbarButton>& buttons) {
    GenieTarget target{};
    HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    GetMonitorInfoW(monitor, &info);
    const RECT& mon = info.rcMonitor;
    const RECT& work = info.rcWork;
    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) {
        dpi = 96;
    }
    double iconWidth = MulDiv(44, dpi, 96);
    RECT bar;
    if (GetTaskbarRect(monitor, &bar)) {
        // The taskbar as it is on screen (floating, auto-hiding or
        // restyled ones don't show in the work area).
        double middle = (bar.top + bar.bottom) / 2.0;
        target.up = middle < (mon.top + mon.bottom) / 2.0;
        target.edge = middle;
    } else if (work.top > mon.top && work.bottom >= mon.bottom) {
        target.up = true;
        target.edge = (mon.top + work.top) / 2.0;
    } else {
        target.up = false;
        target.edge = work.bottom < mon.bottom
                          ? (work.bottom + mon.bottom) / 2.0
                          : mon.bottom - MulDiv(24, dpi, 96);
    }

    // Into the app's own taskbar button, when the taskbar says where it
    // is. A taskbar on the left or right can't be poured into sideways,
    // so there the old guess is used.
    RECT button;
    bool toButton = (FindWindowButton(hwnd, buttons, &button) ||
                     GetTaskbarButtonRect(hwnd, monitor, &button)) &&
                    button.right > work.left && button.left < work.right;
    double center;
    if (toButton) {
        center = (button.left + button.right) / 2.0;
        iconWidth = std::clamp((button.right - button.left) * 0.8,
                               iconWidth * 0.5, iconWidth);
        double middle = (button.top + button.bottom) / 2.0;
        // An auto-hidden taskbar's buttons can be past the screen edge.
        target.edge =
            std::clamp(middle, (double)mon.top, (double)mon.bottom);
        target.up = middle < (mon.top + mon.bottom) / 2.0;
        Wh_Log(L"Genie: taskbar button at %ld,%ld-%ld,%ld", button.left,
               button.top, button.right, button.bottom);
    } else {
        double monCenter = (mon.left + mon.right) / 2.0;
        double winCenter = (rect.left + rect.right) / 2.0;
        center = monCenter + (winCenter - monCenter) * 0.4;
        Wh_Log(L"Genie: no taskbar button to aim at");
    }
    center = std::clamp(center, mon.left + iconWidth / 2,
                        mon.right - iconWidth / 2);
    target.iconLeft = center - iconWidth / 2;
    target.iconRight = center + iconWidth / 2;
    return target;
}

double Clamp01(double v) { return std::clamp(v, 0.0, 1.0); }
double Lerp(double a, double b, double t) { return a + (b - a) * t; }
double SmoothStep(double t) { return t * t * (3 - 2 * t); }

bool IsWindows11() {
    static int cached = -1;
    if (cached < 0) {
        using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
        auto rtlGetVersion = (RtlGetVersion_t)(void*)GetProcAddress(
            GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
        RTL_OSVERSIONINFOW version{};
        version.dwOSVersionInfoSize = sizeof(version);
        cached = rtlGetVersion && rtlGetVersion(&version) == 0 &&
                         version.dwBuildNumber >= 22000
                     ? 1
                     : 0;
    }
    return cached == 1;
}

// Windows 11 draws windows with rounded corners; the picture has square
// ones, so cut them the same way (with a soft edge).
void RoundCorners(WindowImage& image, int radius) {
    radius = std::min({radius, image.width / 2, image.height / 2});
    if (radius <= 0) {
        return;
    }
    for (int cy = 0; cy < radius; cy++) {
        for (int cx = 0; cx < radius; cx++) {
            double dx = radius - cx - 0.5;
            double dy = radius - cy - 0.5;
            double coverage =
                std::clamp(radius - std::sqrt(dx * dx + dy * dy) + 0.5, 0.0,
                           1.0);
            if (coverage >= 1) {
                continue;
            }
            int xs[] = {cx, image.width - 1 - cx};
            int ys[] = {cy, image.height - 1 - cy};
            for (int y : ys) {
                for (int x : xs) {
                    uint32_t& pixel = image.pixels[(size_t)y * image.width + x];
                    uint32_t out = 0;
                    for (int shift = 0; shift < 32; shift += 8) {
                        uint32_t channel = (pixel >> shift) & 0xFF;
                        out |= (uint32_t)(channel * coverage + 0.5) << shift;
                    }
                    pixel = out;
                }
            }
        }
    }
}

// Whether the window says it's drawn see-through: click-through, or a
// layered window with a color key or less than full opacity. Many
// opaque windows (browsers among them) are layered too, so being
// layered alone says nothing; the picture is checked instead.
bool IsSeeThrough(HWND hwnd) {
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TRANSPARENT) {
        return true;
    }
    if (!(exStyle & WS_EX_LAYERED)) {
        return false;
    }
    COLORREF key;
    BYTE alpha = 255;
    DWORD flags = 0;
    if (!GetLayeredWindowAttributes(hwnd, &key, &alpha, &flags)) {
        return false;  // per-pixel alpha or never set: check the picture
    }
    return (flags & LWA_COLORKEY) || ((flags & LWA_ALPHA) && alpha < 250);
}

// The window's picture as it looks now, cropped to its visible frame.
// Null if the app doesn't answer, the window is see-through or tiny, or
// the picture came out empty.
std::shared_ptr<WindowImage> CaptureWindow(HWND hwnd) {
    RECT windowRect;
    if (!GetWindowRect(hwnd, &windowRect)) {
        return nullptr;
    }
    int width = windowRect.right - windowRect.left;
    int height = windowRect.bottom - windowRect.top;
    WCHAR className[64] = L"";
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) {
        dpi = 96;
    }
    // Real app windows are bigger than this; thin ones are edges, glows
    // or bars, which would show as dark lines pouring down.
    int minSize = MulDiv(80, dpi, 96);
    if (width < minSize || height < minSize || width > 8192 ||
        height > 8192 || IsSeeThrough(hwnd)) {
        Wh_Log(L"Genie: no picture for %s (%dx%d, see-through: %d)",
               className, width, height, IsSeeThrough(hwnd) ? 1 : 0);
        return nullptr;
    }
    // PrintWindow waits for the app; skip one that isn't answering.
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(hwnd, WM_NULL, 0, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 150, &result)) {
        return nullptr;
    }

    BITMAPINFO bitmapInfo{};
    bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height;  // top-down
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;
    HDC memoryDc = CreateCompatibleDC(nullptr);
    if (!memoryDc) {
        return nullptr;
    }
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(memoryDc, &bitmapInfo, DIB_RGB_COLORS,
                                      &bits, nullptr, 0);
    if (!bitmap) {
        DeleteDC(memoryDc);
        return nullptr;
    }
    HGDIOBJ previous = SelectObject(memoryDc, bitmap);
    bool printed = PrintWindow(hwnd, memoryDc, PW_RENDERFULLCONTENT) != FALSE;
    GdiFlush();

    std::shared_ptr<WindowImage> image;
    if (printed) {
        RECT frame;
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                         &frame, sizeof(frame))) ||
            !IntersectRect(&frame, &frame, &windowRect)) {
            frame = windowRect;
        }
        image = std::make_shared<WindowImage>();
        image->width = frame.right - frame.left;
        image->height = frame.bottom - frame.top;
        image->offset = {frame.left - windowRect.left,
                         frame.top - windowRect.top};
        image->pixels.resize((size_t)image->width * image->height);
        const uint32_t* source = (const uint32_t*)bits;
        size_t lit = 0;
        size_t clear = 0;
        for (int y = 0; y < image->height; y++) {
            const uint32_t* row =
                source + (size_t)(y + image->offset.y) * width + image->offset.x;
            uint32_t* out = &image->pixels[(size_t)y * image->width];
            for (int x = 0; x < image->width; x++) {
                uint32_t color = row[x] & 0x00FFFFFF;
                lit += color != 0;
                clear += (row[x] >> 24) == 0 && color == 0;
                out[x] = color | 0xFF000000;  // opaque
            }
        }
        // Some apps print nothing; a black window pouring into the
        // taskbar would look broken, so don't animate those.
        // A layered window drawn with per-pixel alpha (a glow, a shadow,
        // an overlay) has clear parts, which come out as empty pixels and
        // would show as black. An ordinary window's picture is solid.
        bool layered = GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED;
        size_t total = image->pixels.size();
        if (lit < total / 100 || (layered && clear > total / 10)) {
            Wh_Log(L"Genie: picture of %s came out empty or clear "
                   L"(%zu%% clear)",
                   className, clear * 100 / total);
            image.reset();
        } else {
            Wh_Log(L"Genie: picture of %s (%dx%d)", className, image->width,
                   image->height);
            if (IsWindows11() && !IsZoomed(hwnd)) {
                RoundCorners(*image, MulDiv(8, dpi, 96));
            }
        }
    }
    SelectObject(memoryDc, previous);
    DeleteObject(bitmap);
    DeleteDC(memoryDc);
    return image;
}

template <typename T>
void SafeRelease(T*& pointer) {
    if (pointer) {
        pointer->Release();
        pointer = nullptr;
    }
}

// Direct2D drawing into a swap chain shown by DirectComposition on the
// overlay window. Worker thread only, for the length of one animation.
class GenieRenderer {
   public:
    GenieRenderer() = default;
    GenieRenderer(const GenieRenderer&) = delete;
    GenieRenderer& operator=(const GenieRenderer&) = delete;
    ~GenieRenderer() { Release(); }

    bool Init(HWND overlay, UINT width, UINT height) {
        D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0,
                                      D3D_FEATURE_LEVEL_10_1,
                                      D3D_FEATURE_LEVEL_10_0};
        HRESULT hr = D3D11CreateDevice(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, ARRAYSIZE(levels),
            D3D11_SDK_VERSION, &d3d_, nullptr, nullptr);
        if (FAILED(hr)) {
            hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
                                   D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels,
                                   ARRAYSIZE(levels), D3D11_SDK_VERSION,
                                   &d3d_, nullptr, nullptr);
        }
        if (FAILED(hr) ||
            FAILED(d3d_->QueryInterface(__uuidof(IDXGIDevice1),
                                        (void**)&dxgi_))) {
            return Fail(L"device", hr);
        }
        // Draw at most one frame ahead, so the animation follows the
        // clock closely.
        dxgi_->SetMaximumFrameLatency(1);

        IDXGIAdapter* adapter = nullptr;
        IDXGIFactory2* factory = nullptr;
        hr = dxgi_->GetAdapter(&adapter);
        if (SUCCEEDED(hr)) {
            hr = adapter->GetParent(__uuidof(IDXGIFactory2), (void**)&factory);
            adapter->Release();
        }
        if (FAILED(hr)) {
            return Fail(L"factory", hr);
        }
        DXGI_SWAP_CHAIN_DESC1 desc{};
        desc.Width = width;
        desc.Height = height;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.Scaling = DXGI_SCALING_STRETCH;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        desc.Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
        hr = factory->CreateSwapChainForComposition(d3d_, &desc, nullptr,
                                                    &swapChain_);
        factory->Release();
        if (FAILED(hr)) {
            return Fail(L"swap chain", hr);
        }
        IDXGISwapChain2* swapChain2 = nullptr;
        if (SUCCEEDED(swapChain_->QueryInterface(__uuidof(IDXGISwapChain2),
                                                 (void**)&swapChain2))) {
            swapChain2->SetMaximumFrameLatency(1);
            frameWait_ = swapChain2->GetFrameLatencyWaitableObject();
            swapChain2->Release();
        }

        D2D1_FACTORY_OPTIONS options{};
        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                               __uuidof(ID2D1Factory1), &options,
                               (void**)&d2dFactory_);
        if (SUCCEEDED(hr)) {
            hr = d2dFactory_->CreateDevice(dxgi_, &d2dDevice_);
        }
        if (SUCCEEDED(hr)) {
            hr = d2dDevice_->CreateDeviceContext(
                D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &context_);
        }
        if (FAILED(hr)) {
            return Fail(L"Direct2D", hr);
        }
        IDXGISurface* surface = nullptr;
        hr = swapChain_->GetBuffer(0, __uuidof(IDXGISurface),
                                   (void**)&surface);
        if (SUCCEEDED(hr)) {
            D2D1_BITMAP_PROPERTIES1 props{};
            props.pixelFormat = {DXGI_FORMAT_B8G8R8A8_UNORM,
                                 D2D1_ALPHA_MODE_PREMULTIPLIED};
            props.dpiX = 96;
            props.dpiY = 96;
            props.bitmapOptions =
                D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW;
            hr = context_->CreateBitmapFromDxgiSurface(surface, &props,
                                                       &target_);
            surface->Release();
        }
        if (FAILED(hr)) {
            return Fail(L"target", hr);
        }
        context_->SetTarget(target_);
        context_->SetUnitMode(D2D1_UNIT_MODE_PIXELS);

        hr = DCompositionCreateDevice(dxgi_, __uuidof(IDCompositionDevice),
                                      (void**)&composition_);
        if (SUCCEEDED(hr)) {
            hr = composition_->CreateTargetForHwnd(overlay, TRUE,
                                                   &compositionTarget_);
        }
        if (SUCCEEDED(hr)) {
            hr = composition_->CreateVisual(&visual_);
        }
        if (SUCCEEDED(hr)) {
            hr = visual_->SetContent(swapChain_);
        }
        if (SUCCEEDED(hr)) {
            hr = compositionTarget_->SetRoot(visual_);
        }
        if (FAILED(hr)) {
            return Fail(L"composition", hr);
        }
        maxBitmapSize_ = context_->GetMaximumBitmapSize();
        return true;
    }

    // The caller releases the bitmap.
    ID2D1Bitmap1* Upload(const WindowImage& image) {
        if ((UINT32)image.width > maxBitmapSize_ ||
            (UINT32)image.height > maxBitmapSize_) {
            return nullptr;
        }
        D2D1_BITMAP_PROPERTIES1 props{};
        props.pixelFormat = {DXGI_FORMAT_B8G8R8A8_UNORM,
                             D2D1_ALPHA_MODE_PREMULTIPLIED};
        props.dpiX = 96;
        props.dpiY = 96;
        ID2D1Bitmap1* bitmap = nullptr;
        if (FAILED(context_->CreateBitmap(
                D2D1_SIZE_U{(UINT32)image.width, (UINT32)image.height},
                image.pixels.data(), image.width * 4, &props, &bitmap))) {
            return nullptr;
        }
        return bitmap;
    }

    // Waits until the screen can take another frame, so each one is
    // drawn for the moment it will actually be shown.
    void WaitForFrame() {
        if (frameWait_) {
            WaitForSingleObjectEx(frameWait_, 100, FALSE);
        }
    }

    ID2D1DeviceContext* Begin() {
        context_->BeginDraw();
        context_->Clear(D2D1_COLOR_F{0, 0, 0, 0});
        return context_;
    }

    // Shows the frame; waits for the next refresh once a frame is
    // queued, which paces the animation.
    bool Present() {
        if (FAILED(context_->EndDraw()) ||
            FAILED(swapChain_->Present(1, 0))) {
            return false;
        }
        if (!committed_) {
            composition_->Commit();
            committed_ = true;
        }
        return true;
    }

    void Release() {
        if (frameWait_) {
            CloseHandle(frameWait_);
            frameWait_ = nullptr;
        }
        SafeRelease(visual_);
        SafeRelease(compositionTarget_);
        if (composition_) {
            composition_->Commit();
        }
        SafeRelease(composition_);
        if (context_) {
            context_->SetTarget(nullptr);
        }
        SafeRelease(target_);
        SafeRelease(context_);
        SafeRelease(d2dDevice_);
        SafeRelease(d2dFactory_);
        SafeRelease(swapChain_);
        SafeRelease(dxgi_);
        SafeRelease(d3d_);
    }

   private:
    bool Fail(const wchar_t* what, HRESULT hr) {
        Wh_Log(L"Genie: can't set up %s (0x%08X)", what, (unsigned)hr);
        Release();
        return false;
    }

    ID3D11Device* d3d_ = nullptr;
    IDXGIDevice1* dxgi_ = nullptr;
    IDXGISwapChain1* swapChain_ = nullptr;
    ID2D1Factory1* d2dFactory_ = nullptr;
    ID2D1Device* d2dDevice_ = nullptr;
    ID2D1DeviceContext* context_ = nullptr;
    ID2D1Bitmap1* target_ = nullptr;
    IDCompositionDevice* composition_ = nullptr;
    IDCompositionTarget* compositionTarget_ = nullptr;
    IDCompositionVisual* visual_ = nullptr;
    HANDLE frameWait_ = nullptr;
    UINT32 maxBitmapSize_ = 0;
    bool committed_ = false;
};

// Draw one window at progress p: 0 is the window in place, 1 is all of
// it inside the taskbar.
void DrawGenie(ID2D1DeviceContext* context, ID2D1Bitmap1* bitmap,
               const WindowImage& image, const RECT& frame,
               const GenieTarget& target, const RECT& bounds, double p) {
    // Work in "down" coordinates (toward the taskbar is +y), so a taskbar
    // at the top is the same math flipped.
    double sign = target.up ? -1 : 1;
    double top = target.up ? -frame.bottom : frame.top;
    double bottom = target.up ? -frame.top : frame.bottom;
    double edge = std::max(sign * target.edge, bottom);

    // First the bottom stretches down to the taskbar while the sides
    // curve in; then the whole window pours down after it.
    double bend = EaseInOutCubic(Clamp01(p / 0.5));
    double pour = EaseInOutCubic(Clamp01((p - 0.3) / 0.7));
    double yBottom = Lerp(bottom, edge, bend);
    double yTop = Lerp(top, edge, pour);
    double span = std::max(1.0, edge - top);
    double height = yBottom - yTop;
    if (height < 0.5) {
        return;
    }

    // Bands about two pixels tall on screen, at most one per row of the
    // picture. Their top and bottom edges sit on whole pixels, so bands
    // meet exactly with no seams; the sides stay smooth (anti-aliased).
    int bands = std::clamp((int)std::ceil(height / 2), 1, image.height);
    double previousEdge = std::round(yTop);
    for (int i = 0; i < bands; i++) {
        double y1 = std::round(yTop + height * (i + 1) / bands);
        double y0 = previousEdge;
        if (y1 <= y0) {
            continue;
        }
        previousEdge = y1;
        double middle = (y0 + y1) / 2;
        double pinch = bend * SmoothStep(Clamp01((middle - top) / span));
        double left = Lerp(frame.left, target.iconLeft, pinch);
        double right = Lerp(frame.right, target.iconRight, pinch);

        double s0 = (double)image.height * i / bands;
        double s1 = (double)image.height * (i + 1) / bands;
        D2D1_RECT_F source =
            target.up ? D2D1_RECT_F{0, (float)(image.height - s1),
                                    (float)image.width,
                                    (float)(image.height - s0)}
                      : D2D1_RECT_F{0, (float)s0, (float)image.width,
                                    (float)s1};
        float screenA = (float)(y0 * sign - bounds.top);
        float screenB = (float)(y1 * sign - bounds.top);
        D2D1_RECT_F dest{(float)(left - bounds.left), std::min(screenA, screenB),
                         (float)(right - bounds.left),
                         std::max(screenA, screenB)};
        context->DrawBitmap(bitmap, &dest, 1.0f,
                            D2D1_INTERPOLATION_MODE_LINEAR, &source, nullptr);
    }
}

// Pour the windows into the taskbar (in = true) or back out of it.
void GenieWindows(std::vector<GenieMove> moves, bool in) {
    if (moves.empty()) {
        return;
    }
    auto moveAll = [&moves](bool toParked) {
        for (const GenieMove& move : moves) {
            MoveWindowAsync(move.hwnd, toParked ? move.parked : move.window);
        }
    };
    int durationMs = g_settings.animationMs.load();
    bool anyImage = std::any_of(moves.begin(), moves.end(),
                                [](const GenieMove& move) {
                                    return move.image != nullptr;
                                });
    RECT bounds{};
    HWND overlay =
        durationMs > 0 && anyImage ? CreateOverlay(&bounds) : nullptr;
    if (!overlay) {
        moveAll(in);
        return;
    }
    GenieRenderer renderer;
    if (!renderer.Init(overlay, bounds.right - bounds.left,
                       bounds.bottom - bounds.top)) {
        DestroyWindow(overlay);
        moveAll(in);
        return;
    }

    // Bottom-most first, so windows in front are drawn last.
    std::vector<HWND> zOrder;
    EnumWindows(ZOrderEnumProc, (LPARAM)&zOrder);
    auto depth = [&zOrder](HWND hwnd) {
        return std::find(zOrder.begin(), zOrder.end(), hwnd) - zOrder.begin();
    };
    std::sort(moves.begin(), moves.end(),
              [&depth](const GenieMove& a, const GenieMove& b) {
                  return depth(a.hwnd) > depth(b.hwnd);
              });

    struct Item {
        const WindowImage* image;
        ID2D1Bitmap1* bitmap;
        RECT frame;
        GenieTarget target;
    };
    ULONGLONG readStart = GetTickCount64();
    std::vector<TaskbarButton> buttons = ReadTaskbarButtons();
    Wh_Log(L"Genie: %zu taskbar buttons read in %llu ms", buttons.size(),
           GetTickCount64() - readStart);
    std::vector<Item> items;
    for (const GenieMove& move : moves) {
        if (!move.image) {
            continue;
        }
        ID2D1Bitmap1* bitmap = renderer.Upload(*move.image);
        if (!bitmap) {
            continue;
        }
        RECT frame;
        frame.left = move.window.left + move.image->offset.x;
        frame.top = move.window.top + move.image->offset.y;
        frame.right = frame.left + move.image->width;
        frame.bottom = frame.top + move.image->height;
        items.push_back({move.image.get(), bitmap, frame,
                         GetGenieTarget(move.hwnd, move.window, buttons)});
    }

    bool ok = true;
    auto drawFrame = [&](double p, bool waited = false) {
        if (!ok) {
            return;
        }
        if (!waited) {
            renderer.WaitForFrame();
        }
        ID2D1DeviceContext* context = renderer.Begin();
        for (const Item& item : items) {
            DrawGenie(context, item.bitmap, *item.image, item.frame,
                      item.target, bounds, p);
        }
        ok = renderer.Present();
    };

    double startP = in ? 0 : 1;
    drawFrame(startP);
    SetWindowPos(overlay, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    // A couple of refreshes, so the pictures are on screen before the
    // real windows move away from under them.
    drawFrame(startP);
    drawFrame(startP);
    if (in) {
        moveAll(true);
        drawFrame(0);
        drawFrame(0);
    }

    LARGE_INTEGER frequency, start, now;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);
    int frames = 0;
    // Each frame shows where the animation will be one refresh from
    // now, when that frame reaches the screen.
    DWM_TIMING_INFO timing{};
    timing.cbSize = sizeof(timing);
    double refreshMs = 1000.0 / 60;
    if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &timing)) &&
        timing.qpcRefreshPeriod) {
        refreshMs = (double)timing.qpcRefreshPeriod * 1000.0 /
                    (double)frequency.QuadPart;
    }
    while (ok) {
        renderer.WaitForFrame();
        QueryPerformanceCounter(&now);
        double t = ((double)(now.QuadPart - start.QuadPart) * 1000.0 /
                        (double)frequency.QuadPart +
                    refreshMs) /
                   durationMs;
        if (t >= 1) {
            break;
        }
        drawFrame(in ? t : 1 - t, true);
        frames++;
    }
    drawFrame(in ? 1 : 0);

    if (!in) {
        // Back where the pictures ended; keep showing them for a few
        // refreshes while the apps get there.
        moveAll(false);
        for (int i = 0; i < 4; i++) {
            drawFrame(0);
        }
    } else if (!ok) {
        moveAll(true);
    }
    Wh_Log(L"Genie: %d frames in %d ms, %zu windows drawn%s", frames,
           durationMs, items.size(), ok ? L"" : L" (drawing failed)");

    for (Item& item : items) {
        SafeRelease(item.bitmap);
    }
    renderer.Release();
    DestroyWindow(overlay);
}

// ------------------------------------------------- remembering parked windows
// Genie windows wait off screen. If Explorer crashes meanwhile, the mod
// would forget them, so they're also written to the mod's storage and
// put back when the mod starts again.

constexpr wchar_t kParkedValueName[] = L"ParkedWindows";

void SaveParkedWindows() {
    if (!g_peekGenie || g_flown.empty()) {
        Wh_DeleteValue(kParkedValueName);
        return;
    }
    std::wstring value;
    wchar_t entry[160];
    for (const FlownWindow& flown : g_flown) {
        swprintf_s(entry, L"%llx,%ld,%ld,%ld,%ld,%ld,%ld;",
                   (unsigned long long)(ULONG_PTR)flown.hwnd,
                   flown.original.left, flown.original.top,
                   flown.original.right, flown.original.bottom,
                   flown.parked.left, flown.parked.top);
        value += entry;
    }
    Wh_SetStringValue(kParkedValueName, value.c_str());
}

// Worker thread, at start.
void RecoverParkedWindows() {
    std::vector<wchar_t> buffer(32768);
    size_t length =
        Wh_GetStringValue(kParkedValueName, buffer.data(), buffer.size());
    if (!length) {
        return;
    }
    Wh_DeleteValue(kParkedValueName);
    int recovered = 0;
    const wchar_t* p = buffer.data();
    while (*p) {
        unsigned long long handle = 0;
        RECT original{};
        POINT parked{};
        int consumed = 0;
        if (swscanf_s(p, L"%llx,%ld,%ld,%ld,%ld,%ld,%ld;%n", &handle,
                      &original.left, &original.top, &original.right,
                      &original.bottom, &parked.x, &parked.y,
                      &consumed) < 7 ||
            consumed <= 0) {
            break;
        }
        p += consumed;
        HWND hwnd = (HWND)(ULONG_PTR)handle;
        RECT now;
        // Only if it's still parked: the handle may be reused by now.
        if (IsWindow(hwnd) && GetWindowRect(hwnd, &now) &&
            abs(now.left - parked.x) <= 2 && abs(now.top - parked.y) <= 2) {
            MoveWindowAsync(hwnd, original);
            recovered++;
        }
    }
    if (recovered) {
        Wh_Log(L"Put back %d windows left hidden by a previous run",
               recovered);
    }
}

// Slide the windows (top-to-bottom z-order, owned popups included) to
// the screen edges. False if nothing was hidden.
bool FlyAway(const std::vector<HWND>& windows, bool genie) {
    g_flown.clear();
    g_flyMinimized.clear();
    std::vector<RECT> monitors;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorProc,
                        (LPARAM)&monitors);

    struct Plan {
        HWND hwnd;
        RECT rect;
        bool fly;
        bool minimize;
        RECT target;
        RECT parked;
    };
    std::vector<Plan> plans;
    for (HWND hwnd : windows) {
        Plan plan{hwnd, {}, false, false, {}, {}};
        if (GetWindowRect(hwnd, &plan.rect)) {
            plans.push_back(plan);
        }
    }
    // Top-level windows first...
    for (Plan& plan : plans) {
        if (GetAncestor(plan.hwnd, GA_ROOTOWNER) != plan.hwnd) {
            continue;
        }
        if (CanMoveWindow(plan.hwnd) &&
            ComputeFlyTarget(plan.hwnd, plan.rect, monitors, &plan.target,
                             &plan.parked)) {
            plan.fly = true;
        } else {
            plan.minimize = true;
        }
    }
    // ...then owned popups (dialogs, tool palettes) move with their
    // owner. One whose owner isn't hidden stays where it is; one whose
    // owner is minimized is hidden along with it.
    for (Plan& plan : plans) {
        HWND root = GetAncestor(plan.hwnd, GA_ROOTOWNER);
        if (!root || root == plan.hwnd) {
            continue;
        }
        auto owner = std::find_if(plans.begin(), plans.end(),
                                  [root](const Plan& p) {
                                      return p.hwnd == root;
                                  });
        if (owner == plans.end() || !owner->fly ||
            !CanMoveWindow(plan.hwnd)) {
            continue;
        }
        int dx = owner->target.left - owner->rect.left;
        int dy = owner->target.top - owner->rect.top;
        int parkDx = owner->parked.left - owner->rect.left;
        int parkDy = owner->parked.top - owner->rect.top;
        plan.target = plan.rect;
        OffsetRect(&plan.target, dx, dy);
        plan.parked = plan.rect;
        OffsetRect(&plan.parked, parkDx, parkDy);
        plan.fly = true;
    }

    std::vector<SlideMove> moves;
    std::vector<GenieMove> genieMoves;
    // Taking a picture waits for the app to draw; the front few windows
    // are the ones anyone sees, so stop after those.
    constexpr int kMaxGeniePictures = 8;
    int pictures = 0;
    ULONGLONG captureStart = GetTickCount64();
    for (const Plan& plan : plans) {
        if (plan.fly) {
            std::shared_ptr<WindowImage> image;
            if (genie && pictures < kMaxGeniePictures &&
                GetAncestor(plan.hwnd, GA_ROOTOWNER) == plan.hwnd) {
                image = CaptureWindow(plan.hwnd);
                pictures += image != nullptr;
            }
            // With the Genie the window ends up parked, out of sight.
            g_flown.push_back({plan.hwnd, plan.rect,
                               genie ? plan.parked : plan.target,
                               plan.parked, image});
            if (genie) {
                genieMoves.push_back(
                    {plan.hwnd, plan.rect, plan.parked, image});
            } else {
                moves.push_back(
                    {plan.hwnd, plan.rect, plan.target, plan.parked});
            }
        } else if (plan.minimize) {
            ShowWindowAsync(plan.hwnd, SW_SHOWMINNOACTIVE);
            g_flyMinimized.push_back(plan.hwnd);
        }
    }
    g_peekGenie = genie;
    // Before anything moves, so a crash can't lose a window.
    SaveParkedWindows();
    ULONGLONG slideStart = GetTickCount64();
    if (genie) {
        Wh_Log(L"Genie: %d pictures taken in %llu ms", pictures,
               slideStart - captureStart);
        GenieWindows(std::move(genieMoves), true);
    } else {
        SlideWindows(std::move(moves));
    }
    Wh_Log(L"Hid %zu windows (%s) in %llu ms, minimized %zu",
           g_flown.size(), genie ? L"genie" : L"slide",
           GetTickCount64() - slideStart, g_flyMinimized.size());
    return !g_flown.empty() || !g_flyMinimized.empty();
}

// A window the user dragged during the peek stays where they put it
// (EVENT_SYSTEM_MOVESIZEEND drops it from the list). Any other is
// brought back, even if its app nudged it a little.
void OnUserMovedWindow(HWND hwnd) {
    auto it = std::remove_if(g_flown.begin(), g_flown.end(),
                             [hwnd](const FlownWindow& flown) {
                                 return flown.hwnd == hwnd;
                             });
    if (it != g_flown.end()) {
        g_flown.erase(it, g_flown.end());
        SaveParkedWindows();
        Wh_Log(L"A window was moved by hand; leaving it there");
    }
}

bool CanBringBack(const FlownWindow& flown, RECT* now) {
    return IsWindow(flown.hwnd) && !IsIconic(flown.hwnd) &&
           GetWindowRect(flown.hwnd, now);
}

// Slide back every window, or only `only` and its owned popups.
void FlyBack(HWND only) {
    std::vector<SlideMove> moves;
    std::vector<GenieMove> genieMoves;
    std::vector<FlownWindow> remaining;
    for (const FlownWindow& flown : g_flown) {
        bool selected = !only || flown.hwnd == only ||
                        GetAncestor(flown.hwnd, GA_ROOTOWNER) == only;
        if (!selected) {
            remaining.push_back(flown);
            continue;
        }
        RECT now;
        if (CanBringBack(flown, &now)) {
            if (g_peekGenie) {
                genieMoves.push_back(
                    {flown.hwnd, flown.original, now, flown.image});
            } else {
                moves.push_back(
                    {flown.hwnd, now, flown.original, flown.parked});
            }
        }
    }
    g_flown.swap(remaining);
    if (!only) {
        for (auto it = g_flyMinimized.rbegin(); it != g_flyMinimized.rend();
             ++it) {
            if (IsWindow(*it) && IsIconic(*it)) {
                ShowWindowAsync(*it, SW_SHOWNOACTIVATE);
            }
        }
        g_flyMinimized.clear();
    }
    if (g_peekGenie) {
        GenieWindows(std::move(genieMoves), false);
    } else {
        SlideWindows(std::move(moves));
    }
    SaveParkedWindows();
}

// Everything straight back, no animation (unload, Alt+click).
void PutFlownBackNow(bool restoreMinimized) {
    for (const FlownWindow& flown : g_flown) {
        RECT now;
        if (CanBringBack(flown, &now)) {
            MoveWindowAsync(flown.hwnd, flown.original);
        }
    }
    g_flown.clear();
    SaveParkedWindows();
    if (restoreMinimized) {
        for (auto it = g_flyMinimized.rbegin(); it != g_flyMinimized.rend();
             ++it) {
            if (IsWindow(*it) && IsIconic(*it)) {
                ShowWindowAsync(*it, SW_SHOWNOACTIVATE);
            }
        }
    }
    g_flyMinimized.clear();
}

// ------------------------------------------------------------- state machine
// All of these run on the worker thread.

void CancelReraise() {
    if (g_reraiseTimerId) {
        KillTimer(nullptr, g_reraiseTimerId);
        g_reraiseTimerId = 0;
    }
    g_reraiseTarget = nullptr;
    g_reraiseActivate = false;
}

void ScheduleReraise(HWND target, bool activate) {
    CancelReraise();
    g_reraiseTarget = target;
    g_reraiseActivate = activate;
    g_reraiseTimerId = SetTimer(nullptr, 0, kReraiseDelayMs, nullptr);
}

void OnReraiseTimer() {
    HWND target = g_reraiseTarget;
    bool activate = g_reraiseActivate;
    CancelReraise();
    if (!target || !IsWindow(target) || IsIconic(target)) {
        return;
    }
    if (activate) {
        // Ending a per-monitor peek: give the focus back to the window
        // that had it, unless the user already picked another one.
        if (IsShellWindow(GetForegroundWindow())) {
            SetForegroundWindow(target);
        }
        return;
    }
    // Only re-raise if the user is still on that app; if they already
    // switched elsewhere, raising it would cover the window they just
    // picked. SWP_ASYNCWINDOWPOS posts the request instead of waiting
    // on the other app's thread, so a busy or hung app can never block
    // the worker (and with it Wh_ModUninit's wait in StopWorker).
    if (GetForegroundWindow() == target) {
        SetWindowPos(target, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_ASYNCWINDOWPOS);
    }
}

void CancelVerify() {
    if (g_verifyTimerId) {
        KillTimer(nullptr, g_verifyTimerId);
        g_verifyTimerId = 0;
    }
    g_verifyKind = VerifyKind::kNone;
    g_verifyWindows.clear();
}

void ScheduleVerify(VerifyKind kind, const std::vector<HWND>& windows) {
    CancelVerify();
    g_verifyKind = kind;
    g_verifyWindows = windows;
    g_verifyTimerId = SetTimer(nullptr, 0, kVerifyDelayMs, nullptr);
}

bool IsHiddenNow(HWND hwnd) {
    return IsIconic(hwnd) || !IsWindowVisible(hwnd) || IsCloaked(hwnd);
}

void OnVerifyTimer() {
    VerifyKind kind = g_verifyKind;
    std::vector<HWND> windows;
    windows.swap(g_verifyWindows);
    CancelVerify();

    if (kind == VerifyKind::kAfterStart) {
        // The same peek must still be on. If Explorer hid none of the
        // windows, its Show Desktop state was out of step (it "undid"
        // instead of showing the desktop): hide them directly, and
        // bring them back directly too when the peek ends.
        if (!g_peeking || g_peekMinimizedItself || g_peekFlewAway) {
            return;
        }
        int alive = 0;
        for (HWND hwnd : windows) {
            if (IsWindow(hwnd)) {
                alive++;
                if (IsHiddenNow(hwnd)) {
                    return;
                }
            }
        }
        if (!alive) {
            return;
        }
        for (HWND hwnd : windows) {
            if (IsWindow(hwnd)) {
                ShowWindowAsync(hwnd, SW_SHOWMINNOACTIVE);
            }
        }
        g_peekMinimizedItself = true;
        Wh_Log(L"Show Desktop didn't hide the windows; hid %d directly",
               alive);
    } else if (kind == VerifyKind::kAfterRestore) {
        // A new peek may have started since; leave its windows alone.
        if (g_peeking) {
            return;
        }
        // Anything the toggle didn't bring back is restored directly,
        // bottom-most first, so no window is ever left minimized.
        int restored = 0;
        for (auto it = windows.rbegin(); it != windows.rend(); ++it) {
            HWND hwnd = *it;
            if (IsWindow(hwnd) && IsIconic(hwnd)) {
                ShowWindowAsync(hwnd, SW_SHOWNOACTIVATE);
                restored++;
            }
        }
        if (restored) {
            Wh_Log(L"Show Desktop didn't restore %d windows; restored them",
                   restored);
        }
    }
}

void EndPeekState() {
    g_trackedWindows.clear();
    g_peeking = false;
    g_peekMinimizedItself = false;
    g_peekFlewAway = false;
    g_flown.clear();
    g_flyMinimized.clear();
    if (g_peekGenie) {
        g_peekGenie = false;
        Wh_DeleteValue(kParkedValueName);
    }
    g_refocusTarget = nullptr;
    g_ignoreRestoreUntil = 0;
}

void StartPeek(const ClickInfo& info) {
    CancelReraise();
    CancelVerify();
    HMONITOR monitor = nullptr;
    if (g_settings.peekScope == kScopeClickedMonitor) {
        monitor = MonitorFromPoint(info.screenPoint, MONITOR_DEFAULTTONEAREST);
    }

    if (g_settings.peekStyle == kStyleFlyAway ||
        g_settings.peekStyle == kStyleGenie) {
        std::vector<HWND> windows = CollectWindows(monitor, true);
        g_trackedWindows.clear();
        if (windows.empty() ||
            !FlyAway(windows, g_settings.peekStyle == kStyleGenie)) {
            Wh_Log(L"Nothing to slide away");
            return;
        }
        g_peekFlewAway = true;
        g_peekMinimizedItself = false;
        g_refocusTarget =
            std::find(windows.begin(), windows.end(),
                      info.foregroundAtDown) != windows.end()
                ? info.foregroundAtDown
                : nullptr;
        g_peeking = true;
        // From the end of the slide: foreground changes that queued up
        // while it ran are part of starting the peek.
        g_ignoreRestoreUntil = GetTickCount64() + kPostPeekGraceMs;
        Wh_Log(L"Peeking (%s, %s)", g_peekGenie ? L"genie" : L"slid away",
               monitor ? L"one monitor" : L"all monitors");
        return;
    }

    g_trackedWindows = CollectWindows(monitor, false);

    if (monitor) {
        // Explorer's Show Desktop covers every monitor, so hide this
        // monitor's windows directly, without activating anything.
        if (g_trackedWindows.empty()) {
            Wh_Log(L"Nothing to hide on the clicked monitor");
            return;
        }
        for (HWND hwnd : g_trackedWindows) {
            ShowWindowAsync(hwnd, SW_SHOWMINNOACTIVE);
        }
        g_peekMinimizedItself = true;
        g_refocusTarget =
            std::find(g_trackedWindows.begin(), g_trackedWindows.end(),
                      info.foregroundAtDown) != g_trackedWindows.end()
                ? info.foregroundAtDown
                : nullptr;
    } else {
        // Nothing on screen to hide (e.g. right after Win+D): toggling
        // now would make Explorer bring its hidden windows back.
        if (g_trackedWindows.empty()) {
            Wh_Log(L"Nothing to hide");
            return;
        }
        if (!ToggleDesktop()) {
            Wh_Log(L"Failed to toggle desktop");
            g_trackedWindows.clear();
            return;
        }
        g_peekMinimizedItself = false;
        g_refocusTarget = nullptr;
        ScheduleVerify(VerifyKind::kAfterStart, g_trackedWindows);
    }
    g_peeking = true;
    g_ignoreRestoreUntil = GetTickCount64() + kPostPeekGraceMs;
    Wh_Log(L"Peeking (%zu windows tracked, %s)", g_trackedWindows.size(),
           monitor ? L"one monitor" : L"all monitors");
}

// Restore because the user clicked empty wallpaper again.
void RestoreViaClick() {
    if (g_peekFlewAway) {
        HWND refocus = g_refocusTarget;
        FlyBack(nullptr);
        if (refocus) {
            ScheduleReraise(refocus, true);
        }
    } else if (g_peekMinimizedItself) {
        HWND refocus = g_refocusTarget;
        RestoreTrackedWindows(nullptr);
        if (refocus) {
            ScheduleReraise(refocus, true);
        }
    } else {
        bool anyHidden = false;
        for (HWND hwnd : g_trackedWindows) {
            if (IsWindow(hwnd) && IsIconic(hwnd)) {
                anyHidden = true;
                break;
            }
        }
        if (anyHidden) {
            // Toggling Show Desktop again brings everything back
            // natively; the check then restores anything it missed.
            CancelVerify();
            ToggleDesktop();
            ScheduleVerify(VerifyKind::kAfterRestore, g_trackedWindows);
        } else {
            // They're already back (Win+D, the Show Desktop button, or
            // restored one by one). Toggling now would hide them again.
            CancelVerify();
            Wh_Log(L"Windows already restored; not toggling");
        }
    }
    EndPeekState();
    Wh_Log(L"Restored via click");
}

// Restore because the user switched to an app: Explorer (or the app
// itself) already restored that app; bring the rest back behind it if
// the setting says so.
void RestoreViaAppSwitch(HWND trigger) {
    CancelVerify();
    if (g_peekFlewAway) {
        if (g_settings.restoreAllOnAppSwitch) {
            FlyBack(nullptr);
            EndPeekState();
            Wh_Log(L"Slid back via app switch");
        } else {
            // Only the app picked comes back; the others stay at the
            // edges until the wallpaper is clicked or they're picked.
            HWND root = GetAncestor(trigger, GA_ROOTOWNER);
            FlyBack(root ? root : trigger);
            if (g_flown.empty() && g_flyMinimized.empty()) {
                EndPeekState();
            }
        }
        return;
    }
    if (g_settings.restoreAllOnAppSwitch) {
        RestoreTrackedWindows(trigger);
        // The restores are posted to each app's own thread, so a
        // restored window can still end up above the clicked app.
        // Raise the clicked app again once they settle.
        ScheduleReraise(trigger, false);
    }
    EndPeekState();
    Wh_Log(L"Restored via app switch");
}

void OnDesktopClick(const ClickInfo& info) {
    if (!g_peeking) {
        if (ShouldNotStartPeek(info)) {
            return;
        }
        StartPeek(info);
    } else {
        if (GetTickCount64() < g_ignoreRestoreUntil ||
            ClickClosedFlyout(info)) {
            return;
        }
        RestoreViaClick();
    }
}

// ------------------------------------------------------------ hide others

void HideOthers(HWND keep) {
    if (g_peeking && g_peekFlewAway) {
        // Back in place first, so they're minimized from (and later
        // restored to) where they belong.
        PutFlownBackNow(false);
    }
    HWND keepRoot = GetAncestor(keep, GA_ROOTOWNER);
    if (!keepRoot) {
        keepRoot = keep;
    }
    int hidden = 0;
    for (HWND hwnd : CollectWindows(nullptr, false)) {
        if (hwnd == keep || hwnd == keepRoot) {
            continue;
        }
        ShowWindowAsync(hwnd, SW_SHOWMINNOACTIVE);
        hidden++;
    }
    if (g_peeking) {
        // The others are meant to stay hidden now; forget the peek
        // instead of restoring them.
        CancelReraise();
        CancelVerify();
        EndPeekState();
    }
    Wh_Log(L"Hid %d other windows", hidden);
}

void CALLBACK MoveSizeHookProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject,
                               LONG, DWORD, DWORD) {
    if (g_peeking && g_peekFlewAway && hwnd && idObject == OBJID_WINDOW) {
        OnUserMovedWindow(hwnd);
    }
}

void CALLBACK ForegroundHookProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG,
                                 LONG, DWORD, DWORD) {
    HWND previous = g_lastForeground;
    g_lastForeground = hwnd;
    if (previous && previous != hwnd && IsShellFlyout(previous)) {
        g_flyoutClosedAt = GetTickCount64();
    }
    if (!hwnd) {
        return;
    }

    if (g_settings.altClickHidesOthers &&
        (GetAsyncKeyState(VK_MENU) & 0x8000) && IsCursorOverTaskbar() &&
        !IsSwitcherWindow(previous) && !IsShellWindow(hwnd) &&
        IsWindowVisible(hwnd) && !IsIconic(hwnd)) {
        HideOthers(hwnd);
        return;
    }

    if (!g_peeking) {
        return;
    }
    if (GetTickCount64() < g_ignoreRestoreUntil) {
        return;
    }
    if (IsShellWindow(hwnd) || IsDesktopDialog(hwnd)) {
        return;
    }
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }
    RestoreViaAppSwitch(hwnd);
}

// ------------------------------------------------------------ hold to peek
// Worker thread only. A button-down on empty wallpaper arms a timer;
// if the button is still down (and the cursor hasn't started a marquee
// drag) when it fires, windows are faded until the button comes up.

struct FadedWindow {
    HWND hwnd;
    bool addedLayeredStyle;
    COLORREF colorKey;
    BYTE alpha;
    DWORD flags;
};

struct HoldState {
    bool armed = false;
    bool active = false;
    ClickInfo info;
    UINT_PTR timerId = 0;
    std::vector<FadedWindow> faded;
};

HoldState g_hold;

void KillHoldTimer() {
    if (g_hold.timerId) {
        KillTimer(nullptr, g_hold.timerId);
        g_hold.timerId = 0;
    }
}

void FadeWindows(HMONITOR monitor) {
    BYTE alpha = (BYTE)(g_settings.holdOpacityPercent.load() * 255 / 100);
    for (HWND hwnd : CollectWindows(monitor, true)) {
        // Changing the style sends the window messages; a hung app
        // would block the worker.
        if (IsHungAppWindow(hwnd)) {
            continue;
        }
        FadedWindow faded{hwnd, false, 0, 255, LWA_ALPHA};
        LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
        if (exStyle & WS_EX_LAYERED) {
            // Already layered: keep its own attributes to put back. If
            // it has none, it draws itself with UpdateLayeredWindow and
            // can't be faded this way.
            if (!GetLayeredWindowAttributes(hwnd, &faded.colorKey,
                                            &faded.alpha, &faded.flags)) {
                continue;
            }
        } else {
            SetLastError(0);
            if (!SetWindowLongW(hwnd, GWL_EXSTYLE,
                                exStyle | WS_EX_LAYERED) &&
                GetLastError() != 0) {
                continue;  // e.g. an elevated app
            }
            faded.addedLayeredStyle = true;
        }
        DWORD flags = LWA_ALPHA | (faded.addedLayeredStyle
                                       ? 0
                                       : (faded.flags & LWA_COLORKEY));
        if (!SetLayeredWindowAttributes(hwnd, faded.colorKey, alpha,
                                        flags)) {
            if (faded.addedLayeredStyle) {
                SetWindowLongW(hwnd, GWL_EXSTYLE, exStyle);
            }
            continue;
        }
        g_hold.faded.push_back(faded);
    }
}

void UnfadeWindows() {
    for (const FadedWindow& faded : g_hold.faded) {
        if (!IsWindow(faded.hwnd)) {
            continue;
        }
        if (faded.addedLayeredStyle) {
            // Opaque first: this needs no reply from the app, so even
            // a window that hung meanwhile is visible again.
            SetLayeredWindowAttributes(faded.hwnd, 0, 255, LWA_ALPHA);
            if (IsHungAppWindow(faded.hwnd)) {
                continue;
            }
            LONG exStyle = GetWindowLongW(faded.hwnd, GWL_EXSTYLE);
            SetWindowLongW(faded.hwnd, GWL_EXSTYLE,
                           exStyle & ~WS_EX_LAYERED);
            RedrawWindow(faded.hwnd, nullptr, nullptr,
                         RDW_ERASE | RDW_INVALIDATE | RDW_FRAME |
                             RDW_ALLCHILDREN);
        } else {
            SetLayeredWindowAttributes(faded.hwnd, faded.colorKey,
                                       faded.alpha, faded.flags);
        }
    }
    g_hold.faded.clear();
}

void EndHold() {
    KillHoldTimer();
    if (g_hold.active) {
        UnfadeWindows();
        Wh_Log(L"Hold to peek ended");
    }
    g_hold.armed = false;
    g_hold.active = false;
}

void OnHoldStart(const ClickInfo& info) {
    EndHold();
    if (!g_settings.holdToPeek || g_peeking) {
        return;
    }
    g_hold.armed = true;
    g_hold.info = info;
    g_hold.timerId =
        SetTimer(nullptr, 0, (UINT)g_settings.holdDelayMs.load(), nullptr);
}

void OnHoldCancel() {
    // Once windows are faded, the poll ends the hold when the button
    // comes up; this only stops a hold that hasn't started yet.
    if (g_hold.armed && !g_hold.active) {
        EndHold();
    }
}

void OnHoldTimer() {
    if (g_hold.active) {
        if (!IsPrimaryButtonPhysicallyDown()) {
            EndHold();
        }
        return;
    }
    KillHoldTimer();
    g_hold.armed = false;
    POINT cursor;
    if (!IsPrimaryButtonPhysicallyDown() || !GetCursorPos(&cursor) ||
        BeyondDragThreshold(cursor, g_hold.info.screenPoint) || g_peeking ||
        ShouldNotStartPeek(g_hold.info)) {
        return;
    }
    HMONITOR monitor = nullptr;
    if (g_settings.peekScope == kScopeClickedMonitor) {
        monitor = MonitorFromPoint(g_hold.info.screenPoint,
                                   MONITOR_DEFAULTTONEAREST);
    }
    FadeWindows(monitor);
    g_hold.active = true;
    g_hold.timerId = SetTimer(nullptr, 0, kHoldPollMs, nullptr);
    Wh_Log(L"Hold to peek (%zu windows faded)", g_hold.faded.size());
}

// ------------------------------------------------------- desktop subclassing
// The mod runs in explorer.exe, so instead of a system-wide low-level
// mouse hook it subclasses the desktop windows: SysListView32 (hit
// target when icons are shown) and SHELLDLL_DefView (hit target when
// icons are hidden). Clicks are classified on the desktop's own
// thread; nothing system-wide waits on the mod.

bool IsModifierHeld() {
    return GetKeyState(VK_CONTROL) < 0 || GetKeyState(VK_SHIFT) < 0 ||
           GetKeyState(VK_MENU) < 0;
}

bool IsOnIcon(HWND hwnd, POINT clientPoint) {
    if (!ClassIs(hwnd, L"SysListView32")) {
        return false;
    }
    LVHITTESTINFO hitTest{};
    hitTest.pt = clientPoint;
    hitTest.iItem = -1;
    hitTest.iSubItem = -1;
    hitTest.iGroup = -1;
    // Same thread as the list view: a direct, fast call.
    return SendMessageW(hwnd, LVM_HITTEST, 0, (LPARAM)&hitTest) != -1;
}

// Clicking away from an icon's name box ends the rename; that click
// isn't meant to peek.
bool IsRenamingIcon(HWND hwnd) {
    return ClassIs(hwnd, L"SysListView32") &&
           SendMessageW(hwnd, LVM_GETEDITCONTROL, 0, 0) != 0;
}

// Fill in the click's point and what was in front when it happened.
ClickInfo CaptureClick(HWND hwnd, POINT clientPoint, ULONGLONG now) {
    ClickInfo info;
    info.screenPoint = clientPoint;
    ClientToScreen(hwnd, &info.screenPoint);
    if (g_activateTime && now - g_activateTime <= 1000) {
        // The window that was in front before this click activated the
        // desktop.
        info.foregroundAtDown = g_foregroundAtActivate;
        info.quns = g_qunsAtActivate;
    } else {
        info.foregroundAtDown = GetForegroundWindow();
        if (FAILED(SHQueryUserNotificationState(&info.quns))) {
            info.quns = QUNS_ACCEPTS_NOTIFICATIONS;
        }
    }
    g_activateTime = 0;
    return info;
}

// A button-down on empty space has completed. Decide whether it was a
// click (not a marquee drag or a hold) and whether it should toggle the
// peek.
void FinishPendingClick() {
    PendingDown pending = g_pendingDown;
    g_pendingDown.active = false;
    if (!pending.active) {
        return;
    }

    if (pending.holdArmed) {
        PostThreadMessageW(g_workerThreadId, WM_PEEK_HOLD_CANCEL, 0, 0);
        if (GetTickCount64() - pending.downTime >=
            (ULONGLONG)g_settings.holdDelayMs.load()) {
            // A hold to peek, not a click.
            g_hasLastClick = false;
            return;
        }
    }

    POINT cursor;
    if (!GetCursorPos(&cursor) ||
        BeyondDragThreshold(cursor, pending.info.screenPoint)) {
        // Marquee drag, not a click. It isn't half of a double-click
        // either.
        g_hasLastClick = false;
        return;
    }

    bool isSecondClick = pending.isDoubleClickEvent;
    if (!isSecondClick && g_hasLastClick &&
        pending.downTime - g_lastClickTime <=
            (ULONGLONG)GetDoubleClickTime() &&
        abs(pending.info.screenPoint.x - g_lastClickPoint.x) <=
            GetSystemMetrics(SM_CXDOUBLECLK) &&
        abs(pending.info.screenPoint.y - g_lastClickPoint.y) <=
            GetSystemMetrics(SM_CYDOUBLECLK)) {
        isSecondClick = true;
    }

    bool fire;
    if (isSecondClick && g_lastClickFired) {
        // The first half of this double-click already started or
        // ended the peek; the second half must not undo (or redo) it.
        // g_peeking can't be used for this: the worker may have
        // flipped it in between the two clicks.
        fire = false;
    } else if (g_peeking) {
        fire = true;  // any empty-space click ends the peek
    } else if (g_settings.requireDoubleClick) {
        fire = isSecondClick;
    } else {
        fire = !isSecondClick;
    }

    if (isSecondClick) {
        g_hasLastClick = false;
    } else {
        g_hasLastClick = true;
        g_lastClickPoint = pending.info.screenPoint;
        g_lastClickTime = pending.downTime;
    }
    g_lastClickFired = fire;

    if (fire) {
        PostClickToWorker(WM_PEEK_TOGGLE, pending.info);
    }
}

LRESULT OnPrimaryButtonDown(HWND hwnd, UINT msg, WPARAM wParam,
                            LPARAM lParam) {
    // Drop any earlier button-down whose button-up never reached us,
    // so a later WM_LBUTTONUP can't finish it.
    g_pendingDown.active = false;
    POINT clientPoint{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    // Modifier+click is a selection gesture; leave it alone.
    if (IsModifierHeld() || IsOnIcon(hwnd, clientPoint) ||
        IsRenamingIcon(hwnd)) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    PendingDown pending;
    pending.active = true;
    pending.downTime = GetTickCount64();
    pending.info = CaptureClick(hwnd, clientPoint, pending.downTime);
    pending.isDoubleClickEvent = msg == WM_LBUTTONDBLCLK;
    if (g_settings.holdToPeek && !g_peeking) {
        pending.holdArmed =
            PostClickToWorker(WM_PEEK_HOLD_START, pending.info);
    }
    g_pendingDown = pending;

    LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
    // The list view runs its marquee loop while handling the
    // button-down, so by the time DefSubclassProc returns the button
    // may already be up and the matching WM_LBUTTONUP may never reach
    // us. If the button is still down (DefView), WM_LBUTTONUP finishes
    // the click instead.
    // GetKeyState, not GetAsyncKeyState: the logical button state,
    // correct with swapped mouse buttons and in sync with this thread's
    // input queue.
    if (GetKeyState(VK_LBUTTON) >= 0) {
        FinishPendingClick();
    }
    return result;
}

void OnMiddleButtonDown(HWND hwnd, LPARAM lParam) {
    g_pendingMiddleDown.active = false;
    if (g_settings.middleClickAction == kMiddleNone || IsModifierHeld()) {
        return;
    }
    POINT clientPoint{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    if (IsOnIcon(hwnd, clientPoint)) {
        return;
    }
    g_pendingMiddleDown.active = true;
    g_pendingMiddleDown.info =
        CaptureClick(hwnd, clientPoint, GetTickCount64());
}

void OnMiddleButtonUp() {
    PendingMiddleDown pending = g_pendingMiddleDown;
    g_pendingMiddleDown.active = false;
    POINT cursor;
    if (!pending.active || !GetCursorPos(&cursor) ||
        BeyondDragThreshold(cursor, pending.info.screenPoint)) {
        return;
    }
    switch (g_settings.middleClickAction) {
        case kMiddleTaskView:
            PostThreadMessageW(g_workerThreadId, WM_PEEK_TASK_VIEW, 0, 0);
            break;
        case kMiddlePeek:
            PostClickToWorker(WM_PEEK_TOGGLE, pending.info);
            break;
    }
}

// Returns true if the wheel message was used to switch desktops.
bool OnMouseWheel(WPARAM wParam) {
    if (!g_settings.scrollSwitchesDesktops) {
        return false;
    }
    // Ctrl+wheel resizes desktop icons.
    if (GET_KEYSTATE_WPARAM(wParam) & (MK_CONTROL | MK_SHIFT) ||
        GetKeyState(VK_MENU) < 0) {
        return false;
    }
    // Only over the wallpaper: the desktop also gets the wheel when it
    // has the focus and the cursor is over another window.
    POINT cursor;
    if (!GetCursorPos(&cursor)) {
        return false;
    }
    HWND under = WindowFromPoint(cursor);
    if (!under || !IsDesktopParent(GetAncestor(under, GA_ROOT))) {
        return false;
    }

    int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    if (g_wheelAccumulator != 0 && (delta > 0) != (g_wheelAccumulator > 0)) {
        g_wheelAccumulator = 0;  // changed direction
    }
    g_wheelAccumulator += delta;
    if (abs(g_wheelAccumulator) < WHEEL_DELTA) {
        return true;  // touchpads send small steps
    }
    bool next = g_wheelAccumulator < 0;
    g_wheelAccumulator = 0;
    ULONGLONG now = GetTickCount64();
    if (now - g_lastWheelSwitch < kWheelSwitchIntervalMs) {
        return true;  // one switch per flick
    }
    g_lastWheelSwitch = now;
    PostThreadMessageW(g_workerThreadId, WM_PEEK_SWITCH_DESKTOP,
                       next ? 1 : 0, 0);
    return true;
}

LRESULT CALLBACK DesktopSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    switch (msg) {
        case WM_NCDESTROY:
            UntrackSubclassedWindow(hwnd);
            break;

        case WM_MOUSEACTIVATE: {
            WORD mouseMsg = HIWORD(lParam);
            if (mouseMsg == WM_LBUTTONDOWN || mouseMsg == WM_LBUTTONDBLCLK ||
                mouseMsg == WM_MBUTTONDOWN) {
                g_foregroundAtActivate = GetForegroundWindow();
                if (FAILED(SHQueryUserNotificationState(&g_qunsAtActivate))) {
                    g_qunsAtActivate = QUNS_ACCEPTS_NOTIFICATIONS;
                }
                g_activateTime = GetTickCount64();
            }
            break;
        }

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            return OnPrimaryButtonDown(hwnd, msg, wParam, lParam);

        case WM_LBUTTONUP:
            FinishPendingClick();
            break;

        case WM_MBUTTONDOWN:
            OnMiddleButtonDown(hwnd, lParam);
            break;

        case WM_MBUTTONUP:
            OnMiddleButtonUp();
            break;

        case WM_MOUSEWHEEL:
            // Handled here, not passed on: an unhandled wheel message
            // goes up to the parent, which is subclassed too.
            if (OnMouseWheel(wParam)) {
                return 0;
            }
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void SubclassDesktopWindow(HWND hwnd) {
    WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, DesktopSubclassProc,
                                                  0);
    TrackSubclassedWindow(hwnd);
}

BOOL CALLBACK SubclassEnumProc(HWND hwnd, LPARAM) {
    if (IsDesktopParent(hwnd)) {
        HWND shellView =
            FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
        if (shellView) {
            SubclassDesktopWindow(shellView);
            HWND listView = FindWindowExW(shellView, nullptr,
                                          L"SysListView32", nullptr);
            if (listView) {
                SubclassDesktopWindow(listView);
            }
        }
    }
    return TRUE;
}

void SubclassExistingWindows() {
    EnumWindows(SubclassEnumProc, 0);
}

void UnsubclassWindows() {
    // Primary: every window actually subclassed, wherever it lives.
    // Copy and clear under the lock, then remove outside it — removal
    // waits on the desktop thread, which may need the lock in
    // WM_NCDESTROY.
    std::vector<HWND> subclassed;
    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        subclassed.swap(g_subclassedWindows);
    }
    for (HWND hwnd : subclassed) {
        if (IsWindow(hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                hwnd, DesktopSubclassProc);
        }
    }

    // Fallback: the current desktop layout, in case anything was
    // subclassed without being tracked.
    auto cleanup = [](HWND parent) {
        if (!parent) {
            return;
        }
        HWND shellView =
            FindWindowExW(parent, nullptr, L"SHELLDLL_DefView", nullptr);
        if (!shellView) {
            return;
        }
        HWND listView =
            FindWindowExW(shellView, nullptr, L"SysListView32", nullptr);
        if (listView) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                listView, DesktopSubclassProc);
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            shellView, DesktopSubclassProc);
    };

    cleanup(FindWindowW(L"Progman", nullptr));
    HWND workerW = nullptr;
    while ((workerW = FindWindowExW(nullptr, workerW, L"WorkerW",
                                    nullptr)) != nullptr) {
        cleanup(workerW);
    }
}

// The desktop windows can be re-created (e.g. wallpaper/display
// changes); subclass the new ones as they appear. Only the desktop's
// own windows: every folder view also has a SHELLDLL_DefView (and
// sometimes a SysListView32), and subclassing those would peek from
// folder windows.
using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t g_realCreateWindowExW = nullptr;

HWND WINAPI Hook_CreateWindowExW(DWORD dwExStyle, LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName, DWORD dwStyle, int x,
                                 int y, int width, int height,
                                 HWND hWndParent, HMENU hMenu,
                                 HINSTANCE hInstance, LPVOID lpParam) {
    HWND hwnd = g_realCreateWindowExW(dwExStyle, lpClassName, lpWindowName,
                                      dwStyle, x, y, width, height,
                                      hWndParent, hMenu, hInstance, lpParam);
    if (hwnd && lpClassName &&
        !IS_INTRESOURCE(lpClassName)) {
        if (wcscmp(lpClassName, L"SHELLDLL_DefView") == 0) {
            if (IsDesktopParent(hWndParent)) {
                SubclassDesktopWindow(hwnd);
            }
        } else if (wcscmp(lpClassName, L"SysListView32") == 0 &&
                   hWndParent && ClassIs(hWndParent, L"SHELLDLL_DefView") &&
                   IsDesktopParent(GetAncestor(hWndParent, GA_PARENT))) {
            SubclassDesktopWindow(hwnd);
        }
    }
    return hwnd;
}

// ------------------------------------------------------------ worker thread

DWORD WINAPI WorkerThreadProc(LPVOID) {
    // Create the message queue before anyone can post to it, so the
    // stop message in Wh_ModUninit can never be lost.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_workerReady);

    // Window and monitor rectangles in physical pixels, so slides line
    // up on monitors with different scaling.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RecoverParkedWindows();

    g_foregroundHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        ForegroundHookProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_moveSizeHook = SetWinEventHook(
        EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND, nullptr,
        MoveSizeHookProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    bool running = true;
    while (running && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        switch (msg.message) {
            case WM_PEEK_STOP:
                running = false;
                continue;

            case WM_PEEK_TOGGLE: {
                ClickInfo* info = (ClickInfo*)msg.lParam;
                OnDesktopClick(*info);
                delete info;
                continue;
            }

            case WM_PEEK_HOLD_START: {
                ClickInfo* info = (ClickInfo*)msg.lParam;
                OnHoldStart(*info);
                delete info;
                continue;
            }

            case WM_PEEK_HOLD_CANCEL:
                OnHoldCancel();
                continue;

            case WM_PEEK_TASK_VIEW:
                if (!AnyModifierPhysicallyDown()) {
                    SendKeyCombo({VK_LWIN, VK_TAB});
                }
                continue;

            case WM_PEEK_SWITCH_DESKTOP:
                if (!AnyModifierPhysicallyDown()) {
                    SendKeyCombo({VK_LCONTROL, VK_LWIN,
                                  (WORD)(msg.wParam ? VK_RIGHT : VK_LEFT)});
                }
                continue;

            case WM_TIMER:
                if (msg.hwnd == nullptr && msg.wParam != 0) {
                    if (msg.wParam == g_reraiseTimerId) {
                        OnReraiseTimer();
                        continue;
                    }
                    if (msg.wParam == g_hold.timerId) {
                        OnHoldTimer();
                        continue;
                    }
                    if (msg.wParam == g_verifyTimerId) {
                        OnVerifyTimer();
                        continue;
                    }
                }
                break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Free the clicks of any messages still queued.
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_PEEK_TOGGLE ||
            msg.message == WM_PEEK_HOLD_START) {
            delete (ClickInfo*)msg.lParam;
        }
    }

    EndHold();
    CancelReraise();
    CancelVerify();
    if (g_peeking && g_peekFlewAway) {
        // The mod is going away: everything straight back, no slide.
        PutFlownBackNow(true);
        EndPeekState();
    } else if (g_peeking) {
        RestoreViaClick();
        CancelReraise();
        if (g_verifyKind == VerifyKind::kAfterRestore) {
            // The mod is going away, so check now instead of on the
            // timer: no window may be left minimized.
            Sleep(kVerifyDelayMs);
            OnVerifyTimer();
        }
    }
    CancelVerify();
    if (g_overlayClassRegistered) {
        UnregisterClassW(kOverlayClassName, GetThisModule());
        g_overlayClassRegistered = false;
    }
    if (g_moveSizeHook) {
        UnhookWinEvent(g_moveSizeHook);
        g_moveSizeHook = nullptr;
    }
    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    return 0;
}

void StopWorker() {
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, WM_PEEK_STOP, 0, 0);
        // Nothing in the worker blocks for long (the toggle is a
        // posted message, and hold to peek skips hung windows), so wait
        // without a timeout: returning early would unload the mod under
        // a running thread.
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_workerReady) {
        CloseHandle(g_workerReady);
        g_workerReady = nullptr;
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing");
    LoadSettings();

    g_workerReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReady) {
        Wh_Log(L"Failed to create ready event (%lu)", GetLastError());
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0,
                                  &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"Failed to create worker thread (%lu)", GetLastError());
        CloseHandle(g_workerReady);
        g_workerReady = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_workerReady, INFINITE);

    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW,
                                        Hook_CreateWindowExW,
                                        &g_realCreateWindowExW)) {
        Wh_Log(L"Failed to hook CreateWindowExW");
        StopWorker();
        return FALSE;
    }

    Wh_Log(L"Active — click empty wallpaper to peek");
    return TRUE;
}

void Wh_ModAfterInit() {
    // After the CreateWindowExW hook is live, so a desktop window
    // created in between can't be missed.
    SubclassExistingWindows();
}

void Wh_ModUninit() {
    UnsubclassWindows();
    StopWorker();
    Wh_Log(L"Unloaded");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    Wh_Log(L"Settings reloaded");
}
