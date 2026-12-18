// ==WindhawkMod==
// @id              taskbar-app-folders
// @name            Taskbar App Folders
// @description     Phone-style app folders you pin anywhere on the taskbar, on Windows 10 and 11: a frosted-glass grid of your apps with search, dots on open apps, a + button to add apps, Store apps and web links
// @version         1.3
// @author          Daboor
// @github          https://github.com/Daboor-14
// @include         explorer.exe
// @license         MIT
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshell32 -lshlwapi -luuid -lgdi32 -lgdiplus -ldwmapi -lcomctl32 -lshcore -ladvapi32 -luser32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar App Folders

Put your apps into folders on the taskbar, like the app folders on a phone's
home screen.

Each folder gets its own taskbar button. The button's icon is a rounded tile
that shows the folder's apps. Click it and the folder grows out of the
taskbar as a frosted-glass panel with a search bar and a grid of your apps.
Click an app to open it.

## Putting a folder on the taskbar

1. Open this mod's **Settings** and add your folders (see below). Save.
2. Open **Start**, then **All apps**, and find the **Taskbar App Folders**
   group. Each folder is a shortcut in it.
3. Right-click a folder and choose **Pin to taskbar** (on Windows 11 it may
   be under **More**).

The pinned folder behaves like a pinned app: you can drag it to any spot,
it stays there after a restart, and it has no "running" line under it.
Windows doesn't let programs pin things by themselves, so this one step is
yours.

To remove a folder from the taskbar, right-click it and choose **Unpin from
taskbar**.

If you'd rather not pin anything, set **Folder buttons** to **Buttons the
mod adds by itself**. Those buttons appear by themselves, but Windows shows
them like open apps (with a line under them and in Alt+Tab), and they go
back to the end of the taskbar when Explorer restarts.

## Adding folders and apps

Open this mod's **Settings** and add a folder under **Folders**. Give it a
name, then add one line per app. A line can be:

- A full path: `C:\Program Files\Google\Chrome\Application\chrome.exe`
- A program name that Windows can find by itself: `notepad.exe`, `chrome.exe`
- A shortcut (`.lnk`), a document, or a folder
- A Microsoft Store app: `shell:AppsFolder\Microsoft.WindowsCalculator_8wekyb3d8bbwe!App`
- A web address: `https://web.whatsapp.com`

Environment variables like `%windir%` and `%USERPROFILE%` work.

To give an app a different name in the folder, write the name, then ` | `,
then the app: `Calculator | shell:AppsFolder\Microsoft.WindowsCalculator_8wekyb3d8bbwe!App`

**Finding a Store app's ID:** run `Get-StartApps` in PowerShell. The `AppID`
column is the part that goes after `shell:AppsFolder\`.

### Adding apps without opening the settings

Every folder also has a **folder on disk**. Whatever is in it shows up in the
folder after the apps from the settings: shortcuts, programs, documents and
folders. By default it's `%USERPROFILE%\Taskbar App Folders\<folder name>`,
and you can pick another one in the folder's settings.

- The **+ button** next to the search bar opens a file picker in the Start
  menu's programs folder. Pick one or more apps and they're added as
  shortcuts to the folder on disk.
- **Right-click an empty spot** in an open folder for **Add apps**, **Open
  folder in File Explorer** (drag anything in there) and **Change
  settings**.
- **Right-click an app** that came from the folder on disk for **Remove from
  folder**. A shortcut goes to the Recycle Bin. A real file or folder is
  deleted the normal way, so Windows may ask first.

Apps from the settings can only be removed in the settings. Changes made in
File Explorer show up the next time you open the folder. A folder shows up
to 120 entries from disk.

The default folder on disk follows the folder's name. If you rename a
folder, move its files to the new folder on disk, or set **Folder on disk**
to the old one.

## Looks

- **Wide** (the default, Windows 11): the folder's taskbar button gets
  wider and shows two big app icons and four small ones, like a big folder
  on a phone's home screen. **Click one of the big icons to open that app**
  right away; click the small ones to open the folder. The background
  follows the taskbar's light or dark look. The folder's name shows when
  you hover over it.
- **Square** is a normal taskbar button with a grid of up to nine small
  app icons (four on a small taskbar).
- On Windows 10, where buttons are always square, **Wide** shows the first
  three apps big and the next four small in the fourth corner, like a
  phone's App Library.
- **Open folder background:** frosted glass blurs whatever is behind the
  folder when it opens. Solid uses a plain color.
- **Opening animation:** grow out of the taskbar, fade in, or none. The
  folder closes with the same animation in reverse.

## Using a folder

- **Click** the folder's taskbar button to open it, and click it again (or
  anywhere else, or press Esc) to close it.
- **Type** to search the folder's apps. Enter opens the first match, Esc
  clears the search.
- **Click an app** to open it. If the app is already open, a dot shows under
  it and clicking switches to its window, like the taskbar does.
  **Shift+click** or **middle-click** opens a new window instead, and
  **Ctrl+Shift+click** opens it as administrator.
- **Right-click an app** for the same menu File Explorer shows for it (Open,
  Run as administrator, Open file location, Pin to Start, Properties,
  Uninstall for Store apps and so on). Shift+right-click adds the extra
  commands, like in File Explorer. Above it are **Switch to** and **Open
  new window** when the app is open, and below it **Add apps** and, for
  apps from the folder on disk, **Remove from folder**. On Windows 11 it's
  the full classic menu, the one behind "Show more options".
- **Arrow keys**, **Enter**, **Page Up**, **Page Down**, **Home** and
  **End** work while a folder is open.
- A big folder that doesn't fit on the screen scrolls with the mouse wheel.
- Opened from the keyboard (like **Win+number** for a pinned folder), the
  folder opens from the middle of the taskbar instead of the mouse.
- The **pencil button** next to the search bar opens Windhawk, where you can
  change this mod's settings. Windows may ask for permission first.

## Things to know

- Windows 10 draws every taskbar icon as a small square with no name under
  it, so there the look is squeezed into a square. On Windows 11 the mod
  widens the button itself; the first time, Windhawk downloads the
  taskbar's symbols, which can take a minute.
- When you change a folder's apps or looks, its pinned icon is updated. If
  the taskbar keeps showing the old icon, restarting Explorer (or signing
  out and in) refreshes it.
- A folder is opened by its position in the settings list. If you reorder
  folders, the pinned buttons follow the new order.
- If you turn the mod off, the pinned folders stay on the taskbar but open
  an empty File Explorer window. Unpin them, and delete the **Taskbar App
  Folders** group from the Start menu if you don't want it anymore.
- The frosted glass is a blurred picture of the screen taken when the folder
  opens. If something behind it moves, like a video, the glass doesn't
  follow.
- An app counts as open when one of its windows is on the taskbar. Apps
  started through a launcher (some games and chat apps) may not get a dot.
- Everything the mod does, like reading folders and icons, runs on its own
  thread, so a slow disk never freezes the taskbar.
- With an auto-hiding taskbar (also with mods like **Taskbar auto-hide when
  maximized**), the taskbar stays up while a folder is open, and hides
  again after it closes.
- Only Windows 10 64-bit and Windows 11 are supported.

## Similar mods

[Taskbar Mini Folders](https://windhawk.net/mods/taskbar-mini-folders) shows
folders from disk as tiles inside the Windows 11 taskbar itself, next to the
Start button. This mod uses pinned taskbar buttons instead, so it also works
on Windows 10, and each folder can sit anywhere between your pinned apps.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- folders:
  - - name: Windows tools
      $name: Folder name
      $description: Shown in the open folder and on the taskbar button's tooltip and preview
    - items:
      - '%windir%\explorer.exe'
      - '%windir%\notepad.exe'
      - 'Calculator | shell:AppsFolder\Microsoft.WindowsCalculator_8wekyb3d8bbwe!App'
      - '%windir%\System32\cmd.exe'
      - 'Control Panel | shell:ControlPanelFolder'
      $name: Apps
      $description: >-
        One app per line: a full path, a program name like chrome.exe, a
        shortcut, a shell:AppsFolder\... Store app, or a web address. To set
        the name shown in the folder, write: Name | app
    - path: ''
      $name: Folder on disk
      $description: >-
        Its shortcuts and files show up after the apps above, and the +
        button adds apps here. Empty uses
        %USERPROFILE%\Taskbar App Folders\<folder name>
  $name: Folders
  $description: Each folder becomes its own taskbar button
- buttonMode: pinned
  $name: Folder buttons
  $description: >-
    Pinned shortcuts look and act like pinned apps. Pin each one from Start,
    All apps, Taskbar App Folders (right-click, Pin to taskbar).
  $options:
  - pinned: Shortcuts you pin to the taskbar (recommended)
  - window: Buttons the mod adds by itself (they look like open apps)
- buttonStyle: wide
  $name: Folder button style
  $description: >-
    Wide works on Windows 11: a click on one of the two big icons opens that
    app, anywhere else opens the folder. On Windows 10 it's a square with
    three big icons and four small ones
  $options:
  - wide: Wide, two big icons and four small, like a phone's big folder
  - square: Square, a grid of small icons
- background: glass
  $name: Open folder background
  $options:
  - glass: Frosted glass
  - solid: Solid color
- animation: zoom
  $name: Opening animation
  $options:
  - zoom: Grow out of the taskbar
  - fade: Fade in
  - none: None
- showSearch: true
  $name: Show the search bar and the + and edit buttons
- columns: 4
  $name: Apps per row
  $description: How many apps fit on one row of an open folder (1 to 12)
- iconSize: 48
  $name: Icon size in an open folder
  $description: In pixels at 100% display scaling (24 to 128)
- theme: auto
  $name: Colors
  $options:
  - auto: Follow Windows (light or dark taskbar)
  - dark: Dark
  - light: Light
- closeAfterLaunch: true
  $name: Close the folder after opening an app
- showRunning: true
  $name: Show a dot under apps that are open
- switchToRunning: true
  $name: Clicking an open app switches to it
  $description: >-
    Like the taskbar. Shift+click or middle-click always opens a new window
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>

#include <commctrl.h>
#include <commoncontrols.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <propsys.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>

#include <windhawk_utils.h>

#include <inspectable.h>

// The Windows 11 taskbar is made with XAML; the wide folder buttons change it.
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

constexpr wchar_t kButtonClass[] = L"Windhawk_TaskbarAppFolders_Button";
constexpr wchar_t kPopupClass[] = L"Windhawk_TaskbarAppFolders_Popup";

constexpr UINT WM_APP_RELOAD = WM_APP + 1;
constexpr UINT WM_APP_EXIT = WM_APP + 2;
constexpr UINT WM_APP_SHOW_POPUP = WM_APP + 3;
constexpr UINT WM_APP_REMINIMIZE = WM_APP + 4;
// wParam: folder number. lParam: 1 to skip the check for changes on disk.
constexpr UINT WM_APP_OPEN_FOLDER = WM_APP + 5;

constexpr wchar_t kListenerClass[] = L"Windhawk_TaskbarAppFolders_Listener";

// Every folder's app ID starts with this, followed by its number.
constexpr wchar_t kAppIdPrefix[] = L"Windhawk.TaskbarAppFolders.Folder";

// A pinned folder's shortcut runs explorer.exe with a folder whose name
// contains this and the folder's number. The mod catches that launch and
// opens the folder instead.
constexpr wchar_t kOpenMarker[] = L"\\taskbarappfolders-open-";

constexpr UINT_PTR kAnimTimerId = 1;
constexpr UINT_PTR kOutsideClickTimerId = 2;
constexpr UINT_PTR kCaretTimerId = 3;

constexpr double kOpenAnimMs = 240;
constexpr double kCloseAnimMs = 150;

// Hit-test results besides an app's slot in the grid.
constexpr int kHitNone = -1;
constexpr int kHitSearch = -2;
constexpr int kHitEdit = -3;
constexpr int kHitAdd = -4;

constexpr int kMaxFolders = 20;
constexpr int kMaxItemsPerFolder = 60;  // Lines in the settings.
constexpr int kMaxDiskItems = 120;      // Entries of the folder on disk.

// A click on the folder's taskbar button while the folder is open closes it
// (by taking focus away). Ignore the "open" that follows within this window.
constexpr DWORD kReopenGuardMs = 600;
constexpr DWORD kDoubleRequestGuardMs = 300;

// System.AppUserModel.* property keys.
constexpr GUID kAppUserModelFmtid = {
    0x9F4C2855,
    0x9F79,
    0x4B39,
    {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}};
const PROPERTYKEY kPkeyRelaunchCommand = {kAppUserModelFmtid, 2};
const PROPERTYKEY kPkeyRelaunchIconResource = {kAppUserModelFmtid, 3};
const PROPERTYKEY kPkeyRelaunchDisplayName = {kAppUserModelFmtid, 4};
const PROPERTYKEY kPkeyAppUserModelId = {kAppUserModelFmtid, 5};
const PROPERTYKEY kPkeyPreventPinning = {kAppUserModelFmtid, 9};

// IImageList, defined here because not every toolchain's uuid library has it.
constexpr IID kIidImageList = {
    0x46EB5926,
    0x582E,
    0x4017,
    {0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x50}};

// Defined here for the same reason.
constexpr CLSID kClsidFileOpenDialog = {
    0xDC1C5A9C,
    0xE88A,
    0x4DDE,
    {0xA5, 0xA1, 0x60, 0xF8, 0x2A, 0x20, 0xAE, 0xF7}};
constexpr GUID kFolderIdCommonPrograms = {
    0x0139D44E,
    0x6AFE,
    0x49F2,
    {0x86, 0x90, 0x3D, 0xAF, 0xCA, 0xE6, 0xFF, 0xB8}};

// GDI+ PNG encoder.
constexpr CLSID kPngEncoderClsid = {
    0x557CF406,
    0x1A04,
    0x11D3,
    {0x9A, 0x73, 0x00, 0x00, 0xF8, 0x1E, 0xF3, 0x2E}};

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

enum class Theme { Auto, Dark, Light };
enum class ButtonStyle { Square, Wide };
enum class Animation { Zoom, Fade, None };

struct Settings {
    int columns = 4;
    int iconSize = 48;
    Theme theme = Theme::Auto;
    bool pinned = true;  // Pinned shortcuts instead of the mod's own buttons.
    ButtonStyle buttonStyle = ButtonStyle::Wide;
    bool glass = true;
    Animation animation = Animation::Zoom;
    bool showSearch = true;
    bool closeAfterLaunch = true;
    bool showRunning = true;
    bool switchToRunning = true;
    bool wideButtons = true;
} g_settings;

struct Item {
    std::wstring label;
    std::wstring target;  // Expanded and resolved.
    PIDLIST_ABSOLUTE pidl = nullptr;
    bool isUrl = false;
    bool missing = false;
    std::unique_ptr<Gdiplus::Bitmap> icon;

    // Set for entries of the folder on disk: the file itself, which
    // "Remove from folder" deletes.
    std::wstring diskPath;

    // What a running window of this app looks like, to show it as open.
    std::wstring exePath;  // The program the item starts.
    std::wstring appId;    // A Store or packaged app's AppUserModelID.

    Item() = default;
    Item(const Item&) = delete;
    Item& operator=(const Item&) = delete;
    ~Item() {
        if (pidl) {
            CoTaskMemFree(pidl);
        }
    }
};

struct Folder {
    int number = 0;  // Its place in the settings list, from 1.
    std::wstring name;
    std::vector<std::unique_ptr<Item>> items;
    HWND button = nullptr;
    HICON bigIcon = nullptr;
    HICON smallIcon = nullptr;
    std::wstring iconPath;
    std::wstring diskDir;    // The folder on disk, which may not exist yet.
    DWORD diskSignature = 0;  // Of its contents when they were read.
    DWORD lastPopupClose = 0;
    DWORD lastShowRequest = 0;

    Folder() = default;
    Folder(const Folder&) = delete;
    Folder& operator=(const Folder&) = delete;
};

std::vector<std::unique_ptr<Folder>> g_folders;

struct Layout {
    float scale = 1.0f;
    int shadow = 0;
    int pad = 0;
    int searchH = 0;     // 0 when the search bar is hidden.
    RECT searchRect = {};
    RECT editRect = {};
    RECT addRect = {};
    RECT titleRect = {};
    int titleH = 0;
    int cellW = 0;
    int cellH = 0;
    int icon = 0;
    int radius = 0;
    int cols = 1;
    int rows = 1;      // Rows of all the folder's apps.
    int viewRows = 1;  // Rows that fit; the rest scrolls.
    int panelW = 0;
    int panelH = 0;
    int width = 0;   // Window width, shadow included.
    int height = 0;  // Window height, shadow included.
    int gridX = 0;
    int gridY = 0;
};

struct PopupState {
    HWND hwnd = nullptr;
    int folder = -1;
    // hover, pressed and keySel are slots in the grid (positions in
    // `visible`), or kHitSearch / kHitEdit.
    int hover = kHitNone;
    int pressed = kHitNone;
    int keySel = kHitNone;
    bool trackingMouse = false;
    bool light = false;
    POINT pos = {};
    POINT anchor = {};  // The point on the taskbar it opened from.
    Layout layout;

    // Search.
    std::wstring query;
    std::vector<int> visible;  // Indexes into the folder's items.
    bool caretOn = true;

    // Scrolling, in rows, for folders taller than the screen.
    int scrollRow = 0;
    int wheelDelta = 0;

    // A window of each item's app that is open, by item index, or null.
    std::vector<HWND> running;

    // Animation. progress goes from 0 (hidden) to 1 (fully open).
    double progress = 0;
    double animFrom = 0;
    double animStartMs = 0;
    bool closing = false;
    POINT pivot = {};  // The point the folder grows out of, in the window.

    // The frosted-glass background and the drawn folder, kept between frames.
    std::unique_ptr<Gdiplus::Bitmap> backdrop;
    std::unique_ptr<Gdiplus::Bitmap> frame;
    bool frameDirty = true;
} g_popup;

HINSTANCE g_module = nullptr;
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_readyEvent = nullptr;
ULONG_PTR g_gdiplusToken = 0;
UINT g_taskbarCreatedMsg = 0;
bool g_reloadPending = false;
std::atomic<HWND> g_listener{nullptr};
// The listener window, for reload and exit requests. Messages to a window
// survive the modal loops of menus and dialogs; thread messages don't.
std::atomic<HWND> g_controlWindow{nullptr};
// A folder to open once the reload in progress is done, and the point it
// opened from before.
int g_openAfterReload = 0;
POINT g_reopenAnchor = {};
bool g_reopenHasAnchor = false;
bool g_exitRequested = false;

// While a folder is open, the auto-hidden taskbar on its monitor stays up
// (set by the UI thread, read on the taskbar's thread).
std::atomic<HMONITOR> g_keepTaskbarMonitor{nullptr};

// The wide tile picture of each folder, by folder number, as a file:/// URI.
// Written by the UI thread, read on the taskbar's thread.
std::mutex g_wideTilesMutex;
std::map<int, std::wstring> g_wideTileUris;
std::map<int, int> g_wideTileItemCounts;  // To know if a big icon has an app.

constexpr UINT WM_APP_REFRESH_TILES = WM_APP + 6;
// wParam: folder number. lParam: the app's index in the folder.
constexpr UINT WM_APP_LAUNCH_ITEM = WM_APP + 7;
// When a big icon was last clicked, to keep the folder from also opening if
// the taskbar button gets the click too.
std::atomic<DWORD> g_bigIconClickTick{0};
void RefreshTaskbarTiles();

// Menus and dialogs run their own message loops. A reload or exit that
// arrives during one waits until it's closed, because the folders it
// destroys may still be in use there.
int g_modalDepth = 0;
bool g_deferredReload = false;
bool g_deferredExit = false;
IFileDialog* g_activeDialog = nullptr;

void PostControl(UINT msg) {
    HWND window = g_controlWindow;
    if (!window || !PostMessageW(window, msg, 0, 0)) {
        PostThreadMessageW(g_threadId, msg, 0, 0);
    }
}

struct ModalScope {
    ModalScope() { g_modalDepth++; }
    ~ModalScope() {
        if (--g_modalDepth == 0) {
            if (g_deferredExit) {
                g_deferredExit = false;
                PostControl(WM_APP_EXIT);
            } else if (g_deferredReload) {
                g_deferredReload = false;
                PostControl(WM_APP_RELOAD);
            }
        }
    }
    ModalScope(const ModalScope&) = delete;
    ModalScope& operator=(const ModalScope&) = delete;
};

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

std::wstring Trim(const std::wstring& s) {
    size_t start = s.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) {
        return L"";
    }
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::wstring StripQuotes(const std::wstring& s) {
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

std::wstring ExpandEnv(const std::wstring& s) {
    DWORD needed = ExpandEnvironmentStringsW(s.c_str(), nullptr, 0);
    if (!needed) {
        return s;
    }
    std::wstring out(needed, L'\0');
    ExpandEnvironmentStringsW(s.c_str(), out.data(), needed);
    out.resize(wcslen(out.c_str()));
    return out;
}

bool StartsWithNoCase(const std::wstring& s, const wchar_t* prefix) {
    size_t len = wcslen(prefix);
    return s.size() >= len && _wcsnicmp(s.c_str(), prefix, len) == 0;
}

bool IsUrl(const std::wstring& s) {
    return StartsWithNoCase(s, L"http://") || StartsWithNoCase(s, L"https://") ||
           StartsWithNoCase(s, L"mailto:");
}

std::wstring ReadStringSetting(PCWSTR name, int a = -1, int b = -1) {
    PCWSTR value;
    if (b >= 0) {
        value = Wh_GetStringSetting(name, a, b);
    } else if (a >= 0) {
        value = Wh_GetStringSetting(name, a);
    } else {
        value = Wh_GetStringSetting(name);
    }
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

bool IsLightTheme() {
    if (g_settings.theme == Theme::Light) {
        return true;
    }
    if (g_settings.theme == Theme::Dark) {
        return false;
    }
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                     L"Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr,
                     &value, &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return false;
}

DWORD HashString(const std::wstring& s, DWORD hash = 2166136261u) {
    for (wchar_t c : s) {
        hash ^= static_cast<DWORD>(c);
        hash *= 16777619u;
    }
    return hash;
}

DWORD HashBytes(const std::vector<BYTE>& bytes, DWORD hash = 2166136261u) {
    for (BYTE b : bytes) {
        hash ^= b;
        hash *= 16777619u;
    }
    return hash;
}

// Finds a bare program name ("chrome.exe", "notepad") the way Run does.
std::wstring ResolveTarget(const std::wstring& raw) {
    std::wstring t = ExpandEnv(StripQuotes(Trim(raw)));
    if (t.empty() || IsUrl(t)) {
        return t;
    }
    bool bareName = t.find_first_of(L"\\/:") == std::wstring::npos;
    if (!bareName) {
        return t;
    }

    WCHAR found[MAX_PATH];
    if (SearchPathW(nullptr, t.c_str(), L".exe", MAX_PATH, found, nullptr)) {
        return found;
    }

    std::wstring exeName = t;
    if (!PathFindExtensionW(exeName.c_str())[0]) {
        exeName += L".exe";
    }
    std::wstring key =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\" + exeName;
    for (HKEY root : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {
        WCHAR value[MAX_PATH * 2];
        DWORD size = sizeof(value);
        if (RegGetValueW(root, key.c_str(), nullptr, RRF_RT_REG_SZ, nullptr,
                         value, &size) == ERROR_SUCCESS) {
            return StripQuotes(Trim(value));
        }
    }
    return t;
}

// ---------------------------------------------------------------------------
// Icons
// ---------------------------------------------------------------------------

// Converts an HICON to a GDI+ bitmap, keeping its transparency. Also returns
// the area that holds visible pixels.
std::unique_ptr<Gdiplus::Bitmap> BitmapFromIcon(HICON icon, RECT* content) {
    ICONINFO ii = {};
    if (!GetIconInfo(icon, &ii)) {
        return nullptr;
    }
    std::unique_ptr<Gdiplus::Bitmap> result;
    if (ii.hbmColor) {
        BITMAP bm = {};
        GetObjectW(ii.hbmColor, sizeof(bm), &bm);
        int w = bm.bmWidth;
        int h = bm.bmHeight;
        if (w > 0 && h > 0 && w <= 1024 && h <= 1024) {
            BITMAPINFO bi = {};
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = w;
            bi.bmiHeader.biHeight = -h;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;

            std::vector<DWORD> color(static_cast<size_t>(w) * h);
            HDC dc = GetDC(nullptr);
            GetDIBits(dc, ii.hbmColor, 0, h, color.data(), &bi,
                      DIB_RGB_COLORS);

            bool hasAlpha = false;
            for (DWORD px : color) {
                if (px & 0xFF000000) {
                    hasAlpha = true;
                    break;
                }
            }
            if (!hasAlpha && ii.hbmMask) {
                std::vector<DWORD> mask(color.size());
                GetDIBits(dc, ii.hbmMask, 0, h, mask.data(), &bi,
                          DIB_RGB_COLORS);
                for (size_t i = 0; i < color.size(); i++) {
                    color[i] = (mask[i] & 0x00FFFFFF)
                                   ? 0
                                   : ((color[i] & 0x00FFFFFF) | 0xFF000000);
                }
            }
            ReleaseDC(nullptr, dc);

            RECT bounds = {w, h, 0, 0};
            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    if (color[static_cast<size_t>(y) * w + x] & 0xFF000000) {
                        bounds.left = std::min<LONG>(bounds.left, x);
                        bounds.top = std::min<LONG>(bounds.top, y);
                        bounds.right = std::max<LONG>(bounds.right, x + 1);
                        bounds.bottom = std::max<LONG>(bounds.bottom, y + 1);
                    }
                }
            }
            if (content) {
                *content = bounds;
            }

            result = std::make_unique<Gdiplus::Bitmap>(w, h,
                                                       PixelFormat32bppARGB);
            Gdiplus::BitmapData data = {};
            Gdiplus::Rect rect(0, 0, w, h);
            if (result->LockBits(&rect, Gdiplus::ImageLockModeWrite,
                                 PixelFormat32bppARGB,
                                 &data) == Gdiplus::Ok) {
                for (int y = 0; y < h; y++) {
                    memcpy(static_cast<BYTE*>(data.Scan0) + y * data.Stride,
                           color.data() + static_cast<size_t>(y) * w,
                           static_cast<size_t>(w) * 4);
                }
                result->UnlockBits(&data);
            } else {
                result.reset();
            }
        }
    }
    if (ii.hbmColor) {
        DeleteObject(ii.hbmColor);
    }
    if (ii.hbmMask) {
        DeleteObject(ii.hbmMask);
    }
    return result;
}

std::unique_ptr<Gdiplus::Bitmap> IconFromSystemList(int listType, int index,
                                                    RECT* content) {
    IImageList* list = nullptr;
    if (FAILED(SHGetImageList(listType, kIidImageList,
                              reinterpret_cast<void**>(&list))) ||
        !list) {
        return nullptr;
    }
    HICON icon = nullptr;
    list->GetIcon(index, ILD_TRANSPARENT, &icon);
    list->Release();
    if (!icon) {
        return nullptr;
    }
    auto bitmap = BitmapFromIcon(icon, content);
    DestroyIcon(icon);
    return bitmap;
}

void LoadItemIcon(Item& item) {
    int index = -1;
    SHFILEINFOW sfi = {};
    if (item.pidl) {
        if (SHGetFileInfoW(reinterpret_cast<LPCWSTR>(item.pidl), 0, &sfi,
                           sizeof(sfi), SHGFI_PIDL | SHGFI_SYSICONINDEX)) {
            index = sfi.iIcon;
        }
    } else if (item.isUrl) {
        if (SHGetFileInfoW(L".url", FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                           SHGFI_USEFILEATTRIBUTES | SHGFI_SYSICONINDEX)) {
            index = sfi.iIcon;
        }
    }
    if (index < 0) {
        SHSTOCKICONINFO ssi = {sizeof(ssi)};
        if (SUCCEEDED(SHGetStockIconInfo(SIID_APPLICATION, SHGSI_SYSICONINDEX,
                                         &ssi))) {
            index = ssi.iSysImageIndex;
        }
    }
    if (index < 0) {
        return;
    }

    // The 256px list draws apps that only have small icons as a 48px icon
    // in the corner of an empty canvas. Use the 48px list for those.
    RECT content = {};
    auto jumbo = IconFromSystemList(SHIL_JUMBO, index, &content);
    if (jumbo && (content.right > 48 || content.bottom > 48)) {
        item.icon = std::move(jumbo);
        return;
    }
    item.icon = IconFromSystemList(SHIL_EXTRALARGE, index, nullptr);
    if (!item.icon) {
        item.icon = std::move(jumbo);
    }
}

void AddRoundRect(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& r,
                  float radius) {
    float d = std::min({radius * 2.0f, r.Width, r.Height});
    if (d <= 0.5f) {
        path.AddRectangle(r);
        return;
    }
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    path.CloseFigure();
}

void SetQuality(Gdiplus::Graphics& g) {
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
    g.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
}

void DrawItemIcon(Gdiplus::Graphics& g, const Folder& folder, int index,
                  float x, float y, float size) {
    if (index < static_cast<int>(folder.items.size()) &&
        folder.items[index]->icon) {
        g.DrawImage(folder.items[index]->icon.get(),
                    Gdiplus::RectF(x, y, size, size));
    }
}

void FillTileBackground(Gdiplus::Graphics& g, const Gdiplus::RectF& r,
                        float radius, bool light) {
    // A soft see-through tile, like a phone's folder: a little darker than
    // a light taskbar, a little lighter than a dark one.
    Gdiplus::GraphicsPath path;
    AddRoundRect(path, r, radius);
    Gdiplus::SolidBrush bg(light ? Gdiplus::Color(34, 0, 0, 0)
                                 : Gdiplus::Color(64, 255, 255, 255));
    g.FillPath(&bg, &path);
    if (std::min(r.Width, r.Height) >= 32) {
        Gdiplus::Pen border(light ? Gdiplus::Color(22, 0, 0, 0)
                                  : Gdiplus::Color(36, 255, 255, 255),
                            std::max(1.0f, r.Height / 96.0f));
        g.DrawPath(&border, &path);
    }
}

// The folder tile on the taskbar button: always square, because the taskbar
// draws every button icon square.
//
// Square style: a grid of small icons, 3x3 (2x2 when tiny).
// Big and small style, squeezed into a square like a category of a phone's
// App Library: three big icons, and four small ones together in the fourth
// corner (just four big ones when tiny).
void DrawTile(Gdiplus::Graphics& g, const Folder& folder, float x, float y,
              float size, bool light) {
    SetQuality(g);
    FillTileBackground(g, Gdiplus::RectF(x, y, size, size), size * 0.24f,
                       light);

    if (g_settings.buttonStyle == ButtonStyle::Square) {
        int n = size >= 30 ? 3 : 2;
        float pad = size * (n == 3 ? 0.13f : 0.14f);
        float gap = size * (n == 3 ? 0.05f : 0.07f);
        float cell = (size - 2 * pad - (n - 1) * gap) / n;
        int count = std::min<int>(n * n, static_cast<int>(folder.items.size()));
        for (int i = 0; i < count; i++) {
            DrawItemIcon(g, folder, i, x + pad + (i % n) * (cell + gap),
                         y + pad + (i / n) * (cell + gap), cell);
        }
        return;
    }

    float pad = size * 0.11f;
    float gap = size * 0.07f;
    float big = (size - 2 * pad - gap) / 2;
    auto cellX = [&](int col) { return x + pad + col * (big + gap); };
    auto cellY = [&](int row) { return y + pad + row * (big + gap); };
    bool tiny = size < 24 || folder.items.size() <= 4;
    int bigCount = tiny ? 4 : 3;
    for (int i = 0; i < bigCount; i++) {
        DrawItemIcon(g, folder, i, cellX(i % 2), cellY(i / 2), big);
    }
    if (tiny) {
        return;
    }
    float smallGap = big * 0.14f;
    float small = (big - smallGap) / 2;
    for (int i = 0; i < 4; i++) {
        DrawItemIcon(g, folder, 3 + i, cellX(1) + (i % 2) * (small + smallGap),
                     cellY(1) + (i / 2) * (small + smallGap), small);
    }
}

// The wide tile, like a phone's big folder: two big icons, then four small
// ones in a 2x2 grid. Its width is about 2.64 times its height.
float WideTileWidth(float height) {
    float pad = height * 0.12f;
    float gap = height * 0.06f;
    float big = height - 2 * pad;
    return 2 * pad + 3 * big + 2 * gap;
}

void DrawWideTile(Gdiplus::Graphics& g, const Folder& folder, float x,
                  float y, float height, bool light, bool background = true) {
    SetQuality(g);
    float pad = height * 0.12f;
    float gap = height * 0.06f;
    float big = height - 2 * pad;
    if (background) {
        FillTileBackground(
            g, Gdiplus::RectF(x, y, WideTileWidth(height), height),
            height * 0.3f, light);
    }
    DrawItemIcon(g, folder, 0, x + pad, y + pad, big);
    DrawItemIcon(g, folder, 1, x + pad + big + gap, y + pad, big);
    float sx = x + pad + 2 * (big + gap);
    float smallGap = big * 0.12f;
    float small = (big - smallGap) / 2;
    for (int i = 0; i < 4; i++) {
        DrawItemIcon(g, folder, i + 2, sx + (i % 2) * (small + smallGap),
                     y + pad + (i / 2) * (small + smallGap), small);
    }
}

std::unique_ptr<Gdiplus::Bitmap> RenderTile(const Folder& folder, int size,
                                            bool light) {
    auto bitmap =
        std::make_unique<Gdiplus::Bitmap>(size, size, PixelFormat32bppARGB);
    Gdiplus::Graphics g(bitmap.get());
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    DrawTile(g, folder, 0, 0, static_cast<float>(size), light);
    return bitmap;
}

bool EncodePng(Gdiplus::Bitmap& bitmap, std::vector<BYTE>& out) {
    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream))) {
        return false;
    }
    bool ok = bitmap.Save(stream, &kPngEncoderClsid, nullptr) == Gdiplus::Ok;
    if (ok) {
        STATSTG stat = {};
        LARGE_INTEGER zero = {};
        ok = SUCCEEDED(stream->Stat(&stat, STATFLAG_NONAME)) &&
             SUCCEEDED(stream->Seek(zero, STREAM_SEEK_SET, nullptr));
        if (ok) {
            out.resize(static_cast<size_t>(stat.cbSize.QuadPart));
            ULONG read = 0;
            ok = SUCCEEDED(stream->Read(out.data(),
                                        static_cast<ULONG>(out.size()),
                                        &read)) &&
                 read == out.size();
        }
    }
    stream->Release();
    return ok;
}

// Builds the tile as a multi-size .ico file, which the taskbar uses for the
// button (through the shortcut's icon or the window's relaunch icon).
bool BuildTileIco(const Folder& folder, bool light, std::vector<BYTE>& file) {
    const int sizes[] = {16, 20, 24, 32, 40, 48, 64, 96, 128, 256};
    std::vector<std::vector<BYTE>> images;
    for (int size : sizes) {
        auto bitmap = RenderTile(folder, size, light);
        std::vector<BYTE> png;
        if (!EncodePng(*bitmap, png)) {
            return false;
        }
        images.push_back(std::move(png));
    }

    struct IconDirEntry {
        BYTE width;
        BYTE height;
        BYTE colorCount;
        BYTE reserved;
        WORD planes;
        WORD bitCount;
        DWORD bytesInRes;
        DWORD imageOffset;
    };
    static_assert(sizeof(IconDirEntry) == 16);

    file.clear();
    auto put = [&](const void* data, size_t len) {
        const BYTE* p = static_cast<const BYTE*>(data);
        file.insert(file.end(), p, p + len);
    };
    WORD header[3] = {0, 1, static_cast<WORD>(images.size())};
    put(header, sizeof(header));
    DWORD offset = static_cast<DWORD>(sizeof(header) +
                                      images.size() * sizeof(IconDirEntry));
    for (size_t i = 0; i < images.size(); i++) {
        IconDirEntry entry = {};
        entry.width = static_cast<BYTE>(sizes[i] >= 256 ? 0 : sizes[i]);
        entry.height = entry.width;
        entry.planes = 1;
        entry.bitCount = 32;
        entry.bytesInRes = static_cast<DWORD>(images[i].size());
        entry.imageOffset = offset;
        offset += entry.bytesInRes;
        put(&entry, sizeof(entry));
    }
    for (const auto& image : images) {
        put(image.data(), image.size());
    }
    return true;
}

bool WriteFileBytes(const std::wstring& path, const std::vector<BYTE>& file) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    bool ok = WriteFile(h, file.data(), static_cast<DWORD>(file.size()),
                        &written, nullptr) &&
              written == file.size();
    CloseHandle(h);
    return ok;
}

HICON RenderTileIcon(const Folder& folder, int size, bool light) {
    auto bitmap = RenderTile(folder, size, light);
    HICON icon = nullptr;
    bitmap->GetHICON(&icon);
    return icon;
}

std::wstring IconDirectory() {
    WCHAR dir[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(dir, MAX_PATH) || !dir[0]) {
        GetTempPathW(MAX_PATH, dir);
        PathAppendW(dir, L"TaskbarAppFolders");
    }
    SHCreateDirectoryExW(nullptr, dir, nullptr);
    return dir;
}

void DeleteUnusedIcons(const std::wstring& dir,
                       const std::vector<std::wstring>& alsoKeep) {
    WIN32_FIND_DATAW fd;
    std::wstring pattern = dir + L"\\folder-*.ico";
    HANDLE find = FindFirstFileW(pattern.c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        std::wstring path = dir + L"\\" + fd.cFileName;
        bool used = false;
        for (const auto& folder : g_folders) {
            if (_wcsicmp(folder->iconPath.c_str(), path.c_str()) == 0) {
                used = true;
                break;
            }
        }
        for (const auto& keep : alsoKeep) {
            if (_wcsicmp(keep.c_str(), path.c_str()) == 0) {
                used = true;
                break;
            }
        }
        if (!used) {
            DeleteFileW(path.c_str());
        }
    } while (FindNextFileW(find, &fd));
    FindClose(find);
}

// ---------------------------------------------------------------------------
// Window identity on the taskbar
// ---------------------------------------------------------------------------

HRESULT SetStringProperty(IPropertyStore* store, const PROPERTYKEY& key,
                          const std::wstring& value) {
    PROPVARIANT pv;
    PropVariantInit(&pv);
    size_t bytes = (value.size() + 1) * sizeof(wchar_t);
    pv.pwszVal = static_cast<LPWSTR>(CoTaskMemAlloc(bytes));
    if (!pv.pwszVal) {
        return E_OUTOFMEMORY;
    }
    memcpy(pv.pwszVal, value.c_str(), bytes);
    pv.vt = VT_LPWSTR;
    HRESULT hr = store->SetValue(key, pv);
    PropVariantClear(&pv);
    return hr;
}

void SetWindowIdentity(HWND hwnd, int index, const Folder& folder) {
    IPropertyStore* store = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store))) ||
        !store) {
        Wh_Log(L"No property store for folder %d", index);
        return;
    }

    // A separate app ID per folder keeps each folder on its own button,
    // apart from File Explorer's windows.
    SetStringProperty(store, kPkeyAppUserModelId,
                      kAppIdPrefix + std::to_wstring(folder.number));

    if (!folder.iconPath.empty()) {
        SetStringProperty(store, kPkeyRelaunchCommand, L"explorer.exe");
        SetStringProperty(store, kPkeyRelaunchDisplayName, folder.name);
        SetStringProperty(store, kPkeyRelaunchIconResource,
                          folder.iconPath + L",0");
    }

    PROPVARIANT pv;
    PropVariantInit(&pv);
    pv.vt = VT_BOOL;
    pv.boolVal = VARIANT_TRUE;
    store->SetValue(kPkeyPreventPinning, pv);

    store->Release();
}

void ClearWindowIdentity(HWND hwnd) {
    IPropertyStore* store = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store))) ||
        !store) {
        return;
    }
    PROPVARIANT empty;
    PropVariantInit(&empty);
    for (const PROPERTYKEY* key :
         {&kPkeyRelaunchCommand, &kPkeyRelaunchIconResource,
          &kPkeyRelaunchDisplayName, &kPkeyPreventPinning,
          &kPkeyAppUserModelId}) {
        store->SetValue(*key, empty);
    }
    store->Release();
}

void ShowButtonMinimized(HWND hwnd) {
    WINDOWPLACEMENT wp = {sizeof(wp)};
    GetWindowPlacement(hwnd, &wp);
    wp.flags = 0;
    wp.showCmd = SW_SHOWMINNOACTIVE;
    wp.rcNormalPosition = {-32000, -32000, -31900, -31900};
    SetWindowPlacement(hwnd, &wp);
}

// ---------------------------------------------------------------------------
// Pinned mode: a Start menu shortcut per folder
// ---------------------------------------------------------------------------
//
// Windows doesn't let a program pin things to the taskbar, so each folder
// gets a shortcut in the Start menu that the user pins. The shortcut runs
// explorer.exe on a folder whose name holds kOpenMarker and the folder's
// number. The launch hook below catches that and opens the folder instead.
// If the hook ever misses, File Explorer opens that (empty) folder.
//
// The shortcut carries the folder's own app ID, so the pinned button keeps
// its own place on the taskbar and doesn't join File Explorer's button.

Folder* FindFolderByNumber(int number) {
    for (auto& folder : g_folders) {
        if (folder->number == number) {
            return folder.get();
        }
    }
    return nullptr;
}

std::wstring StartMenuFolderPath() {
    WCHAR dir[MAX_PATH] = {};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_PROGRAMS, nullptr,
                                SHGFP_TYPE_CURRENT, dir)) ||
        !dir[0]) {
        return L"";
    }
    PathAppendW(dir, L"Taskbar App Folders");
    return dir;
}

// Where Windows keeps the shortcuts of pinned taskbar buttons.
std::wstring PinnedTaskbarPath() {
    WCHAR dir[MAX_PATH] = {};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr,
                                SHGFP_TYPE_CURRENT, dir)) ||
        !dir[0]) {
        return L"";
    }
    PathAppendW(dir,
                L"Microsoft\\Internet Explorer\\Quick Launch\\User Pinned"
                L"\\TaskBar");
    return dir;
}

std::wstring SafeFileName(const std::wstring& name) {
    std::wstring out;
    for (wchar_t c : name) {
        out += (c < 32 || wcschr(L"\\/:*?\"<>|", c)) ? L' ' : c;
    }
    out = Trim(out);
    while (!out.empty() && (out.back() == L'.' || out.back() == L' ')) {
        out.pop_back();
    }
    if (out.size() > 80) {
        out.resize(80);
    }
    return out;
}

// The folder number in one of the mod's app IDs, or 0.
int AppIdNumber(const std::wstring& appId) {
    size_t len = wcslen(kAppIdPrefix);
    if (appId.size() <= len ||
        _wcsnicmp(appId.c_str(), kAppIdPrefix, len) != 0) {
        return 0;
    }
    return _wtoi(appId.c_str() + len);
}

IShellLinkW* LoadShortcut(const std::wstring& path, DWORD mode) {
    IShellLinkW* link = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link))) ||
        !link) {
        return nullptr;
    }
    IPersistFile* file = nullptr;
    bool ok = SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&file))) && file &&
              SUCCEEDED(file->Load(path.c_str(), mode));
    if (file) {
        file->Release();
    }
    if (!ok) {
        link->Release();
        return nullptr;
    }
    return link;
}

bool SaveShortcut(IShellLinkW* link, const std::wstring& path) {
    IPersistFile* file = nullptr;
    if (FAILED(link->QueryInterface(IID_PPV_ARGS(&file))) || !file) {
        return false;
    }
    bool ok = SUCCEEDED(file->Save(path.c_str(), TRUE));
    file->Release();
    return ok;
}

std::wstring ReadShortcutAppId(IShellLinkW* link) {
    std::wstring result;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&store))) && store) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(store->GetValue(kPkeyAppUserModelId, &pv)) &&
            pv.vt == VT_LPWSTR && pv.pwszVal) {
            result = pv.pwszVal;
        }
        PropVariantClear(&pv);
        store->Release();
    }
    return result;
}

std::wstring ExplorerPath() {
    WCHAR path[MAX_PATH] = {};
    GetWindowsDirectoryW(path, MAX_PATH);
    PathAppendW(path, L"explorer.exe");
    return path;
}

// True if the shortcut at `path` already is what WriteFolderShortcut would
// write, so the Start menu isn't touched for nothing.
bool ShortcutUpToDate(const std::wstring& path, const Folder& folder,
                      const std::wstring& args) {
    IShellLinkW* link = LoadShortcut(path, STGM_READ);
    if (!link) {
        return false;
    }
    WCHAR icon[MAX_PATH] = {};
    int iconIndex = 0;
    WCHAR linkArgs[1024] = {};
    WCHAR description[1024] = {};
    bool same = SUCCEEDED(link->GetIconLocation(icon, MAX_PATH, &iconIndex)) &&
                SUCCEEDED(link->GetArguments(linkArgs, ARRAYSIZE(linkArgs))) &&
                SUCCEEDED(link->GetDescription(description,
                                               ARRAYSIZE(description))) &&
                _wcsicmp(icon, folder.iconPath.c_str()) == 0 &&
                _wcsicmp(linkArgs, args.c_str()) == 0 &&
                folder.name == description &&
                AppIdNumber(ReadShortcutAppId(link)) == folder.number;
    link->Release();
    return same;
}

bool WriteFolderShortcut(const std::wstring& path, const Folder& folder,
                         const std::wstring& args) {
    IShellLinkW* link = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link))) ||
        !link) {
        return false;
    }
    link->SetPath(ExplorerPath().c_str());
    link->SetArguments(args.c_str());
    link->SetDescription(folder.name.c_str());
    if (!folder.iconPath.empty()) {
        link->SetIconLocation(folder.iconPath.c_str(), 0);
    }

    bool ok = false;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&store))) && store) {
        ok = SUCCEEDED(SetStringProperty(
                 store, kPkeyAppUserModelId,
                 kAppIdPrefix + std::to_wstring(folder.number))) &&
             SUCCEEDED(store->Commit());
        store->Release();
    }
    ok = ok && SaveShortcut(link, path);
    link->Release();
    return ok;
}

// Writes a shortcut for every folder in pinned mode, and removes the mod's
// shortcuts that aren't needed anymore (all of them in window mode). Only
// shortcuts that carry one of the mod's app IDs are ever removed.
void SyncStartMenuShortcuts(const std::wstring& storageDir) {
    std::wstring dir = StartMenuFolderPath();
    if (dir.empty()) {
        return;
    }

    bool changed = false;
    std::vector<std::wstring> keep;
    if (g_settings.pinned && !g_folders.empty()) {
        SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
        for (const auto& folder : g_folders) {
            std::wstring number = std::to_wstring(folder->number);
            std::wstring openDir = storageDir + kOpenMarker + number;
            CreateDirectoryW(openDir.c_str(), nullptr);
            std::wstring args = L"\"" + openDir + L"\"";

            std::wstring base = SafeFileName(folder->name);
            if (base.empty()) {
                base = L"Folder " + number;
            }
            std::wstring path = dir + L"\\" + base + L".lnk";
            for (const auto& used : keep) {
                if (_wcsicmp(used.c_str(), path.c_str()) == 0) {
                    // Two folders with the same name.
                    path = dir + L"\\" + base + L" (" + number + L").lnk";
                    break;
                }
            }
            keep.push_back(path);

            if (ShortcutUpToDate(path, *folder, args)) {
                continue;
            }
            if (WriteFolderShortcut(path, *folder, args)) {
                SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW, path.c_str(),
                               nullptr);
                changed = true;
            } else {
                Wh_Log(L"Couldn't write the shortcut %s", path.c_str());
            }
        }
    }

    WIN32_FIND_DATAW fd;
    std::wstring pattern = dir + L"\\*.lnk";
    HANDLE find = FindFirstFileW(pattern.c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            std::wstring path = dir + L"\\" + fd.cFileName;
            bool wanted = false;
            for (const auto& used : keep) {
                if (_wcsicmp(used.c_str(), path.c_str()) == 0) {
                    wanted = true;
                    break;
                }
            }
            if (wanted) {
                continue;
            }
            int number = 0;
            if (IShellLinkW* link = LoadShortcut(path, STGM_READ)) {
                number = AppIdNumber(ReadShortcutAppId(link));
                link->Release();
            }
            if (number > 0 && DeleteFileW(path.c_str())) {
                SHChangeNotify(SHCNE_DELETE, SHCNF_PATHW, path.c_str(), nullptr);
                changed = true;
            }
        } while (FindNextFileW(find, &fd));
        FindClose(find);
    }

    if (keep.empty() && RemoveDirectoryW(dir.c_str())) {
        changed = true;
    }
    if (changed) {
        SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, dir.c_str(), nullptr);
    }
}

// A pinned folder is a copy of its Start menu shortcut, so it keeps the old
// icon when the folder changes. Point it at the new icon. Icons of pinned
// folders that are gone from the settings are added to `keepIcons` so
// they're not deleted from under the taskbar.
void UpdatePinnedShortcuts(std::vector<std::wstring>& keepIcons) {
    std::wstring dir = PinnedTaskbarPath();
    if (dir.empty()) {
        return;
    }

    bool changed = false;
    WIN32_FIND_DATAW fd;
    std::wstring pattern = dir + L"\\*.lnk";
    HANDLE find = FindFirstFileW(pattern.c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        std::wstring path = dir + L"\\" + fd.cFileName;
        IShellLinkW* link = LoadShortcut(path, STGM_READWRITE);
        if (!link) {
            continue;
        }
        int number = AppIdNumber(ReadShortcutAppId(link));
        if (number > 0) {
            WCHAR icon[MAX_PATH] = {};
            int iconIndex = 0;
            link->GetIconLocation(icon, MAX_PATH, &iconIndex);
            WCHAR description[1024] = {};
            link->GetDescription(description, ARRAYSIZE(description));

            const Folder* folder = FindFolderByNumber(number);
            if (folder && !folder->iconPath.empty()) {
                if (_wcsicmp(icon, folder->iconPath.c_str()) != 0 ||
                    folder->name != description) {
                    link->SetIconLocation(folder->iconPath.c_str(), 0);
                    link->SetDescription(folder->name.c_str());
                    if (SaveShortcut(link, path)) {
                        SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW,
                                       path.c_str(), nullptr);
                        Wh_Log(L"Updated the pinned %s", path.c_str());
                        changed = true;
                    } else {
                        Wh_Log(L"Couldn't update the pinned %s", path.c_str());
                    }
                }
            } else if (icon[0]) {
                keepIcons.push_back(icon);
            }
        }
        link->Release();
    } while (FindNextFileW(find, &fd));
    FindClose(find);

    if (changed) {
        // Ask Explorer to drop its cached icons, so the taskbar picks up the
        // new ones.
        SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    }
}

// ---------------------------------------------------------------------------
// The folder on disk
// ---------------------------------------------------------------------------
//
// Every folder also shows what's in a folder on disk, so apps can be added
// with the + button or by dropping shortcuts there, without the settings.

std::wstring DefaultDiskDir(const std::wstring& folderName) {
    std::wstring name = SafeFileName(folderName);
    if (name.empty()) {
        name = L"Folder";
    }
    return ExpandEnv(L"%USERPROFILE%\\Taskbar App Folders\\") + name;
}

bool EnsureDirectory(const std::wstring& dir) {
    int result = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    return result == ERROR_SUCCESS || result == ERROR_ALREADY_EXISTS ||
           result == ERROR_FILE_EXISTS;
}

// The entries of the folder on disk, sorted the way File Explorer sorts
// names, and a signature of the folder's contents to notice changes.
std::vector<std::wstring> ListDiskEntries(const std::wstring& dir,
                                          DWORD* signature) {
    struct Entry {
        std::wstring name;
        FILETIME written;
        DWORD sizeLow;
    };
    std::vector<Entry> entries;
    if (!dir.empty()) {
        WIN32_FIND_DATAW fd;
        std::wstring pattern = dir + L"\\*";
        HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &fd,
                                       FindExSearchNameMatch, nullptr,
                                       FIND_FIRST_EX_LARGE_FETCH);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (wcscmp(fd.cFileName, L".") == 0 ||
                    wcscmp(fd.cFileName, L"..") == 0 ||
                    (fd.dwFileAttributes &
                     (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) ||
                    _wcsicmp(fd.cFileName, L"desktop.ini") == 0) {
                    continue;
                }
                entries.push_back(
                    {fd.cFileName, fd.ftLastWriteTime, fd.nFileSizeLow});
            } while (FindNextFileW(find, &fd));
            FindClose(find);
        }
    }
    std::sort(entries.begin(), entries.end(),
              [](const Entry& a, const Entry& b) {
                  return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
              });
    if (entries.size() > static_cast<size_t>(kMaxDiskItems)) {
        entries.resize(kMaxDiskItems);
    }

    DWORD hash = HashString(dir);
    std::vector<std::wstring> paths;
    for (const Entry& entry : entries) {
        hash = HashString(entry.name, hash);
        std::vector<BYTE> stamp(sizeof(FILETIME) + sizeof(DWORD));
        memcpy(stamp.data(), &entry.written, sizeof(FILETIME));
        memcpy(stamp.data() + sizeof(FILETIME), &entry.sizeLow, sizeof(DWORD));
        hash = HashBytes(stamp, hash);
        paths.push_back(dir + L"\\" + entry.name);
    }
    if (signature) {
        *signature = hash;
    }
    return paths;
}

// A name in `dir` that isn't taken yet: "name.lnk", then "name (2).lnk"...
std::wstring UniquePath(const std::wstring& dir, const std::wstring& fileName) {
    std::wstring path = dir + L"\\" + fileName;
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return path;
    }
    const wchar_t* ext = PathFindExtensionW(fileName.c_str());
    std::wstring stem = fileName.substr(0, ext - fileName.c_str());
    for (int n = 2; n < 1000; n++) {
        path = dir + L"\\" + stem + L" (" + std::to_wstring(n) + L")" + ext;
        if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
            return path;
        }
    }
    return L"";
}

// ---------------------------------------------------------------------------
// Open apps
// ---------------------------------------------------------------------------
//
// An item counts as open when a window on the taskbar belongs to its app:
// the same AppUserModelID (Store and packaged apps, and programs that set
// one), or else the same program file.

// "{known folder GUID}\path\app.exe", the shell:AppsFolder ID Windows uses
// for many desktop apps, as a full path.
std::wstring KnownFolderAppPath(const std::wstring& id) {
    if (id.size() < 40 || id[0] != L'{') {
        return L"";
    }
    size_t close = id.find(L'}');
    if (close == std::wstring::npos || close + 1 >= id.size() ||
        id[close + 1] != L'\\') {
        return L"";
    }
    GUID folderId;
    if (FAILED(CLSIDFromString(id.substr(0, close + 1).c_str(), &folderId))) {
        return L"";
    }
    PWSTR base = nullptr;
    if (FAILED(SHGetKnownFolderPath(folderId, KF_FLAG_DEFAULT, nullptr,
                                    &base)) ||
        !base) {
        return L"";
    }
    std::wstring path = std::wstring(base) + id.substr(close + 1);
    CoTaskMemFree(base);
    return path;
}

bool IsExePath(const std::wstring& path) {
    return path.size() > 4 &&
           _wcsicmp(path.c_str() + path.size() - 4, L".exe") == 0;
}

// Works out what a running window of the item's app looks like.
void FindItemIdentity(Item& item) {
    if (item.isUrl) {
        return;
    }
    const wchar_t kAppsFolder[] = L"shell:AppsFolder\\";
    if (StartsWithNoCase(item.target, kAppsFolder)) {
        std::wstring id = item.target.substr(ARRAYSIZE(kAppsFolder) - 1);
        std::wstring path = KnownFolderAppPath(id);
        if (IsExePath(path)) {
            item.exePath = path;
        } else if (IsExePath(id) && id.find(L':') != std::wstring::npos) {
            item.exePath = id;
        } else {
            item.appId = id;
        }
        return;
    }
    if (IsExePath(item.target)) {
        item.exePath = item.target;
        return;
    }
    const wchar_t* ext = PathFindExtensionW(item.target.c_str());
    if (_wcsicmp(ext, L".lnk") == 0) {
        if (IShellLinkW* link = LoadShortcut(item.target, STGM_READ)) {
            item.appId = ReadShortcutAppId(link);
            WCHAR path[MAX_PATH] = {};
            if (SUCCEEDED(link->GetPath(path, MAX_PATH, nullptr, 0)) &&
                IsExePath(path)) {
                item.exePath = ExpandEnv(path);
            }
            link->Release();
        }
    }
}

struct OpenWindow {
    HWND hwnd;
    std::wstring exePath;
    std::wstring appId;
};

std::wstring WindowAppId(HWND hwnd) {
    std::wstring result;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store))) &&
        store) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(store->GetValue(kPkeyAppUserModelId, &pv)) &&
            pv.vt == VT_LPWSTR && pv.pwszVal) {
            result = pv.pwszVal;
        }
        PropVariantClear(&pv);
        store->Release();
    }
    return result;
}

// A packaged app's AppUserModelID, from its process.
std::wstring ProcessAppId(HANDLE process) {
    using GetApplicationUserModelId_t = LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);
    static auto getAppId = reinterpret_cast<GetApplicationUserModelId_t>(
        reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),
                       "GetApplicationUserModelId")));
    if (!getAppId) {
        return L"";
    }
    WCHAR id[256];
    UINT32 length = ARRAYSIZE(id);
    if (getAppId(process, &length, id) != ERROR_SUCCESS) {
        return L"";
    }
    return id;
}

BOOL CALLBACK CollectOpenWindow(HWND hwnd, LPARAM lParam) {
    auto* windows = reinterpret_cast<std::vector<OpenWindow>*>(lParam);
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool appWindow = (exStyle & WS_EX_APPWINDOW) != 0;
    if (!appWindow &&
        ((exStyle & WS_EX_TOOLWINDOW) || GetWindow(hwnd, GW_OWNER))) {
        return TRUE;  // Not on the taskbar.
    }
    // Windows of apps that are suspended in the background are cloaked by
    // the app; windows on other virtual desktops (cloaked by the shell)
    // still count.
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        (cloaked & ~DWM_CLOAKED_SHELL)) {
        return TRUE;
    }
    WCHAR className[64];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        for (const wchar_t* shell :
             {L"Progman", L"WorkerW", L"Shell_TrayWnd",
              L"Shell_SecondaryTrayWnd", kButtonClass, kPopupClass}) {
            if (_wcsicmp(className, shell) == 0) {
                return TRUE;
            }
        }
    }

    OpenWindow window = {hwnd};
    window.appId = WindowAppId(hwnd);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR path[MAX_PATH];
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            window.exePath = path;
        }
        if (window.appId.empty()) {
            window.appId = ProcessAppId(process);
        }
        CloseHandle(process);
    }
    windows->push_back(std::move(window));
    return TRUE;
}

// For each item, the most recently used window of its app, or null.
std::vector<HWND> FindOpenWindows(const Folder& folder) {
    std::vector<OpenWindow> windows;
    EnumWindows(CollectOpenWindow, reinterpret_cast<LPARAM>(&windows));

    std::vector<HWND> result(folder.items.size(), nullptr);
    for (size_t i = 0; i < folder.items.size(); i++) {
        const Item& item = *folder.items[i];
        if (item.appId.empty() && item.exePath.empty()) {
            continue;
        }
        // EnumWindows lists windows from the top, so the first match is
        // the one used last.
        for (const OpenWindow& window : windows) {
            bool sameApp =
                !item.appId.empty() && !window.appId.empty()
                    ? _wcsicmp(item.appId.c_str(), window.appId.c_str()) == 0
                    : !item.exePath.empty() &&
                          _wcsicmp(item.exePath.c_str(),
                                   window.exePath.c_str()) == 0;
            if (sameApp) {
                result[i] = window.hwnd;
                break;
            }
        }
    }
    return result;
}

void SwitchToWindow(HWND hwnd) {
    if (IsIconic(hwnd)) {
        ShowWindowAsync(hwnd, SW_RESTORE);
    }
    SetForegroundWindow(hwnd);
}

// ---------------------------------------------------------------------------
// Popup
// ---------------------------------------------------------------------------

double NowMs() {
    LARGE_INTEGER frequency, counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return counter.QuadPart * 1000.0 / frequency.QuadPart;
}

double EaseOutCubic(double t) {
    t = std::clamp(t, 0.0, 1.0);
    double u = 1 - t;
    return 1 - u * u * u;
}

Gdiplus::RectF ToRectF(const RECT& r) {
    return Gdiplus::RectF(static_cast<float>(r.left), static_cast<float>(r.top),
                          static_cast<float>(r.right - r.left),
                          static_cast<float>(r.bottom - r.top));
}

bool PopupFolderValid() {
    return g_popup.folder >= 0 &&
           g_popup.folder < static_cast<int>(g_folders.size());
}

// maxPanelH: the tallest the panel may be; rows past that scroll.
Layout ComputeLayout(const Folder& folder, float scale, int columns,
                     int maxPanelH) {
    Layout l;
    l.scale = scale;
    auto px = [scale](float dip) {
        return static_cast<int>(std::lround(dip * scale));
    };
    int iconDip = std::clamp(g_settings.iconSize, 24, 128);
    l.icon = px(static_cast<float>(iconDip));
    l.shadow = px(18);
    l.pad = px(16);
    l.searchH = g_settings.showSearch ? px(40) : 0;
    l.titleH = px(38);
    l.cellW = px(static_cast<float>(std::max(iconDip + 36, 84)));
    l.cellH = px(static_cast<float>(iconDip + 40));
    l.radius = px(26);

    int count = static_cast<int>(folder.items.size());
    l.cols = std::clamp(columns, 1, 12);
    if (count > 0) {
        l.cols = std::min(l.cols, count);
        l.rows = (count + l.cols - 1) / l.cols;
    } else {
        l.cols = 2;
        l.rows = 1;
    }
    int minW = px(g_settings.showSearch ? 320.0f : 200.0f);
    l.panelW = std::max(l.pad * 2 + l.cols * l.cellW, minW);
    int searchBlock = l.searchH ? l.searchH + px(8) : 0;
    int chrome = l.pad + searchBlock + l.titleH + l.pad;
    l.viewRows = l.rows;
    if (maxPanelH > 0) {
        l.viewRows = std::clamp((maxPanelH - chrome) / l.cellH, 1, l.rows);
    }
    l.panelH = chrome + l.viewRows * l.cellH;
    l.width = l.panelW + 2 * l.shadow;
    l.height = l.panelH + 2 * l.shadow;

    int left = l.shadow + l.pad;
    int top = l.shadow + l.pad;
    int right = l.shadow + l.panelW - l.pad;
    if (l.searchH) {
        int h = l.searchH;
        l.editRect = {right - h, top, right, top + h};
        l.addRect = {l.editRect.left - px(8) - h, top, l.editRect.left - px(8),
                     top + h};
        l.searchRect = {left, top, l.addRect.left - px(10), top + h};
    }
    l.titleRect = {left + px(6), top + searchBlock, right,
                   top + searchBlock + l.titleH};
    l.gridX = l.shadow + (l.panelW - l.cols * l.cellW) / 2;
    l.gridY = l.titleRect.bottom;
    return l;
}

std::unique_ptr<Gdiplus::FontFamily> MakeFontFamily(const wchar_t* preferred) {
    auto family = std::make_unique<Gdiplus::FontFamily>(preferred);
    if (family->GetLastStatus() != Gdiplus::Ok) {
        family = std::make_unique<Gdiplus::FontFamily>(L"Segoe UI");
    }
    return family;
}

// The Windows icon font: Segoe Fluent Icons on Windows 11, Segoe MDL2 Assets
// on Windows 10.
std::unique_ptr<Gdiplus::FontFamily> MakeIconFontFamily() {
    for (const wchar_t* name : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
        auto family = std::make_unique<Gdiplus::FontFamily>(name);
        if (family->GetLastStatus() == Gdiplus::Ok) {
            return family;
        }
    }
    return nullptr;
}

constexpr wchar_t kGlyphSearch[] = L"\uE721";
constexpr wchar_t kGlyphEdit[] = L"\uE70F";
constexpr wchar_t kGlyphAdd[] = L"\uE710";

void DrawCentered(Gdiplus::Graphics& g, const wchar_t* text,
                  const Gdiplus::Font& font, const Gdiplus::RectF& rect,
                  const Gdiplus::Brush& brush) {
    Gdiplus::StringFormat format;
    format.SetAlignment(Gdiplus::StringAlignmentCenter);
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
    g.DrawString(text, -1, &font, rect, &format, &brush);
}

// The search bar (a pill with a magnifier) and the round edit button.
void DrawSearchRow(Gdiplus::Graphics& g, Gdiplus::Color textColor,
                   Gdiplus::Color subColor) {
    const Layout& l = g_popup.layout;
    const bool light = g_popup.light;
    const float s = l.scale;
    auto iconFamily = MakeIconFontFamily();
    auto textFamily = MakeFontFamily(L"Segoe UI");

    auto controlColor = [&](bool hot, bool down) {
        int a = light ? 120 : 34;
        if (hot) {
            a += light ? 40 : 14;
        }
        if (down) {
            a += light ? 40 : 14;
        }
        // A see-through white layer on both light and dark glass.
        return Gdiplus::Color(static_cast<BYTE>(a), 255, 255, 255);
    };
    Gdiplus::Pen outline(light ? Gdiplus::Color(28, 0, 0, 0)
                               : Gdiplus::Color(30, 255, 255, 255),
                         1.0f);

    // Search pill.
    Gdiplus::RectF sr = ToRectF(l.searchRect);
    Gdiplus::GraphicsPath pill;
    AddRoundRect(pill, sr, sr.Height / 2);
    Gdiplus::SolidBrush pillBrush(
        controlColor(g_popup.hover == kHitSearch, false));
    g.FillPath(&pillBrush, &pill);
    g.DrawPath(&outline, &pill);

    Gdiplus::SolidBrush subBrush(subColor);
    if (iconFamily) {
        Gdiplus::Font glyphFont(iconFamily.get(), 15.0f * s,
                                Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        DrawCentered(g, kGlyphSearch, glyphFont,
                     Gdiplus::RectF(sr.X + 4 * s, sr.Y, sr.Height, sr.Height),
                     subBrush);
    }

    float x0 = sr.X + sr.Height + 2 * s;
    float avail = sr.X + sr.Width - 16 * s - x0;
    Gdiplus::Font textFont(textFamily.get(), 14.0f * s,
                           Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::StringFormat format(Gdiplus::StringFormat::GenericTypographic());
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    format.SetFormatFlags(format.GetFormatFlags() |
                          Gdiplus::StringFormatFlagsNoWrap |
                          Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
    Gdiplus::RectF textRect(x0, sr.Y, std::max(avail, 1.0f), sr.Height);

    float caretX = x0;
    if (g_popup.query.empty()) {
        Gdiplus::SolidBrush placeholder(Gdiplus::Color(
            150, subColor.GetR(), subColor.GetG(), subColor.GetB()));
        g.DrawString(L"Search apps", -1, &textFont, textRect, &format,
                     &placeholder);
    } else {
        Gdiplus::RectF bounds;
        g.MeasureString(g_popup.query.c_str(), -1, &textFont,
                        Gdiplus::PointF(0, 0), &format, &bounds);
        if (bounds.Width > avail) {
            // Keep the end of a long search in view.
            format.SetAlignment(Gdiplus::StringAlignmentFar);
            caretX = x0 + avail;
        } else {
            caretX = x0 + bounds.Width;
        }
        Gdiplus::SolidBrush textBrush(textColor);
        g.SetClip(textRect);
        g.DrawString(g_popup.query.c_str(), -1, &textFont, textRect, &format,
                     &textBrush);
        g.ResetClip();
    }
    if (g_popup.caretOn && !g_popup.closing) {
        Gdiplus::Pen caret(textColor, std::max(1.0f, s));
        float cy = sr.Y + sr.Height / 2;
        float half = 9.0f * s;
        g.DrawLine(&caret, caretX + s, cy - half, caretX + s, cy + half);
    }

    // The + (add apps) and edit buttons.
    Gdiplus::SolidBrush glyphBrush(textColor);
    auto drawRoundButton = [&](const RECT& rect, int hit, const wchar_t* glyph,
                               const wchar_t* fallback) {
        Gdiplus::RectF er = ToRectF(rect);
        Gdiplus::GraphicsPath circle;
        circle.AddEllipse(er);
        Gdiplus::SolidBrush circleBrush(
            controlColor(g_popup.hover == hit, g_popup.pressed == hit));
        g.FillPath(&circleBrush, &circle);
        g.DrawPath(&outline, &circle);
        if (iconFamily) {
            Gdiplus::Font glyphFont(iconFamily.get(), 16.0f * s,
                                    Gdiplus::FontStyleRegular,
                                    Gdiplus::UnitPixel);
            DrawCentered(g, glyph, glyphFont, er, glyphBrush);
        } else {
            Gdiplus::Font small(textFamily.get(), 11.0f * s,
                                Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            DrawCentered(g, fallback, small, er, glyphBrush);
        }
    };
    drawRoundButton(l.addRect, kHitAdd, kGlyphAdd, L"+");
    drawRoundButton(l.editRect, kHitEdit, kGlyphEdit, L"Edit");
}

int VisibleRowCount() {
    int cols = std::max(g_popup.layout.cols, 1);
    return (static_cast<int>(g_popup.visible.size()) + cols - 1) / cols;
}

int MaxScrollRow() {
    return std::max(0, VisibleRowCount() - g_popup.layout.viewRows);
}

void DrawPopup(Gdiplus::Graphics& g, const Folder& folder) {
    const Layout& l = g_popup.layout;
    const bool light = g_popup.light;
    SetQuality(g);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

    Gdiplus::RectF panel(static_cast<float>(l.shadow),
                         static_cast<float>(l.shadow),
                         static_cast<float>(l.panelW),
                         static_cast<float>(l.panelH));
    float radius = static_cast<float>(l.radius);

    // Soft shadow.
    for (int k = l.shadow; k >= 1; k--) {
        Gdiplus::GraphicsPath shadowPath;
        Gdiplus::RectF r = panel;
        r.Inflate(static_cast<float>(k), static_cast<float>(k));
        r.Y += l.scale * 3;
        AddRoundRect(shadowPath, r, radius + k);
        Gdiplus::SolidBrush brush(Gdiplus::Color(light ? 3 : 4, 0, 0, 0));
        g.FillPath(&brush, &shadowPath);
    }

    // Panel: frosted glass (the blurred screen behind it, tinted) or solid.
    Gdiplus::GraphicsPath panelPath;
    AddRoundRect(panelPath, panel, radius);
    if (g_popup.backdrop) {
        Gdiplus::TextureBrush glass(g_popup.backdrop.get(),
                                    Gdiplus::WrapModeTileFlipXY);
        glass.TranslateTransform(panel.X, panel.Y);
        glass.ScaleTransform(
            panel.Width / static_cast<float>(g_popup.backdrop->GetWidth()),
            panel.Height / static_cast<float>(g_popup.backdrop->GetHeight()));
        g.FillPath(&glass, &panelPath);
        Gdiplus::SolidBrush tint(light ? Gdiplus::Color(150, 246, 246, 246)
                                       : Gdiplus::Color(150, 32, 32, 32));
        g.FillPath(&tint, &panelPath);
    } else {
        Gdiplus::SolidBrush panelBrush(light
                                           ? Gdiplus::Color(246, 249, 249, 249)
                                           : Gdiplus::Color(246, 38, 38, 38));
        g.FillPath(&panelBrush, &panelPath);
    }
    Gdiplus::Pen panelPen(light ? Gdiplus::Color(40, 0, 0, 0)
                                : Gdiplus::Color(44, 255, 255, 255),
                          1.0f);
    g.DrawPath(&panelPen, &panelPath);

    Gdiplus::Color textColor = light ? Gdiplus::Color(255, 26, 26, 26)
                                     : Gdiplus::Color(255, 245, 245, 245);
    Gdiplus::Color subColor = light ? Gdiplus::Color(255, 60, 60, 60)
                                    : Gdiplus::Color(255, 220, 220, 220);

    if (l.searchH) {
        DrawSearchRow(g, textColor, subColor);
    }

    // Title, on the left like a phone folder.
    Gdiplus::StringFormat titleFormat;
    titleFormat.SetAlignment(Gdiplus::StringAlignmentNear);
    titleFormat.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    titleFormat.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
    titleFormat.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
    auto titleFamily = MakeFontFamily(L"Segoe UI Semibold");
    Gdiplus::Font titleFont(titleFamily.get(), 18.0f * l.scale,
                            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush textBrush(textColor);
    g.DrawString(folder.name.c_str(), -1, &titleFont, ToRectF(l.titleRect),
                 &titleFormat, &textBrush);

    Gdiplus::StringFormat format;
    format.SetAlignment(Gdiplus::StringAlignmentCenter);
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
    format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
    auto labelFamily = MakeFontFamily(L"Segoe UI");
    Gdiplus::Font labelFont(labelFamily.get(), 12.0f * l.scale,
                            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush subBrush(subColor);

    if (folder.items.empty() || g_popup.visible.empty()) {
        Gdiplus::RectF emptyRect(panel.X + l.pad, static_cast<float>(l.gridY),
                                 panel.Width - 2 * l.pad,
                                 static_cast<float>(l.cellH));
        g.DrawString(folder.items.empty()
                         ? (l.searchH ? L"No apps yet. Click + to add some."
                                      : L"No apps yet. Right-click here to "
                                        L"add some.")
                         : L"No apps match your search.",
                     -1, &labelFont, emptyRect, &format, &subBrush);
        return;
    }

    float inner8 = 8.0f * l.scale;
    Gdiplus::RectF gridClip(panel.X, static_cast<float>(l.gridY), panel.Width,
                            static_cast<float>(l.viewRows * l.cellH));
    g.SetClip(gridClip);
    int firstSlot = g_popup.scrollRow * l.cols;
    int endSlot = std::min(static_cast<int>(g_popup.visible.size()),
                           (g_popup.scrollRow + l.viewRows) * l.cols);
    Gdiplus::SolidBrush dotBrush(Gdiplus::Color(
        210, subColor.GetR(), subColor.GetG(), subColor.GetB()));
    for (int slot = firstSlot; slot < endSlot; slot++) {
        int itemIndex = g_popup.visible[slot];
        const Item& item = *folder.items[itemIndex];
        int col = slot % l.cols;
        int row = slot / l.cols - g_popup.scrollRow;
        Gdiplus::RectF cell(static_cast<float>(l.gridX + col * l.cellW),
                            static_cast<float>(l.gridY + row * l.cellH),
                            static_cast<float>(l.cellW),
                            static_cast<float>(l.cellH));

        bool highlighted = slot == g_popup.hover || slot == g_popup.keySel;
        bool pressed = slot == g_popup.pressed;
        if (highlighted || pressed) {
            Gdiplus::RectF hl = cell;
            hl.Inflate(-3.0f * l.scale, -2.0f * l.scale);
            Gdiplus::GraphicsPath hlPath;
            AddRoundRect(hlPath, hl, 12.0f * l.scale);
            int a = pressed ? 2 : 1;
            Gdiplus::SolidBrush hlBrush(
                light ? Gdiplus::Color(static_cast<BYTE>(18 * a), 0, 0, 0)
                      : Gdiplus::Color(static_cast<BYTE>(26 * a), 255, 255,
                                       255));
            g.FillPath(&hlBrush, &hlPath);
        }

        float size = l.icon * (pressed ? 0.92f : 1.0f);
        float ix = cell.X + (cell.Width - size) / 2;
        float iy = cell.Y + inner8 + (l.icon - size) / 2;
        if (item.icon) {
            Gdiplus::RectF dest(ix, iy, size, size);
            if (item.missing) {
                Gdiplus::ColorMatrix matrix = {{{1, 0, 0, 0, 0},
                                                {0, 1, 0, 0, 0},
                                                {0, 0, 1, 0, 0},
                                                {0, 0, 0, 0.4f, 0},
                                                {0, 0, 0, 0, 1}}};
                Gdiplus::ImageAttributes attributes;
                attributes.SetColorMatrix(&matrix);
                g.DrawImage(item.icon.get(), dest, 0, 0,
                            static_cast<float>(item.icon->GetWidth()),
                            static_cast<float>(item.icon->GetHeight()),
                            Gdiplus::UnitPixel, &attributes);
            } else {
                g.DrawImage(item.icon.get(), dest);
            }
        }

        // A dot under apps that are open, like the dock on a Mac.
        if (g_settings.showRunning &&
            itemIndex < static_cast<int>(g_popup.running.size()) &&
            g_popup.running[itemIndex]) {
            float r = 1.75f * l.scale;
            float cx = cell.X + cell.Width / 2;
            float cy = cell.Y + inner8 + l.icon + 3.5f * l.scale;
            g.FillEllipse(&dotBrush, cx - r, cy - r, 2 * r, 2 * r);
        }

        Gdiplus::RectF labelRect(cell.X + 4 * l.scale,
                                 cell.Y + inner8 + l.icon + 6 * l.scale,
                                 cell.Width - 8 * l.scale, 18 * l.scale);
        g.DrawString(item.label.c_str(), -1, &labelFont, labelRect, &format,
                     &subBrush);
    }
    g.ResetClip();

    // A thin scroll bar when not every row fits.
    int maxScroll = MaxScrollRow();
    if (maxScroll > 0) {
        int total = VisibleRowCount();
        float track = static_cast<float>(l.viewRows * l.cellH) - 8 * l.scale;
        float thumb = std::max(track * l.viewRows / total, 24 * l.scale);
        float y = l.gridY + 4 * l.scale +
                  (track - thumb) * g_popup.scrollRow / maxScroll;
        float w = 4 * l.scale;
        float x = panel.X + panel.Width - l.pad / 2.0f - w / 2;
        Gdiplus::GraphicsPath bar;
        AddRoundRect(bar, Gdiplus::RectF(x, y, w, thumb), w / 2);
        Gdiplus::SolidBrush barBrush(light ? Gdiplus::Color(90, 0, 0, 0)
                                           : Gdiplus::Color(90, 255, 255, 255));
        g.FillPath(&barBrush, &bar);
    }
}

// Draws the whole folder at full size into g_popup.frame. Animation frames
// then only scale and fade this picture.
void BuildFrame() {
    const Layout& l = g_popup.layout;
    if (!g_popup.frame ||
        static_cast<int>(g_popup.frame->GetWidth()) != l.width ||
        static_cast<int>(g_popup.frame->GetHeight()) != l.height) {
        g_popup.frame = std::make_unique<Gdiplus::Bitmap>(
            l.width, l.height, PixelFormat32bppPARGB);
    }
    Gdiplus::Graphics g(g_popup.frame.get());
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    DrawPopup(g, *g_folders[g_popup.folder]);
    g_popup.frameDirty = false;
}

void RenderPopup() {
    if (!g_popup.hwnd || !PopupFolderValid()) {
        return;
    }
    if (g_popup.frameDirty || !g_popup.frame) {
        BuildFrame();
    }
    const Layout& l = g_popup.layout;

    double eased = EaseOutCubic(g_popup.progress);
    BYTE alpha = 255;
    float zoom = 1.0f;
    if (g_settings.animation != Animation::None) {
        alpha = static_cast<BYTE>(
            std::lround(255 * std::min(1.0, eased * 1.25)));
        zoom = g_settings.animation == Animation::Zoom
                   ? static_cast<float>(0.55 + 0.45 * eased)
                   : static_cast<float>(0.97 + 0.03 * eased);
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = l.width;
    bi.bmiHeader.biHeight = -l.height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) {
            DeleteObject(dib);
        }
        ReleaseDC(nullptr, screen);
        return;
    }
    memset(bits, 0, static_cast<size_t>(l.width) * l.height * 4);

    if (zoom >= 0.999f) {
        // Full size: copy the frame as is.
        Gdiplus::Rect all(0, 0, l.width, l.height);
        Gdiplus::BitmapData data;
        if (g_popup.frame->LockBits(&all, Gdiplus::ImageLockModeRead,
                                    PixelFormat32bppPARGB,
                                    &data) == Gdiplus::Ok) {
            for (int y = 0; y < l.height; y++) {
                memcpy(static_cast<BYTE*>(bits) + static_cast<size_t>(y) *
                                                      l.width * 4,
                       static_cast<BYTE*>(data.Scan0) +
                           static_cast<ptrdiff_t>(y) * data.Stride,
                       static_cast<size_t>(l.width) * 4);
            }
            g_popup.frame->UnlockBits(&data);
        }
    } else {
        // Draw straight into the DIB, premultiplied, as UpdateLayeredWindow
        // expects, scaled around the point the folder grows out of.
        Gdiplus::Bitmap canvas(l.width, l.height, l.width * 4,
                               PixelFormat32bppPARGB,
                               static_cast<BYTE*>(bits));
        Gdiplus::Graphics g(&canvas);
        g.SetInterpolationMode(Gdiplus::InterpolationModeBilinear);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        float px = static_cast<float>(g_popup.pivot.x);
        float py = static_cast<float>(g_popup.pivot.y);
        g.TranslateTransform(px, py);
        g.ScaleTransform(zoom, zoom);
        g.TranslateTransform(-px, -py);
        g.DrawImage(g_popup.frame.get(),
                    Gdiplus::RectF(0, 0, static_cast<float>(l.width),
                                   static_cast<float>(l.height)));
    }

    HDC mem = CreateCompatibleDC(screen);
    HGDIOBJ old = SelectObject(mem, dib);
    POINT src = {0, 0};
    SIZE size = {l.width, l.height};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_popup.hwnd, screen, &g_popup.pos, &size, mem, &src,
                        0, &blend, ULW_ALPHA);
    SelectObject(mem, old);
    DeleteDC(mem);
    DeleteObject(dib);
    ReleaseDC(nullptr, screen);
}

// Redraws the folder after something on it changed.
void InvalidatePopup() {
    g_popup.frameDirty = true;
    RenderPopup();
}

void StepAnimation() {
    double elapsed = NowMs() - g_popup.animStartMs;
    if (g_popup.closing) {
        g_popup.progress =
            std::max(0.0, g_popup.animFrom - elapsed / kCloseAnimMs);
        if (g_popup.progress <= 0) {
            DestroyWindow(g_popup.hwnd);
            return;
        }
    } else {
        g_popup.progress =
            std::min(1.0, g_popup.animFrom + elapsed / kOpenAnimMs);
    }
    RenderPopup();
    if (!g_popup.closing && g_popup.progress >= 1) {
        KillTimer(g_popup.hwnd, kAnimTimerId);
    }
}

// Closes the folder, with the closing animation unless `animate` is false.
void ClosePopup(bool animate = true) {
    HWND hwnd = g_popup.hwnd;
    if (!hwnd) {
        return;
    }
    if (!animate || g_settings.animation == Animation::None) {
        DestroyWindow(hwnd);
        return;
    }
    if (g_popup.closing) {
        return;
    }
    g_popup.closing = true;
    g_popup.animFrom = g_popup.progress;
    g_popup.animStartMs = NowMs();
    g_popup.hover = kHitNone;
    g_popup.pressed = kHitNone;
    g_popup.frameDirty = true;
    KillTimer(hwnd, kCaretTimerId);
    // Let clicks go to whatever is behind the folder while it closes.
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE,
                      GetWindowLongPtrW(hwnd, GWL_EXSTYLE) | WS_EX_TRANSPARENT);
    SetTimer(hwnd, kAnimTimerId, 10, nullptr);
}

// Blurs a 0xAARRGGBB picture in place with a box filter, a few times over,
// which looks close to a Gaussian blur.
void BoxBlur(std::vector<DWORD>& pixels, int w, int h, int r, int passes) {
    std::vector<DWORD> tmp(pixels.size());
    auto pass = [&](const std::vector<DWORD>& src, std::vector<DWORD>& dst,
                    bool horizontal) {
        int len = horizontal ? w : h;
        int lines = horizontal ? h : w;
        int n = 2 * r + 1;
        for (int line = 0; line < lines; line++) {
            auto at = [&](int i) -> DWORD {
                i = std::clamp(i, 0, len - 1);
                return horizontal ? src[static_cast<size_t>(line) * w + i]
                                  : src[static_cast<size_t>(i) * w + line];
            };
            int sum[3] = {};
            for (int i = -r; i <= r; i++) {
                DWORD c = at(i);
                sum[0] += c & 0xFF;
                sum[1] += (c >> 8) & 0xFF;
                sum[2] += (c >> 16) & 0xFF;
            }
            for (int i = 0; i < len; i++) {
                DWORD out = 0xFF000000u |
                            (static_cast<DWORD>(sum[2] / n) << 16) |
                            (static_cast<DWORD>(sum[1] / n) << 8) |
                            static_cast<DWORD>(sum[0] / n);
                if (horizontal) {
                    dst[static_cast<size_t>(line) * w + i] = out;
                } else {
                    dst[static_cast<size_t>(i) * w + line] = out;
                }
                DWORD add = at(i + r + 1);
                DWORD sub = at(i - r);
                sum[0] += static_cast<int>(add & 0xFF) -
                          static_cast<int>(sub & 0xFF);
                sum[1] += static_cast<int>((add >> 8) & 0xFF) -
                          static_cast<int>((sub >> 8) & 0xFF);
                sum[2] += static_cast<int>((add >> 16) & 0xFF) -
                          static_cast<int>((sub >> 16) & 0xFF);
            }
        }
    };
    for (int p = 0; p < passes; p++) {
        pass(pixels, tmp, true);
        pass(tmp, pixels, false);
    }
}

// Takes a picture of the screen where the folder is about to open, shrinks
// it and blurs it. The panel draws it stretched back up, which gives the
// frosted-glass look. Must run before the folder window is shown.
std::unique_ptr<Gdiplus::Bitmap> CaptureBlurredBackdrop(const RECT& rc,
                                                        float scale) {
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) {
        return nullptr;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) {
            DeleteObject(dib);
        }
        ReleaseDC(nullptr, screen);
        return nullptr;
    }
    HDC mem = CreateCompatibleDC(screen);
    HGDIOBJ old = SelectObject(mem, dib);
    BOOL ok = BitBlt(mem, 0, 0, w, h, screen, rc.left, rc.top,
                     SRCCOPY | CAPTUREBLT);
    SelectObject(mem, old);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!ok) {
        DeleteObject(dib);
        return nullptr;
    }
    GdiFlush();

    // Shrink by averaging blocks of f x f pixels.
    int f = std::max(2, static_cast<int>(std::lround(6 * scale)));
    int sw = std::max(1, (w + f - 1) / f);
    int sh = std::max(1, (h + f - 1) / f);
    std::vector<DWORD> small(static_cast<size_t>(sw) * sh);
    const DWORD* src = static_cast<const DWORD*>(bits);
    for (int sy = 0; sy < sh; sy++) {
        for (int sx = 0; sx < sw; sx++) {
            int x0 = sx * f, x1 = std::min(w, x0 + f);
            int y0 = sy * f, y1 = std::min(h, y0 + f);
            unsigned sum[3] = {};
            unsigned count = 0;
            for (int y = y0; y < y1; y++) {
                for (int x = x0; x < x1; x++) {
                    DWORD c = src[static_cast<size_t>(y) * w + x];
                    sum[0] += c & 0xFF;
                    sum[1] += (c >> 8) & 0xFF;
                    sum[2] += (c >> 16) & 0xFF;
                    count++;
                }
            }
            count = std::max(count, 1u);
            small[static_cast<size_t>(sy) * sw + sx] =
                0xFF000000u | ((sum[2] / count) << 16) |
                ((sum[1] / count) << 8) | (sum[0] / count);
        }
    }
    DeleteObject(dib);

    BoxBlur(small, sw, sh, 2, 3);

    auto bitmap =
        std::make_unique<Gdiplus::Bitmap>(sw, sh, PixelFormat32bppARGB);
    Gdiplus::Rect all(0, 0, sw, sh);
    Gdiplus::BitmapData data;
    if (bitmap->LockBits(&all, Gdiplus::ImageLockModeWrite,
                         PixelFormat32bppARGB, &data) != Gdiplus::Ok) {
        return nullptr;
    }
    for (int y = 0; y < sh; y++) {
        memcpy(static_cast<BYTE*>(data.Scan0) +
                   static_cast<ptrdiff_t>(y) * data.Stride,
               &small[static_cast<size_t>(y) * sw],
               static_cast<size_t>(sw) * 4);
    }
    bitmap->UnlockBits(&data);
    return bitmap;
}

// Lists the apps that match the search, in folder order.
void RebuildVisible() {
    g_popup.visible.clear();
    if (PopupFolderValid()) {
        const Folder& folder = *g_folders[g_popup.folder];
        for (int i = 0; i < static_cast<int>(folder.items.size()); i++) {
            if (g_popup.query.empty() ||
                StrStrIW(folder.items[i]->label.c_str(),
                         g_popup.query.c_str())) {
                g_popup.visible.push_back(i);
            }
        }
    }
    g_popup.hover = kHitNone;
    g_popup.pressed = kHitNone;
    g_popup.scrollRow = 0;
    // While searching, Enter opens the first match.
    g_popup.keySel = !g_popup.query.empty() && !g_popup.visible.empty()
                         ? 0
                         : kHitNone;
}

int PopupHitTest(int x, int y) {
    if (!PopupFolderValid()) {
        return kHitNone;
    }
    const Layout& l = g_popup.layout;
    POINT pt = {x, y};
    if (l.searchH) {
        if (PtInRect(&l.editRect, pt)) {
            return kHitEdit;
        }
        if (PtInRect(&l.addRect, pt)) {
            return kHitAdd;
        }
        if (PtInRect(&l.searchRect, pt)) {
            return kHitSearch;
        }
    }
    if (x < l.gridX || y < l.gridY) {
        return kHitNone;
    }
    int col = (x - l.gridX) / l.cellW;
    int row = (y - l.gridY) / l.cellH;
    if (col >= l.cols || row >= l.viewRows) {
        return kHitNone;
    }
    int slot = (row + g_popup.scrollRow) * l.cols + col;
    if (slot >= static_cast<int>(g_popup.visible.size())) {
        return kHitNone;
    }
    return slot;
}

void LaunchItem(const Item& item, bool asAdmin) {
    SHELLEXECUTEINFOW sei = {sizeof(sei)};
    sei.fMask = SEE_MASK_FLAG_LOG_USAGE;
    sei.nShow = SW_SHOWNORMAL;
    sei.lpVerb = asAdmin ? L"runas" : nullptr;

    std::wstring directory;
    if (!item.isUrl && PathFileExistsW(item.target.c_str()) &&
        !PathIsDirectoryW(item.target.c_str())) {
        directory = item.target;
        PathRemoveFileSpecW(directory.data());
        directory.resize(wcslen(directory.c_str()));
        sei.lpDirectory = directory.c_str();
    }

    if (item.pidl && !item.isUrl) {
        sei.fMask |= SEE_MASK_INVOKEIDLIST;
        sei.lpIDList = item.pidl;
    } else {
        sei.lpFile = item.target.c_str();
    }

    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Couldn't open %s, error %u", item.target.c_str(),
               GetLastError());
    }
}

void RequestReload();

// The open window to switch to instead of starting the app again, or null.
HWND SwitchTarget(int index) {
    if (!g_settings.switchToRunning || index < 0 ||
        index >= static_cast<int>(g_popup.running.size())) {
        return nullptr;
    }
    HWND hwnd = g_popup.running[index];
    return hwnd && IsWindow(hwnd) ? hwnd : nullptr;
}

// forceNew: start the app even if it's open (Shift+click, middle click).
void ActivateItem(int index, bool asAdmin, bool forceNew = false) {
    if (g_popup.folder < 0 ||
        g_popup.folder >= static_cast<int>(g_folders.size())) {
        return;
    }
    Folder& folder = *g_folders[g_popup.folder];
    if (index < 0 || index >= static_cast<int>(folder.items.size())) {
        return;
    }
    const Item& item = *folder.items[index];
    HWND open = asAdmin || forceNew ? nullptr : SwitchTarget(index);
    if (open) {
        ClosePopup();
        SwitchToWindow(open);
        return;
    }
    if (g_settings.closeAfterLaunch) {
        ClosePopup();
    }
    LaunchItem(item, asAdmin);
}

void ActivateSlot(int slot, bool asAdmin, bool forceNew = false) {
    if (slot < 0 || slot >= static_cast<int>(g_popup.visible.size())) {
        return;
    }
    ActivateItem(g_popup.visible[slot], asAdmin, forceNew);
}

// Reloads the folders, then opens this one again, where it was if `anchor`
// is given.
void RequestReopen(int number, const POINT* anchor) {
    g_openAfterReload = number;
    g_reopenHasAnchor = anchor != nullptr;
    if (anchor) {
        g_reopenAnchor = *anchor;
    }
    RequestReload();
}

// The + button: pick programs or shortcuts to copy into the folder on disk.
void AddAppsToFolder(int folderIndex) {
    if (folderIndex < 0 || folderIndex >= static_cast<int>(g_folders.size())) {
        return;
    }
    const Folder& folder = *g_folders[folderIndex];
    const std::wstring dir = folder.diskDir;
    const std::wstring name = folder.name;
    const int number = folder.number;
    bool hasAnchor = g_popup.hwnd && g_popup.folder == folderIndex;
    POINT anchor = g_popup.anchor;
    ClosePopup(false);

    int added = 0;
    {
        ModalScope modal;
        IFileOpenDialog* dialog = nullptr;
        if (FAILED(CoCreateInstance(kClsidFileOpenDialog, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(&dialog))) ||
            !dialog) {
            Wh_Log(L"Couldn't create the file dialog");
            return;
        }
        FILEOPENDIALOGOPTIONS options = 0;
        dialog->GetOptions(&options);
        dialog->SetOptions(options | FOS_ALLOWMULTISELECT |
                           FOS_NODEREFERENCELINKS | FOS_FILEMUSTEXIST |
                           FOS_FORCEFILESYSTEM | FOS_DONTADDTORECENT);
        std::wstring title = L"Add to " + name;
        dialog->SetTitle(title.c_str());
        dialog->SetOkButtonLabel(L"Add");
        COMDLG_FILTERSPEC filters[] = {
            {L"Apps and shortcuts", L"*.exe;*.lnk;*.url;*.appref-ms"},
            {L"All files", L"*.*"},
        };
        dialog->SetFileTypes(ARRAYSIZE(filters), filters);
        // Start in the Start menu's programs, where most apps' shortcuts are.
        IShellItem* start = nullptr;
        if (SUCCEEDED(SHGetKnownFolderItem(kFolderIdCommonPrograms,
                                           KF_FLAG_DEFAULT, nullptr,
                                           IID_PPV_ARGS(&start))) &&
            start) {
            dialog->SetFolder(start);
            start->Release();
        }

        g_activeDialog = dialog;
        HRESULT hr = dialog->Show(nullptr);
        g_activeDialog = nullptr;

        IShellItemArray* results = nullptr;
        if (SUCCEEDED(hr) && SUCCEEDED(dialog->GetResults(&results)) &&
            results && !g_exitRequested) {
            if (!EnsureDirectory(dir)) {
                Wh_Log(L"Couldn't create %s", dir.c_str());
            }
            DWORD count = 0;
            results->GetCount(&count);
            for (DWORD k = 0; k < count; k++) {
                IShellItem* picked = nullptr;
                PWSTR path = nullptr;
                if (FAILED(results->GetItemAt(k, &picked)) || !picked) {
                    continue;
                }
                if (SUCCEEDED(picked->GetDisplayName(SIGDN_FILESYSPATH,
                                                     &path)) &&
                    path) {
                    std::wstring source = path;
                    CoTaskMemFree(path);
                    const wchar_t* ext = PathFindExtensionW(source.c_str());
                    std::wstring fileName = PathFindFileNameW(source.c_str());
                    bool isShortcut = _wcsicmp(ext, L".lnk") == 0 ||
                                      _wcsicmp(ext, L".url") == 0 ||
                                      _wcsicmp(ext, L".appref-ms") == 0;
                    if (isShortcut) {
                        // A copy of the shortcut, so it keeps its icon and
                        // arguments.
                        std::wstring dest = UniquePath(dir, fileName);
                        if (!dest.empty() &&
                            CopyFileW(source.c_str(), dest.c_str(), TRUE)) {
                            added++;
                        }
                    } else {
                        // A new shortcut to the program or file.
                        std::wstring stem = fileName.substr(
                            0, PathFindExtensionW(fileName.c_str()) -
                                   fileName.c_str());
                        std::wstring dest = UniquePath(dir, stem + L".lnk");
                        IShellLinkW* link = nullptr;
                        if (!dest.empty() &&
                            SUCCEEDED(CoCreateInstance(
                                CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link))) &&
                            link) {
                            std::wstring workDir = source;
                            PathRemoveFileSpecW(workDir.data());
                            workDir.resize(wcslen(workDir.c_str()));
                            link->SetPath(source.c_str());
                            link->SetWorkingDirectory(workDir.c_str());
                            if (SaveShortcut(link, dest)) {
                                added++;
                            }
                            link->Release();
                        }
                    }
                }
                picked->Release();
            }
            results->Release();
        } else if (results) {
            results->Release();
        }
        dialog->Release();
    }

    Wh_Log(L"Added %d apps to %s", added, dir.c_str());
    if (!g_exitRequested) {
        RequestReopen(number, hasAnchor ? &anchor : nullptr);
    }
}

// Deletes an entry of the folder on disk (to the Recycle Bin).
void RemoveFromFolder(int folderIndex, int itemIndex) {
    if (folderIndex < 0 || folderIndex >= static_cast<int>(g_folders.size())) {
        return;
    }
    const Folder& folder = *g_folders[folderIndex];
    if (itemIndex < 0 || itemIndex >= static_cast<int>(folder.items.size()) ||
        folder.items[itemIndex]->diskPath.empty()) {
        return;
    }
    std::wstring path = folder.items[itemIndex]->diskPath;
    const int number = folder.number;
    bool hasAnchor = g_popup.hwnd && g_popup.folder == folderIndex;
    POINT anchor = g_popup.anchor;
    ClosePopup(false);

    const wchar_t* ext = PathFindExtensionW(path.c_str());
    bool isShortcut = _wcsicmp(ext, L".lnk") == 0 ||
                      _wcsicmp(ext, L".url") == 0 ||
                      _wcsicmp(ext, L".appref-ms") == 0;
    bool removed = false;
    {
        ModalScope modal;
        std::wstring from = path;
        from.push_back(L'\0');  // The list ends with two nulls.
        SHFILEOPSTRUCTW op = {};
        op.wFunc = FO_DELETE;
        op.pFrom = from.c_str();
        // Shortcuts go without asking; anything else asks first.
        op.fFlags = FOF_ALLOWUNDO |
                    (isShortcut ? FOF_NOCONFIRMATION | FOF_SILENT : 0);
        removed = SHFileOperationW(&op) == 0 && !op.fAnyOperationsAborted;
    }
    if (removed && !g_exitRequested) {
        RequestReopen(number, hasAnchor ? &anchor : nullptr);
    }
}

void OpenDiskFolder(int folderIndex) {
    if (folderIndex < 0 || folderIndex >= static_cast<int>(g_folders.size())) {
        return;
    }
    std::wstring dir = g_folders[folderIndex]->diskDir;
    ClosePopup();
    if (!EnsureDirectory(dir)) {
        Wh_Log(L"Couldn't create %s", dir.c_str());
        return;
    }
    SHELLEXECUTEINFOW sei = {sizeof(sei)};
    sei.lpFile = dir.c_str();
    sei.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Couldn't open %s, error %u", dir.c_str(), GetLastError());
    }
}

void OpenWindhawk();

// Right-click on an empty spot of the folder.
void ShowFolderMenu(POINT screenPt) {
    if (!PopupFolderValid()) {
        return;
    }
    const int folderIndex = g_popup.folder;

    enum { kAdd = 1, kOpenFolder, kSettings };
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, kAdd, L"Add apps...");
    AppendMenuW(menu, MF_STRING, kOpenFolder, L"Open folder in File Explorer");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kSettings, L"Change settings");

    int command;
    {
        ModalScope modal;
        command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                 screenPt.x, screenPt.y, 0, g_popup.hwnd,
                                 nullptr);
    }
    DestroyMenu(menu);
    if (g_exitRequested) {
        return;
    }

    switch (command) {
        case kAdd:
            AddAppsToFolder(folderIndex);
            break;
        case kOpenFolder:
            OpenDiskFolder(folderIndex);
            break;
        case kSettings:
            OpenWindhawk();
            break;
    }
}

// The shell's context menu while it's open, for its submenus that draw
// themselves (Send to, Open with...).
IContextMenu2* g_shellMenu2 = nullptr;
IContextMenu3* g_shellMenu3 = nullptr;

bool HandleShellMenuMessage(UINT msg, WPARAM wParam, LPARAM lParam,
                            LRESULT* result) {
    if (msg != WM_INITMENUPOPUP && msg != WM_DRAWITEM &&
        msg != WM_MEASUREITEM && msg != WM_MENUCHAR) {
        return false;
    }
    *result = 0;
    if (g_shellMenu3) {
        return SUCCEEDED(
            g_shellMenu3->HandleMenuMsg2(msg, wParam, lParam, result));
    }
    if (g_shellMenu2 && msg != WM_MENUCHAR) {
        return SUCCEEDED(g_shellMenu2->HandleMenuMsg(msg, wParam, lParam));
    }
    return false;
}

// The same right-click menu File Explorer shows for the item.
IContextMenu* GetShellMenu(const Item& item, HWND owner) {
    if (!item.pidl || item.isUrl) {
        return nullptr;
    }
    IShellFolder* parent = nullptr;
    PCUITEMID_CHILD child = nullptr;
    if (FAILED(SHBindToParent(item.pidl, IID_PPV_ARGS(&parent), &child)) ||
        !parent) {
        return nullptr;
    }
    IContextMenu* menu = nullptr;
    if (FAILED(parent->GetUIObjectOf(owner, 1, &child, IID_IContextMenu,
                                     nullptr,
                                     reinterpret_cast<void**>(&menu)))) {
        menu = nullptr;
    }
    parent->Release();
    return menu;
}

void ShowItemMenu(int index, POINT screenPt) {
    if (!PopupFolderValid()) {
        return;
    }
    Folder& folder = *g_folders[g_popup.folder];
    if (index < 0 || index >= static_cast<int>(folder.items.size())) {
        return;
    }
    const Item& item = *folder.items[index];
    const int folderIndex = g_popup.folder;
    HWND open = SwitchTarget(index);

    enum {
        kOpen = 1,
        kOpenNew,
        kRunAsAdmin,
        kOpenLocation,
        kRemove,
        kAdd,
    };
    // Windows' own menu for the item, with the folder's commands around it:
    // switching to the open app on top, adding and removing apps below.
    // Without it (web links, missing apps), a short menu of the mod's own.
    constexpr UINT kShellFirst = 0x100;
    constexpr UINT kShellLast = 0x7FFF;
    HMENU menu = CreatePopupMenu();
    IContextMenu* shellMenu = GetShellMenu(item, g_popup.hwnd);
    bool hasShellItems = false;
    if (open) {
        AppendMenuW(menu, MF_STRING, kOpen, L"Switch to");
        AppendMenuW(menu, MF_STRING, kOpenNew, L"Open new window");
        SetMenuDefaultItem(menu, kOpen, FALSE);
    }
    if (shellMenu) {
        if (open) {
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        }
        UINT flags = CMF_NORMAL | CMF_EXPLORE;
        if (GetKeyState(VK_SHIFT) & 0x8000) {
            flags |= CMF_EXTENDEDVERBS;
        }
        HRESULT hr = shellMenu->QueryContextMenu(
            menu, GetMenuItemCount(menu), kShellFirst, kShellLast, flags);
        hasShellItems = SUCCEEDED(hr) && HRESULT_CODE(hr) > 0;
        if (open) {
            // The app is open, so "Switch to" is what a click does.
            SetMenuDefaultItem(menu, kOpen, FALSE);
        }
    }
    if (!hasShellItems) {
        if (shellMenu) {
            shellMenu->Release();
            shellMenu = nullptr;
        }
        if (!open) {
            AppendMenuW(menu, MF_STRING, kOpen, L"Open");
            SetMenuDefaultItem(menu, kOpen, FALSE);
        }
        if (!item.isUrl) {
            AppendMenuW(menu, MF_STRING, kRunAsAdmin, L"Run as administrator");
        }
        bool hasLocation = item.pidl && !item.isUrl &&
                           PathFileExistsW(item.target.c_str());
        if (hasLocation) {
            AppendMenuW(menu, MF_STRING, kOpenLocation, L"Open file location");
        }
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    if (!item.diskPath.empty()) {
        AppendMenuW(menu, MF_STRING, kRemove, L"Remove from folder");
    }
    AppendMenuW(menu, MF_STRING, kAdd, L"Add apps...");

    int command;
    {
        // A reload or exit waits until the menu is closed, so the folder
        // and the item stay valid.
        ModalScope modal;
        if (shellMenu) {
            shellMenu->QueryInterface(IID_PPV_ARGS(&g_shellMenu3));
            if (!g_shellMenu3) {
                shellMenu->QueryInterface(IID_PPV_ARGS(&g_shellMenu2));
            }
        }
        command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                 screenPt.x, screenPt.y, 0, g_popup.hwnd,
                                 nullptr);
        if (g_shellMenu3) {
            g_shellMenu3->Release();
            g_shellMenu3 = nullptr;
        }
        if (g_shellMenu2) {
            g_shellMenu2->Release();
            g_shellMenu2 = nullptr;
        }

        if (shellMenu && command >= static_cast<int>(kShellFirst) &&
            !g_exitRequested) {
            // One of Windows' commands. Close the folder first: most of them
            // open a window or a dialog, which would close it anyway.
            HWND owner = g_controlWindow;
            ClosePopup();
            CMINVOKECOMMANDINFOEX info = {sizeof(info)};
            info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE |
                         CMIC_MASK_FLAG_LOG_USAGE;
            if (GetKeyState(VK_CONTROL) & 0x8000) {
                info.fMask |= CMIC_MASK_CONTROL_DOWN;
            }
            if (GetKeyState(VK_SHIFT) & 0x8000) {
                info.fMask |= CMIC_MASK_SHIFT_DOWN;
            }
            info.hwnd = owner;
            info.lpVerb = MAKEINTRESOURCEA(command - kShellFirst);
            info.lpVerbW = MAKEINTRESOURCEW(command - kShellFirst);
            info.nShow = SW_SHOWNORMAL;
            info.ptInvoke = screenPt;
            HRESULT hr = shellMenu->InvokeCommand(
                reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
            if (FAILED(hr) && hr != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
                Wh_Log(L"Menu command %d failed, error 0x%08X",
                       command - static_cast<int>(kShellFirst),
                       static_cast<unsigned>(hr));
            }
        }
    }
    if (shellMenu) {
        shellMenu->Release();
    }
    DestroyMenu(menu);
    if (g_exitRequested || command >= static_cast<int>(kShellFirst)) {
        return;
    }

    if (command == kRemove) {
        RemoveFromFolder(folderIndex, index);
        return;
    }
    if (command == kAdd) {
        AddAppsToFolder(folderIndex);
        return;
    }

    // The folder may have closed (or started closing) while the menu was
    // open.
    if (!g_popup.hwnd || g_popup.closing) {
        if (command == kOpen && open && IsWindow(open)) {
            SwitchToWindow(open);
        } else if (command == kOpen || command == kOpenNew ||
                   command == kRunAsAdmin) {
            LaunchItem(item, command == kRunAsAdmin);
        } else if (command == kOpenLocation) {
            SHOpenFolderAndSelectItems(item.pidl, 0, nullptr, 0);
        }
        return;
    }

    switch (command) {
        case kOpen:
            ActivateItem(index, false);
            break;
        case kOpenNew:
            ActivateItem(index, false, true);
            break;
        case kRunAsAdmin:
            ActivateItem(index, true);
            break;
        case kOpenLocation: {
            PIDLIST_ABSOLUTE pidl = ILClone(item.pidl);
            ClosePopup();
            if (pidl) {
                SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
                ILFree(pidl);
            }
            break;
        }
    }
}

// Scrolls so the slot's row is in view.
void EnsureSlotVisible(int slot) {
    if (slot < 0) {
        return;
    }
    const Layout& l = g_popup.layout;
    int row = slot / std::max(l.cols, 1);
    if (row < g_popup.scrollRow) {
        g_popup.scrollRow = row;
    } else if (row >= g_popup.scrollRow + l.viewRows) {
        g_popup.scrollRow = row - l.viewRows + 1;
    }
    g_popup.scrollRow = std::clamp(g_popup.scrollRow, 0, MaxScrollRow());
}

void ScrollRows(int delta) {
    int row = std::clamp(g_popup.scrollRow + delta, 0, MaxScrollRow());
    if (row == g_popup.scrollRow) {
        return;
    }
    g_popup.scrollRow = row;
    // What's under the mouse changed.
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(g_popup.hwnd, &pt);
    g_popup.hover = PopupHitTest(pt.x, pt.y);
    g_popup.pressed = kHitNone;
    InvalidatePopup();
}

void MoveKeySelection(int dx, int dy) {
    int count = static_cast<int>(g_popup.visible.size());
    if (count == 0) {
        return;
    }
    int cols = g_popup.layout.cols;
    int sel = g_popup.keySel;
    if (sel < 0) {
        sel = g_popup.hover >= 0 ? g_popup.hover : 0;
    } else {
        sel += dx + dy * cols;
    }
    g_popup.keySel = std::clamp(sel, 0, count - 1);
    g_popup.hover = kHitNone;
    EnsureSlotVisible(g_popup.keySel);
    InvalidatePopup();
}

// Windhawk's own app. The mod runs inside Windhawk's engine DLL, which lives
// a few folders below windhawk.exe.
std::wstring FindWindhawkExe() {
    WCHAR path[MAX_PATH];
    HMODULE engine = GetModuleHandleW(L"windhawk.dll");
    if (engine && GetModuleFileNameW(engine, path, MAX_PATH)) {
        for (int i = 0; i < 5 && PathRemoveFileSpecW(path); i++) {
            WCHAR candidate[MAX_PATH];
            if (PathCombineW(candidate, path, L"windhawk.exe") &&
                PathFileExistsW(candidate)) {
                return candidate;
            }
        }
    }
    std::wstring fallback = ExpandEnv(L"%ProgramFiles%\\Windhawk\\windhawk.exe");
    if (PathFileExistsW(fallback.c_str())) {
        return fallback;
    }
    return L"";
}

// The edit button: opens Windhawk, where the mod's settings are.
void OpenWindhawk() {
    std::wstring exe = FindWindhawkExe();
    ClosePopup();
    if (exe.empty()) {
        Wh_Log(L"Couldn't find windhawk.exe");
        MessageBeep(MB_ICONWARNING);
        return;
    }
    SHELLEXECUTEINFOW sei = {sizeof(sei)};
    sei.lpFile = exe.c_str();
    sei.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Couldn't open Windhawk, error %u", GetLastError());
    }
}

bool ShiftDown() {
    return (GetKeyState(VK_SHIFT) & 0x8000) != 0;
}

bool CtrlShiftDown() {
    return (GetKeyState(VK_CONTROL) & 0x8000) &&
           (GetKeyState(VK_SHIFT) & 0x8000);
}

void MarkClosedByUser() {
    if (PopupFolderValid()) {
        g_folders[g_popup.folder]->lastPopupClose = GetTickCount();
    }
}

LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                              LPARAM lParam) {
    LRESULT shellResult;
    if ((g_shellMenu3 || g_shellMenu2) &&
        HandleShellMenuMessage(msg, wParam, lParam, &shellResult)) {
        return shellResult;
    }

    switch (msg) {
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT && !g_popup.closing) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);
                bool text = PopupHitTest(pt.x, pt.y) == kHitSearch;
                SetCursor(LoadCursorW(nullptr, text ? IDC_IBEAM : IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_MOUSEMOVE: {
            if (g_popup.closing) {
                return 0;
            }
            if (!g_popup.trackingMouse) {
                TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                g_popup.trackingMouse = true;
            }
            int hit = PopupHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (hit != g_popup.hover) {
                g_popup.hover = hit;
                if (hit >= 0) {
                    g_popup.keySel = kHitNone;
                }
                InvalidatePopup();
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_popup.trackingMouse = false;
            if (!g_popup.closing &&
                (g_popup.hover != kHitNone || g_popup.pressed != kHitNone)) {
                g_popup.hover = kHitNone;
                g_popup.pressed = kHitNone;
                InvalidatePopup();
            }
            return 0;

        case WM_LBUTTONDOWN:
            if (g_popup.closing) {
                return 0;
            }
            g_popup.pressed =
                PopupHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            SetCapture(hwnd);
            InvalidatePopup();
            return 0;

        case WM_LBUTTONUP: {
            ReleaseCapture();
            if (g_popup.closing) {
                return 0;
            }
            int hit = PopupHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            int pressed = g_popup.pressed;
            g_popup.pressed = kHitNone;
            if (hit >= 0 && hit == pressed) {
                ActivateSlot(hit, CtrlShiftDown(), ShiftDown());
            } else if (hit == kHitEdit && pressed == kHitEdit) {
                OpenWindhawk();
            } else if (hit == kHitAdd && pressed == kHitAdd) {
                AddAppsToFolder(g_popup.folder);
            } else {
                g_popup.caretOn = true;
                InvalidatePopup();
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            if (g_popup.closing) {
                return 0;
            }
            int hit = PopupHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &pt);
            if (hit >= 0) {
                ShowItemMenu(g_popup.visible[hit], pt);
            } else if (hit == kHitNone) {
                ShowFolderMenu(pt);
            }
            return 0;
        }

        case WM_MBUTTONUP: {
            // Middle click: a new window, even if the app is open.
            if (g_popup.closing) {
                return 0;
            }
            int hit = PopupHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (hit >= 0) {
                ActivateSlot(hit, false, true);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            if (g_popup.closing) {
                return 0;
            }
            g_popup.wheelDelta += GET_WHEEL_DELTA_WPARAM(wParam);
            int rows = g_popup.wheelDelta / WHEEL_DELTA;
            if (rows != 0) {
                g_popup.wheelDelta -= rows * WHEEL_DELTA;
                ScrollRows(-rows);
            }
            return 0;
        }

        case WM_CHAR: {
            if (g_popup.closing || !g_settings.showSearch) {
                return 0;
            }
            wchar_t ch = static_cast<wchar_t>(wParam);
            std::wstring& q = g_popup.query;
            if (ch == L'\b') {
                if (!q.empty()) {
                    q.pop_back();
                    if (!q.empty() && IS_HIGH_SURROGATE(q.back())) {
                        q.pop_back();
                    }
                }
            } else if (ch == 0x7F) {
                q.clear();  // Ctrl+Backspace.
            } else if (ch >= 0x20) {
                if (q.size() < 100) {
                    q.push_back(ch);
                }
            } else {
                return 0;  // Enter, Esc, Tab and other control keys.
            }
            RebuildVisible();
            g_popup.caretOn = true;
            InvalidatePopup();
            return 0;
        }

        case WM_KEYDOWN:
            if (g_popup.closing) {
                return 0;
            }
            switch (wParam) {
                case VK_ESCAPE:
                    if (!g_popup.query.empty()) {
                        g_popup.query.clear();
                        RebuildVisible();
                        g_popup.caretOn = true;
                        InvalidatePopup();
                    } else {
                        ClosePopup();
                    }
                    return 0;
                case VK_LEFT:
                    MoveKeySelection(-1, 0);
                    return 0;
                case VK_RIGHT:
                    MoveKeySelection(1, 0);
                    return 0;
                case VK_UP:
                    MoveKeySelection(0, -1);
                    return 0;
                case VK_DOWN:
                    MoveKeySelection(0, 1);
                    return 0;
                case VK_PRIOR:
                    MoveKeySelection(0, -g_popup.layout.viewRows);
                    return 0;
                case VK_NEXT:
                    MoveKeySelection(0, g_popup.layout.viewRows);
                    return 0;
                case VK_HOME:
                case VK_END:
                    if (!g_popup.visible.empty()) {
                        g_popup.keySel =
                            wParam == VK_HOME
                                ? 0
                                : static_cast<int>(g_popup.visible.size()) - 1;
                        MoveKeySelection(0, 0);
                    }
                    return 0;
                case VK_RETURN: {
                    int sel = g_popup.keySel >= 0  ? g_popup.keySel
                              : g_popup.hover >= 0 ? g_popup.hover
                              : g_popup.visible.size() == 1 ? 0
                                                            : kHitNone;
                    ActivateSlot(sel, CtrlShiftDown(), ShiftDown());
                    return 0;
                }
            }
            break;

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && !g_popup.closing) {
                MarkClosedByUser();
                if (g_settings.animation == Animation::None) {
                    PostMessageW(hwnd, WM_CLOSE, 0, 0);
                } else {
                    ClosePopup();
                }
            }
            return 0;

        case WM_TIMER:
            if (wParam == kAnimTimerId) {
                StepAnimation();
            } else if (wParam == kCaretTimerId) {
                if (!g_popup.closing) {
                    g_popup.caretOn = !g_popup.caretOn;
                    InvalidatePopup();
                }
            } else if (wParam == kOutsideClickTimerId) {
                // Backup for when Windows doesn't let the popup take focus:
                // close on a click anywhere else.
                if (!g_popup.closing && GetForegroundWindow() != hwnd &&
                    ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
                     (GetAsyncKeyState(VK_RBUTTON) & 0x8000))) {
                    POINT pt;
                    GetCursorPos(&pt);
                    RECT rc;
                    GetWindowRect(hwnd, &rc);
                    if (!PtInRect(&rc, pt)) {
                        MarkClosedByUser();
                        ClosePopup();
                    }
                }
            }
            return 0;

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            KillTimer(hwnd, kAnimTimerId);
            KillTimer(hwnd, kCaretTimerId);
            KillTimer(hwnd, kOutsideClickTimerId);
            if (g_popup.hwnd == hwnd) {
                g_popup = PopupState();
                g_keepTaskbarMonitor = nullptr;
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool IsTaskbarWindow(HWND hwnd) {
    WCHAR className[64];
    return hwnd && GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0);
}

// Where the folder opens from: the mouse, if it's on a taskbar (a click on
// the folder's button), else the middle of the taskbar on the mouse's
// monitor (opened with the keyboard, like Win+number).
POINT FindAnchor() {
    POINT cursor;
    GetCursorPos(&cursor);
    std::vector<HWND> taskbars;
    if (HWND main = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        taskbars.push_back(main);
    }
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary,
                                      L"Shell_SecondaryTrayWnd", nullptr))) {
        taskbars.push_back(secondary);
    }
    for (HWND taskbar : taskbars) {
        RECT rc;
        if (GetWindowRect(taskbar, &rc) && PtInRect(&rc, cursor)) {
            return cursor;
        }
    }
    HWND under = GetAncestor(WindowFromPoint(cursor), GA_ROOT);
    if (IsTaskbarWindow(under)) {
        return cursor;
    }
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    HWND best = nullptr;
    for (HWND taskbar : taskbars) {
        if (MonitorFromWindow(taskbar, MONITOR_DEFAULTTONULL) == monitor) {
            best = taskbar;
            break;
        }
    }
    if (!best && !taskbars.empty()) {
        best = taskbars[0];
    }
    RECT rc;
    if (!best || !GetWindowRect(best, &rc)) {
        return cursor;
    }
    return {rc.left + (rc.right - rc.left) / 2,
            rc.top + (rc.bottom - rc.top) / 2};
}

// reopen: opening again after a reload the folder asked for (apps added or
// removed), at the same place and without checking the disk again.
void ShowPopup(int index, bool reopen = false) {
    if (index < 0 || index >= static_cast<int>(g_folders.size())) {
        return;
    }
    Folder& folder = *g_folders[index];

    DWORD now = GetTickCount();
    if (now - folder.lastShowRequest < kDoubleRequestGuardMs) {
        return;
    }
    folder.lastShowRequest = now;

    if (g_popup.hwnd) {
        if (g_popup.folder == index) {
            // Clicked the open folder's button: close it.
            ClosePopup();
            return;
        }
        // Another folder: close the open one at once, and make sure it's
        // gone from the screen before taking the glass picture.
        ClosePopup(false);
        DwmFlush();
    }
    if (now - folder.lastPopupClose < kReopenGuardMs) {
        // This click closed the folder; don't open it again right away.
        return;
    }

    POINT anchor = reopen && g_reopenHasAnchor ? g_reopenAnchor : FindAnchor();
    g_reopenHasAnchor = false;

    // Apps added to or removed from the folder on disk since it was read:
    // read everything again, then open.
    if (!reopen) {
        DWORD signature = 0;
        ListDiskEntries(folder.diskDir, &signature);
        if (signature != folder.diskSignature) {
            Wh_Log(L"%s changed, reloading", folder.diskDir.c_str());
            RequestReopen(folder.number, &anchor);
            return;
        }
    }

    HMONITOR monitor = MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    float scale = dpiX / 96.0f;

    RECT work = mi.rcWork;
    RECT mon = mi.rcMonitor;

    // Find which edge the taskbar is on.
    UINT edge = ABE_BOTTOM;
    if (work.bottom < mon.bottom) {
        edge = ABE_BOTTOM;
    } else if (work.top > mon.top) {
        edge = ABE_TOP;
    } else if (work.left > mon.left) {
        edge = ABE_LEFT;
    } else if (work.right < mon.right) {
        edge = ABE_RIGHT;
    } else {
        // Auto-hide taskbar: ask it where it is and keep clear of it.
        APPBARDATA abd = {sizeof(abd)};
        if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
            edge = abd.uEdge;
            switch (edge) {
                case ABE_BOTTOM:
                    work.bottom = std::min(work.bottom, abd.rc.top);
                    break;
                case ABE_TOP:
                    work.top = std::max(work.top, abd.rc.bottom);
                    break;
                case ABE_LEFT:
                    work.left = std::max(work.left, abd.rc.right);
                    break;
                case ABE_RIGHT:
                    work.right = std::min(work.right, abd.rc.left);
                    break;
            }
        }
    }

    // Use more columns if the folder would be taller than the screen, and
    // scroll what still doesn't fit.
    int columns = g_settings.columns;
    int workH = work.bottom - work.top;
    int workW = work.right - work.left;
    Layout layout = ComputeLayout(folder, scale, columns, 0);
    while (layout.panelH > workH * 85 / 100 && columns < 12 &&
           layout.panelW < workW * 85 / 100) {
        layout = ComputeLayout(folder, scale, ++columns, 0);
    }
    if (layout.panelH > workH * 85 / 100) {
        layout = ComputeLayout(folder, scale, columns, workH * 85 / 100);
    }

    int m = layout.shadow;
    int gap = static_cast<int>(std::lround(8 * scale));
    int x = 0, y = 0;
    switch (edge) {
        case ABE_TOP:
            x = anchor.x - layout.width / 2;
            y = work.top + gap - m;
            break;
        case ABE_LEFT:
            x = work.left + gap - m;
            y = anchor.y - layout.height / 2;
            break;
        case ABE_RIGHT:
            x = work.right - gap - (layout.width - m);
            y = anchor.y - layout.height / 2;
            break;
        default:
            x = anchor.x - layout.width / 2;
            y = work.bottom - gap - (layout.height - m);
            break;
    }
    int minX = work.left + gap - m;
    int maxX = work.right - gap - (layout.width - m);
    int minY = work.top + gap - m;
    int maxY = work.bottom - gap - (layout.height - m);
    x = maxX >= minX ? std::clamp(x, minX, maxX) : minX;
    y = maxY >= minY ? std::clamp(y, minY, maxY) : minY;

    // The folder grows out of the panel's edge nearest the taskbar, in line
    // with the button that was clicked.
    int pivotX = std::clamp(static_cast<int>(anchor.x - x), m, layout.width - m);
    int pivotY = std::clamp(static_cast<int>(anchor.y - y), m, layout.height - m);
    POINT pivot;
    switch (edge) {
        case ABE_TOP:
            pivot = {pivotX, m};
            break;
        case ABE_LEFT:
            pivot = {m, pivotY};
            break;
        case ABE_RIGHT:
            pivot = {layout.width - m, pivotY};
            break;
        default:
            pivot = {pivotX, layout.height - m};
            break;
    }

    std::unique_ptr<Gdiplus::Bitmap> backdrop;
    if (g_settings.glass) {
        RECT panelRect = {x + m, y + m, x + m + layout.panelW,
                          y + m + layout.panelH};
        backdrop = CaptureBlurredBackdrop(panelRect, scale);
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPopupClass,
        folder.name.c_str(), WS_POPUP, x, y, layout.width, layout.height,
        nullptr, nullptr, g_module, nullptr);
    if (!hwnd) {
        Wh_Log(L"Couldn't create the folder popup, error %u", GetLastError());
        return;
    }

    g_popup = PopupState();
    g_popup.hwnd = hwnd;
    g_popup.folder = index;
    g_popup.light = IsLightTheme();
    g_popup.pos = {x, y};
    g_popup.anchor = anchor;
    g_keepTaskbarMonitor = monitor;
    g_popup.layout = layout;
    if (g_settings.showRunning || g_settings.switchToRunning) {
        g_popup.running = FindOpenWindows(folder);
    }
    g_popup.pivot = pivot;
    g_popup.backdrop = std::move(backdrop);
    g_popup.progress = g_settings.animation == Animation::None ? 1.0 : 0.0;
    RebuildVisible();

    RenderPopup();
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
    g_popup.animStartMs = NowMs();
    if (g_settings.animation != Animation::None) {
        SetTimer(hwnd, kAnimTimerId, 10, nullptr);
    }
    UINT blink = GetCaretBlinkTime();
    if (g_settings.showSearch && blink != INFINITE && blink > 0) {
        SetTimer(hwnd, kCaretTimerId, blink, nullptr);
    }
    SetTimer(hwnd, kOutsideClickTimerId, 80, nullptr);
}

// ---------------------------------------------------------------------------
// Folder buttons on the taskbar
// ---------------------------------------------------------------------------

int FolderIndexOf(HWND hwnd) {
    return static_cast<int>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
}

// The hover preview: the folder's tile in the chosen style, at its real
// shape (wide for the wide style), with the folder's name under it.
void SendIconicThumbnail(HWND hwnd, int maxW, int maxH) {
    int index = FolderIndexOf(hwnd);
    if (index < 0 || index >= static_cast<int>(g_folders.size()) ||
        maxW <= 0 || maxH <= 0) {
        return;
    }
    const Folder& folder = *g_folders[index];
    bool light = IsLightTheme();

    int w = maxW;
    int h = maxH;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) {
            DeleteObject(dib);
        }
        return;
    }
    memset(bits, 0, static_cast<size_t>(w) * h * 4);
    {
        Gdiplus::Bitmap canvas(w, h, w * 4, PixelFormat32bppPARGB,
                               static_cast<BYTE*>(bits));
        Gdiplus::Graphics g(&canvas);
        SetQuality(g);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        float labelH = h * 0.2f;
        float margin = h * 0.06f;
        float areaH = h - labelH - 2 * margin;
        float areaW = w - 2 * margin;
        float tileW, tileH;
        if (g_settings.buttonStyle == ButtonStyle::Wide) {
            tileH = std::min(areaH, areaW / WideTileWidth(1.0f));
            tileW = WideTileWidth(tileH);
        } else {
            tileH = tileW = std::min(areaH, areaW);
        }
        float tx = (w - tileW) / 2;
        float ty = margin + (areaH - tileH) / 2;
        if (g_settings.buttonStyle == ButtonStyle::Wide) {
            DrawWideTile(g, folder, tx, ty, tileH, light);
        } else {
            DrawTile(g, folder, tx, ty, tileW, light);
        }

        auto family = MakeFontFamily(L"Segoe UI Semibold");
        Gdiplus::Font font(family.get(), std::max(9.0f, labelH * 0.62f),
                           Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::StringFormat format;
        format.SetAlignment(Gdiplus::StringAlignmentCenter);
        format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        Gdiplus::SolidBrush brush(light ? Gdiplus::Color(255, 26, 26, 26)
                                        : Gdiplus::Color(255, 245, 245, 245));
        g.DrawString(folder.name.c_str(), -1, &font,
                     Gdiplus::RectF(margin, ty + tileH + margin * 0.5f,
                                    w - 2 * margin, labelH),
                     &format, &brush);
    }
    DwmSetIconicThumbnail(hwnd, dib, 0);
    DeleteObject(dib);
}

void RequestReload() {
    if (!g_reloadPending) {
        g_reloadPending = true;
        PostControl(WM_APP_RELOAD);
    }
}

LRESULT CALLBACK ButtonWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                               LPARAM lParam) {
    if (g_taskbarCreatedMsg && msg == g_taskbarCreatedMsg) {
        // Explorer's taskbar came back: show the button again.
        ShowWindow(hwnd, SW_HIDE);
        ShowButtonMinimized(hwnd);
        return 0;
    }

    switch (msg) {
        case WM_QUERYOPEN:
            // The taskbar button was clicked. Stay minimized and open the
            // folder once Windows is done with the click.
            PostMessageW(hwnd, WM_APP_SHOW_POPUP, 0, 0);
            return FALSE;

        case WM_SYSCOMMAND:
            switch (wParam & 0xFFF0) {
                case SC_RESTORE:
                case SC_MAXIMIZE:
                    PostMessageW(hwnd, WM_APP_SHOW_POPUP, 0, 0);
                    return 0;
                case SC_CLOSE:
                    return 0;
            }
            break;

        case WM_SIZE:
            // Ignore the sizes Windows sends while the window is created.
            if (IsWindowVisible(hwnd) &&
                (wParam == SIZE_RESTORED || wParam == SIZE_MAXIMIZED)) {
                // Got opened some other way: go back to being a button.
                PostMessageW(hwnd, WM_APP_REMINIMIZE, 0, 0);
                PostMessageW(hwnd, WM_APP_SHOW_POPUP, 0, 0);
            }
            break;

        case WM_CLOSE:
            // "Close window" from the taskbar menu: folders stay until the
            // mod's settings remove them.
            return 0;

        case WM_APP_SHOW_POPUP:
            ShowPopup(FolderIndexOf(hwnd));
            return 0;

        case WM_APP_REMINIMIZE:
            ShowWindow(hwnd, SW_SHOWMINNOACTIVE);
            return 0;

        case WM_DWMSENDICONICTHUMBNAIL:
            SendIconicThumbnail(hwnd, HIWORD(lParam), LOWORD(lParam));
            return 0;

        case WM_SETTINGCHANGE:
            if (lParam && g_settings.theme == Theme::Auto &&
                wcscmp(reinterpret_cast<LPCWSTR>(lParam),
                       L"ImmersiveColorSet") == 0) {
                RequestReload();
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void LoadSettings() {
    g_settings.columns = std::clamp(Wh_GetIntSetting(L"columns"), 1, 12);
    int iconSize = Wh_GetIntSetting(L"iconSize");
    g_settings.iconSize = std::clamp(iconSize ? iconSize : 48, 24, 128);
    std::wstring theme = ReadStringSetting(L"theme");
    g_settings.theme = theme == L"dark"    ? Theme::Dark
                       : theme == L"light" ? Theme::Light
                                           : Theme::Auto;
    g_settings.pinned = ReadStringSetting(L"buttonMode") != L"window";
    g_settings.buttonStyle = ReadStringSetting(L"buttonStyle") == L"square"
                                 ? ButtonStyle::Square
                                 : ButtonStyle::Wide;
    g_settings.glass = ReadStringSetting(L"background") != L"solid";
    std::wstring animation = ReadStringSetting(L"animation");
    g_settings.animation = animation == L"fade"   ? Animation::Fade
                           : animation == L"none" ? Animation::None
                                                  : Animation::Zoom;
    g_settings.showSearch = Wh_GetIntSetting(L"showSearch") != 0;
    g_settings.closeAfterLaunch = Wh_GetIntSetting(L"closeAfterLaunch") != 0;
    g_settings.showRunning = Wh_GetIntSetting(L"showRunning") != 0;
    g_settings.wideButtons = g_settings.buttonStyle == ButtonStyle::Wide;
    g_settings.switchToRunning = Wh_GetIntSetting(L"switchToRunning") != 0;
}

std::unique_ptr<Item> MakeItem(const std::wstring& line) {
    auto item = std::make_unique<Item>();
    std::wstring target = line;
    size_t bar = line.find(L'|');
    if (bar != std::wstring::npos) {
        item->label = Trim(line.substr(0, bar));
        target = line.substr(bar + 1);
    }
    item->target = ResolveTarget(target);
    if (item->target.empty()) {
        return nullptr;
    }
    item->isUrl = IsUrl(item->target);

    if (!item->isUrl) {
        SFGAOF attributes = 0;
        if (FAILED(SHParseDisplayName(item->target.c_str(), nullptr,
                                      &item->pidl, 0, &attributes))) {
            item->pidl = nullptr;
            item->missing = true;
            Wh_Log(L"Couldn't find %s", item->target.c_str());
        }
    }

    if (item->label.empty()) {
        if (item->pidl) {
            PWSTR name = nullptr;
            if (SUCCEEDED(SHGetNameFromIDList(item->pidl, SIGDN_NORMALDISPLAY,
                                              &name)) &&
                name) {
                item->label = name;
                CoTaskMemFree(name);
            }
        }
        if (item->label.empty()) {
            item->label = item->isUrl ? item->target
                                      : PathFindFileNameW(item->target.c_str());
        }
        // "chrome.exe" -> "chrome" when file name extensions are shown.
        size_t len = item->label.size();
        if (len > 4 &&
            _wcsicmp(item->label.c_str() + len - 4, L".exe") == 0) {
            item->label.resize(len - 4);
        }
        if (item->isUrl) {
            std::wstring host = item->label;
            size_t scheme = host.find(L"://");
            if (scheme != std::wstring::npos) {
                host = host.substr(scheme + 3);
            }
            if (StartsWithNoCase(host, L"www.")) {
                host = host.substr(4);
            }
            size_t slash = host.find(L'/');
            if (slash != std::wstring::npos) {
                host.resize(slash);
            }
            item->label = host;
        }
    }

    FindItemIdentity(*item);
    LoadItemIcon(*item);
    return item;
}


std::wstring MakeFileUri(const std::wstring& path) {
    std::wstring uri = L"file:///";
    for (wchar_t c : path) {
        switch (c) {
            case L'\\':
                uri += L'/';
                break;
            case L' ':
                uri += L"%20";
                break;
            case L'#':
                uri += L"%23";
                break;
            case L'%':
                uri += L"%25";
                break;
            default:
                uri += c;
                break;
        }
    }
    return uri;
}

// Draws each folder's wide tile into a PNG for the Windows 11 taskbar, and
// tells the taskbar.
void UpdateWideTiles(const std::wstring& iconDir, bool light) {
    std::map<int, std::wstring> uris;
    std::map<int, int> counts;
    std::vector<std::wstring> keep;
    if (g_settings.wideButtons) {
        // Drawn big, so it stays sharp on high-DPI screens.
        constexpr int kHeight = 120;
        int width = static_cast<int>(
            std::ceil(WideTileWidth(static_cast<float>(kHeight))));
        for (const auto& folder : g_folders) {
            std::vector<BYTE> png;
            {
                Gdiplus::Bitmap bitmap(width, kHeight, PixelFormat32bppARGB);
                {
                    Gdiplus::Graphics g(&bitmap);
                    g.Clear(Gdiplus::Color(0, 0, 0, 0));
                    // The taskbar draws the background, in its own colors.
                    DrawWideTile(g, *folder, 0, 0, static_cast<float>(kHeight),
                                 light, false);
                }
                if (!EncodePng(bitmap, png)) {
                    continue;
                }
            }
            WCHAR fileName[64];
            swprintf_s(fileName, L"wide-%d-%08X.png", folder->number,
                       static_cast<unsigned>(HashBytes(png)));
            std::wstring path = iconDir + L"\\" + fileName;
            if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES ||
                WriteFileBytes(path, png)) {
                uris[folder->number] = MakeFileUri(path);
                counts[folder->number] =
                    static_cast<int>(folder->items.size());
                keep.push_back(path);
            }
        }
    }

    // Old pictures.
    WIN32_FIND_DATAW fd;
    std::wstring pattern = iconDir + L"\\wide-*.png";
    HANDLE find = FindFirstFileW(pattern.c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            std::wstring path = iconDir + L"\\" + fd.cFileName;
            if (std::none_of(keep.begin(), keep.end(),
                             [&](const std::wstring& k) {
                                 return _wcsicmp(k.c_str(), path.c_str()) == 0;
                             })) {
                DeleteFileW(path.c_str());
            }
        } while (FindNextFileW(find, &fd));
        FindClose(find);
    }

    {
        std::lock_guard<std::mutex> lock(g_wideTilesMutex);
        g_wideTileUris = std::move(uris);
        g_wideTileItemCounts = std::move(counts);
    }
    RefreshTaskbarTiles();
}

void DestroyFolders() {
    ClosePopup(false);
    for (auto& folder : g_folders) {
        if (folder->button) {
            ClearWindowIdentity(folder->button);
            DestroyWindow(folder->button);
            folder->button = nullptr;
        }
        if (folder->bigIcon) {
            DestroyIcon(folder->bigIcon);
        }
        if (folder->smallIcon) {
            DestroyIcon(folder->smallIcon);
        }
    }
    g_folders.clear();
}

void BuildFolders() {
    LoadSettings();
    bool light = IsLightTheme();
    std::wstring iconDir = IconDirectory();

    for (int i = 0; i < kMaxFolders; i++) {
        std::wstring name = Trim(ReadStringSetting(L"folders[%d].name", i));
        std::wstring firstItem =
            Trim(ReadStringSetting(L"folders[%d].items[%d]", i, 0));
        std::wstring diskPath =
            StripQuotes(Trim(ReadStringSetting(L"folders[%d].path", i)));
        if (name.empty() && firstItem.empty() && diskPath.empty()) {
            break;
        }

        auto folder = std::make_unique<Folder>();
        folder->number = i + 1;
        folder->name = name.empty() ? L"Folder " + std::to_wstring(i + 1) : name;
        folder->diskDir = diskPath.empty() ? DefaultDiskDir(folder->name)
                                           : ExpandEnv(diskPath);
        while (folder->diskDir.size() > 3 &&
               (folder->diskDir.back() == L'\\' ||
                folder->diskDir.back() == L'/')) {
            folder->diskDir.pop_back();
        }

        for (int j = 0; j < kMaxItemsPerFolder; j++) {
            std::wstring line =
                Trim(ReadStringSetting(L"folders[%d].items[%d]", i, j));
            if (line.empty()) {
                break;
            }
            if (auto item = MakeItem(line)) {
                folder->items.push_back(std::move(item));
            }
        }
        for (const std::wstring& path :
             ListDiskEntries(folder->diskDir, &folder->diskSignature)) {
            if (auto item = MakeItem(path)) {
                item->diskPath = path;
                folder->items.push_back(std::move(item));
            }
        }

        // The file name comes from the picture itself, so it changes
        // whenever the tile does (an app's icon included) and the taskbar
        // doesn't keep showing an old cached icon.
        std::vector<BYTE> ico;
        if (BuildTileIco(*folder, light, ico)) {
            WCHAR fileName[64];
            swprintf_s(fileName, L"folder-%d-%08X.ico", i + 1,
                       static_cast<unsigned>(HashBytes(ico)));
            std::wstring iconPath = iconDir + L"\\" + fileName;
            if (GetFileAttributesW(iconPath.c_str()) !=
                    INVALID_FILE_ATTRIBUTES ||
                WriteFileBytes(iconPath, ico)) {
                folder->iconPath = iconPath;
                Wh_Log(L"Folder %d: %s style, %d apps, tile %s", i + 1,
                       g_settings.buttonStyle == ButtonStyle::Wide
                           ? L"big and small"
                           : L"grid",
                       static_cast<int>(folder->items.size()), fileName);
            } else {
                Wh_Log(L"Couldn't write %s", iconPath.c_str());
            }
        } else {
            Wh_Log(L"Couldn't draw the tile of folder %d", i + 1);
        }

        UINT dpi = GetDpiForSystem();
        folder->bigIcon = RenderTileIcon(
            *folder, GetSystemMetricsForDpi(SM_CXICON, dpi), light);
        folder->smallIcon = RenderTileIcon(
            *folder, GetSystemMetricsForDpi(SM_CXSMICON, dpi), light);

        if (g_settings.pinned) {
            // No window: the user pins the folder's Start menu shortcut.
            g_folders.push_back(std::move(folder));
            continue;
        }

        HWND hwnd = CreateWindowExW(
            WS_EX_APPWINDOW, kButtonClass, folder->name.c_str(),
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, -32000,
            -32000, 100, 100, nullptr, nullptr, g_module, nullptr);
        if (!hwnd) {
            Wh_Log(L"Couldn't create the button for folder %d, error %u", i + 1,
                   GetLastError());
            continue;
        }
        folder->button = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          static_cast<LONG_PTR>(g_folders.size()));

        BOOL on = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &on,
                              sizeof(on));
        DwmSetWindowAttribute(hwnd, DWMWA_DISALLOW_PEEK, &on, sizeof(on));
        DwmSetWindowAttribute(hwnd, DWMWA_FORCE_ICONIC_REPRESENTATION, &on,
                              sizeof(on));
        DwmSetWindowAttribute(hwnd, DWMWA_HAS_ICONIC_BITMAP, &on, sizeof(on));

        SetWindowIdentity(hwnd, static_cast<int>(g_folders.size()), *folder);
        SendMessageW(hwnd, WM_SETICON, ICON_BIG,
                     reinterpret_cast<LPARAM>(folder->bigIcon));
        SendMessageW(hwnd, WM_SETICON, ICON_SMALL,
                     reinterpret_cast<LPARAM>(folder->smallIcon));

        g_folders.push_back(std::move(folder));
        ShowButtonMinimized(hwnd);
    }

    SyncStartMenuShortcuts(iconDir);
    std::vector<std::wstring> pinnedIcons;
    UpdatePinnedShortcuts(pinnedIcons);
    DeleteUnusedIcons(iconDir, pinnedIcons);
    UpdateWideTiles(iconDir, light);
    Wh_Log(L"Loaded %d folders", static_cast<int>(g_folders.size()));
}

// ---------------------------------------------------------------------------
// Listener window
// ---------------------------------------------------------------------------

void OpenFolderByNumber(int number, bool reopen) {
    for (size_t i = 0; i < g_folders.size(); i++) {
        if (g_folders[i]->number == number) {
            ShowPopup(static_cast<int>(i), reopen);
            return;
        }
    }
    Wh_Log(L"No folder number %d", number);
}

// A big icon on a wide folder button was clicked: open that app, or switch
// to it if it's open.
void LaunchFolderItem(int number, int index) {
    const Folder* folder = FindFolderByNumber(number);
    if (!folder || index < 0 ||
        index >= static_cast<int>(folder->items.size())) {
        return;
    }
    if (g_popup.hwnd) {
        ClosePopup();
    }
    const Item& item = *folder->items[index];
    if (g_settings.switchToRunning) {
        std::vector<HWND> open = FindOpenWindows(*folder);
        if (index < static_cast<int>(open.size()) && open[index]) {
            SwitchToWindow(open[index]);
            return;
        }
    }
    LaunchItem(item, false);
}

void ReloadNow() {
    g_reloadPending = false;
    DestroyFolders();
    BuildFolders();
    int number = g_openAfterReload;
    g_openAfterReload = 0;
    HWND control = g_controlWindow;
    if (number > 0 && control) {
        PostMessageW(control, WM_APP_OPEN_FOLDER, number, 1);
    }
}

void ExitNow() {
    DestroyFolders();
    PostQuitMessage(0);
}

LRESULT CALLBACK ListenerWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                 LPARAM lParam) {
    switch (msg) {
        case WM_APP_OPEN_FOLDER:
            if (g_modalDepth == 0) {
                OpenFolderByNumber(static_cast<int>(wParam), lParam == 1);
            }
            return 0;

        case WM_APP_RELOAD:
            if (g_modalDepth > 0) {
                g_deferredReload = true;
            } else {
                ReloadNow();
            }
            return 0;

        case WM_APP_REFRESH_TILES:
            RefreshTaskbarTiles();
            return 0;

        case WM_APP_LAUNCH_ITEM:
            if (g_modalDepth == 0) {
                LaunchFolderItem(static_cast<int>(wParam),
                                 static_cast<int>(lParam));
            }
            return 0;

        case WM_APP_EXIT:
            g_exitRequested = true;
            if (g_modalDepth > 0) {
                // Close the menu or dialog that's open; the exit follows
                // once it's gone.
                g_deferredExit = true;
                EndMenu();
                if (g_activeDialog) {
                    g_activeDialog->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
                }
            } else {
                ExitNow();
            }
            return 0;

        case WM_SETTINGCHANGE:
            if (lParam && g_settings.theme == Theme::Auto &&
                wcscmp(reinterpret_cast<LPCWSTR>(lParam),
                       L"ImmersiveColorSet") == 0) {
                RequestReload();
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// UI thread
// ---------------------------------------------------------------------------

DWORD WINAPI UiThread(LPVOID) {
    HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gdiplusInput;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr);

    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = ButtonWndProc;
    wc.hInstance = g_module;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kButtonClass;
    RegisterClassExW(&wc);

    WNDCLASSEXW lc = {sizeof(lc)};
    lc.lpfnWndProc = ListenerWndProc;
    lc.hInstance = g_module;
    lc.lpszClassName = kListenerClass;
    RegisterClassExW(&lc);

    // A hidden window that hears theme changes, reload and exit requests
    // and the "open this folder" message from the launch hook. It's never
    // shown.
    HWND listener = CreateWindowExW(WS_EX_TOOLWINDOW, kListenerClass, L"",
                                    WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                    g_module, nullptr);
    g_controlWindow = listener;

    WNDCLASSEXW pc = {sizeof(pc)};
    pc.lpfnWndProc = PopupWndProc;
    pc.hInstance = g_module;
    pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    pc.lpszClassName = kPopupClass;
    RegisterClassExW(&pc);

    // Create this thread's message queue before Wh_ModInit returns.
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_readyEvent);

    BuildFolders();
    g_listener = listener;

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        // Only if the listener window couldn't be created.
        if (!msg.hwnd) {
            if (msg.message == WM_APP_RELOAD) {
                ReloadNow();
                continue;
            }
            if (msg.message == WM_APP_EXIT) {
                ExitNow();
                continue;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_listener = nullptr;
    g_controlWindow = nullptr;
    DestroyFolders();
    if (listener) {
        DestroyWindow(listener);
    }
    UnregisterClassW(kListenerClass, g_module);
    UnregisterClassW(kPopupClass, g_module);
    UnregisterClassW(kButtonClass, g_module);
    Gdiplus::GdiplusShutdown(g_gdiplusToken);
    if (SUCCEEDED(coHr)) {
        CoUninitialize();
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Launch hook: a click on a pinned folder
// ---------------------------------------------------------------------------

using CreateProcessInternalW_t = BOOL(WINAPI*)(
    HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
    LPSECURITY_ATTRIBUTES lpProcessAttributes,
    LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles,
    DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
    LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
    PHANDLE hNewToken);
CreateProcessInternalW_t CreateProcessInternalW_Original;

// The folder number in a pinned folder's launch, or 0 for any other launch.
int FolderNumberFromLaunch(LPCWSTR appName, LPCWSTR commandLine) {
    for (LPCWSTR s : {commandLine, appName}) {
        if (!s) {
            continue;
        }
        LPCWSTR p = StrStrIW(s, kOpenMarker);
        if (!p) {
            continue;
        }
        bool isExplorer = StrStrIW(s, L"explorer") ||
                          (appName && StrStrIW(appName, L"explorer"));
        if (!isExplorer) {
            continue;
        }
        p += ARRAYSIZE(kOpenMarker) - 1;
        int number = 0;
        while (*p >= L'0' && *p <= L'9' && number < 1000) {
            number = number * 10 + (*p - L'0');
            p++;
        }
        if (number > 0) {
            return number;
        }
    }
    return 0;
}

BOOL WINAPI CreateProcessInternalW_Hook(
    HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
    LPSECURITY_ATTRIBUTES lpProcessAttributes,
    LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles,
    DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
    LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
    PHANDLE hNewToken) {
    HWND listener = g_listener;
    if (listener) {
        int number = FolderNumberFromLaunch(lpApplicationName, lpCommandLine);
        if (number > 0 && GetTickCount() - g_bigIconClickTick < 1000) {
            // The click was on a big icon of the wide button, which opened
            // its app; don't open the folder too.
            Wh_Log(L"Not opening folder %d after a big icon click", number);
            SetLastError(ERROR_CANCELLED);
            return FALSE;
        }
        if (number > 0 &&
            PostMessageW(listener, WM_APP_OPEN_FOLDER, number, 0)) {
            // Open the folder instead of File Explorer. Windows stays quiet
            // about a launch that was cancelled.
            Wh_Log(L"Opening folder %d", number);
            SetLastError(ERROR_CANCELLED);
            return FALSE;
        }
    }
    return CreateProcessInternalW_Original(
        hToken, lpApplicationName, lpCommandLine, lpProcessAttributes,
        lpThreadAttributes, bInheritHandles, dwCreationFlags, lpEnvironment,
        lpCurrentDirectory, lpStartupInfo, lpProcessInformation, hNewToken);
}

// ---------------------------------------------------------------------------
// Keeping an auto-hidden taskbar up while a folder is open
// ---------------------------------------------------------------------------
//
// With auto-hide on (or a mod like "Taskbar auto-hide when maximized"), the
// taskbar hides as soon as the folder takes the focus, which leaves the
// folder floating. Explorer hides the taskbar from a timer on the taskbar
// window; skip its ticks while a folder is open on that monitor.

constexpr UINT_PTR kTaskbarHideTimerId = 2;

using DispatchMessageW_t = decltype(&DispatchMessageW);
DispatchMessageW_t DispatchMessageW_Original;

LRESULT WINAPI DispatchMessageW_Hook(const MSG* msg) {
    if (msg && msg->message == WM_TIMER &&
        msg->wParam == kTaskbarHideTimerId) {
        HMONITOR keep = g_keepTaskbarMonitor;
        if (keep && IsTaskbarWindow(msg->hwnd) &&
            MonitorFromWindow(msg->hwnd, MONITOR_DEFAULTTONEAREST) == keep) {
            return 0;
        }
    }
    return DispatchMessageW_Original(msg);
}

// ---------------------------------------------------------------------------
// Wide folder buttons on the Windows 11 taskbar
// ---------------------------------------------------------------------------
//
// Windows draws every taskbar button with a small square icon. On Windows 11
// the taskbar is made with XAML, so the mod widens a pinned folder's button
// and puts the folder's wide tile over its icon. A button is a folder's when
// its app ID (which the button carries as its automation ID) is one of the
// mod's. Everything here runs on the taskbar's thread.

namespace wux = winrt::Windows::UI::Xaml;

constexpr wchar_t kTileImageName[] = L"WindhawkAppFolderTile";

std::atomic<bool> g_taskbarHooked{false};
std::atomic<bool> g_unloadingTiles{false};

// Buttons that got a wide tile, to put back when the mod is turned off.
std::mutex g_tiledButtonsMutex;
std::vector<winrt::weak_ref<wux::FrameworkElement>> g_tiledButtons;

wux::FrameworkElement FindChildByName(wux::FrameworkElement const& element,
                                      PCWSTR name) {
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = wux::Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<wux::FrameworkElement>();
        if (child && child.Name() == name) {
            return child;
        }
    }
    return nullptr;
}

int ButtonFolderNumber(wux::FrameworkElement const& button) {
    std::wstring id{
        wux::Automation::AutomationProperties::GetAutomationId(button)};
    size_t at = id.find(kAppIdPrefix);
    if (at == std::wstring::npos) {
        return 0;
    }
    return _wtoi(id.c_str() + at + wcslen(kAppIdPrefix));
}

// What the mod changed on a button, kept in its tile's Tag to undo it:
// "column width|column unit|panel width|picture URI".
struct TileTag {
    double columnWidth = 40;
    int columnUnit = static_cast<int>(wux::GridUnitType::Pixel);
    double panelWidth = std::numeric_limits<double>::quiet_NaN();
    std::wstring uri;
};

TileTag ReadTileTag(wux::FrameworkElement const& tile) {
    TileTag tag;
    auto text = winrt::unbox_value_or<winrt::hstring>(tile.Tag(), L"");
    std::wstring s{text};
    size_t a = s.find(L'|');
    size_t b = a == std::wstring::npos ? a : s.find(L'|', a + 1);
    size_t c = b == std::wstring::npos ? b : s.find(L'|', b + 1);
    if (c == std::wstring::npos) {
        return tag;
    }
    tag.columnWidth = _wtof(s.substr(0, a).c_str());
    tag.columnUnit = _wtoi(s.substr(a + 1, b - a - 1).c_str());
    std::wstring panel = s.substr(b + 1, c - b - 1);
    tag.panelWidth = panel == L"nan" ? std::numeric_limits<double>::quiet_NaN()
                                     : _wtof(panel.c_str());
    tag.uri = s.substr(c + 1);
    return tag;
}

void WriteTileTag(wux::FrameworkElement const& tile, const TileTag& tag) {
    std::wstring s = std::to_wstring(tag.columnWidth) + L"|" +
                     std::to_wstring(tag.columnUnit) + L"|" +
                     (std::isnan(tag.panelWidth)
                          ? std::wstring(L"nan")
                          : std::to_wstring(tag.panelWidth)) +
                     L"|" + tag.uri;
    tile.Tag(winrt::box_value(winrt::hstring(s)));
}

void RemoveTile(wux::Controls::Grid const& iconPanel,
                wux::Controls::Border const& tile) {
    TileTag tag = ReadTileTag(tile);
    auto columns = iconPanel.ColumnDefinitions();
    if (columns.Size() > 0) {
        columns.GetAt(0).Width(wux::GridLength{
            tag.columnWidth, static_cast<wux::GridUnitType>(tag.columnUnit)});
    }
    if (std::isnan(tag.panelWidth)) {
        iconPanel.ClearValue(wux::FrameworkElement::WidthProperty());
    } else {
        iconPanel.Width(tag.panelWidth);
    }
    if (auto icon = FindChildByName(iconPanel, L"Icon")) {
        icon.ClearValue(wux::UIElement::OpacityProperty());
    }
    uint32_t index;
    if (iconPanel.Children().IndexOf(tile, index)) {
        iconPanel.Children().RemoveAt(index);
    }
}

// The big icon under a point of the tile (0 or 1), or -1 for the small
// icons, which open the folder. x is in the tile, whose layout is the one
// DrawWideTile draws, scaled to the tile's height.
int BigIconAt(wux::FrameworkElement const& tile, double x) {
    double height = tile.ActualHeight();
    if (!(height > 0)) {
        return -1;
    }
    double r = x / height;  // In heights, like DrawWideTile's sizes.
    const double pad = 0.12, gap = 0.06, big = 1 - 2 * pad;
    if (r < pad + big + gap / 2) {
        return 0;
    }
    if (r < pad + 2 * big + gap * 1.5) {
        return 1;
    }
    return -1;
}

int g_pressedBigIcon = -1;

// A click on one of the two big icons opens that app, like a big folder on
// a phone; a click anywhere else opens the folder.
void AddTileClickHandlers(wux::Controls::Border const& tile,
                          wux::FrameworkElement const& button) {
    winrt::weak_ref<wux::FrameworkElement> weakButton =
        winrt::make_weak(button);

    tile.PointerPressed([weakButton](
                            winrt::Windows::Foundation::IInspectable const&
                                sender,
                            wux::Input::PointerRoutedEventArgs const& args) {
        auto element = sender.try_as<wux::FrameworkElement>();
        auto button = weakButton.get();
        if (!element || !button) {
            return;
        }
        auto point = args.GetCurrentPoint(element);
        if (!point.Properties().IsLeftButtonPressed()) {
            return;
        }
        int number = ButtonFolderNumber(button);
        int index = BigIconAt(element, point.Position().X);
        if (number <= 0 || index < 0) {
            return;
        }
        {
            std::lock_guard<std::mutex> lock(g_wideTilesMutex);
            auto it = g_wideTileItemCounts.find(number);
            if (it == g_wideTileItemCounts.end() || index >= it->second) {
                return;  // No app there: open the folder.
            }
        }
        // Handled: the taskbar button doesn't get the click.
        args.Handled(true);
        g_bigIconClickTick = GetTickCount();
        g_pressedBigIcon = index;
        element.CapturePointer(args.Pointer());
        element.Opacity(0.7);
    });

    tile.PointerReleased([weakButton](
                             winrt::Windows::Foundation::IInspectable const&
                                 sender,
                             wux::Input::PointerRoutedEventArgs const& args) {
        auto element = sender.try_as<wux::FrameworkElement>();
        if (!element || g_pressedBigIcon < 0) {
            return;
        }
        int pressed = g_pressedBigIcon;
        g_pressedBigIcon = -1;
        args.Handled(true);
        element.ReleasePointerCapture(args.Pointer());
        element.ClearValue(wux::UIElement::OpacityProperty());

        auto button = weakButton.get();
        if (!button) {
            return;
        }
        auto position = args.GetCurrentPoint(element).Position();
        bool inside = position.Y >= 0 && position.Y <= element.ActualHeight();
        if (!inside || BigIconAt(element, position.X) != pressed) {
            return;  // Moved away: cancelled.
        }
        int number = ButtonFolderNumber(button);
        HWND control = g_controlWindow;
        g_bigIconClickTick = GetTickCount();
        if (number > 0 && control) {
            PostMessageW(control, WM_APP_LAUNCH_ITEM, number, pressed);
        }
    });

    tile.PointerCaptureLost(
        [](winrt::Windows::Foundation::IInspectable const& sender,
           wux::Input::PointerRoutedEventArgs const&) {
            g_pressedBigIcon = -1;
            if (auto element = sender.try_as<wux::FrameworkElement>()) {
                element.ClearValue(wux::UIElement::OpacityProperty());
            }
        });
}

// A soft rounded background in the taskbar's own light or dark look.
winrt::Windows::UI::Color TileBackgroundColor(
    wux::FrameworkElement const& button) {
    bool light = button.ActualTheme() == wux::ElementTheme::Light;
    return light ? winrt::Windows::UI::Color{0x12, 0, 0, 0}
                 : winrt::Windows::UI::Color{0x1C, 0xFF, 0xFF, 0xFF};
}

// Gives the button its folder's wide tile, or takes it away if it isn't a
// folder (anymore), the option is off or the mod is being turned off.
void UpdateButtonTile(wux::FrameworkElement const& button) {
    auto iconPanel =
        FindChildByName(button, L"IconPanel").try_as<wux::Controls::Grid>();
    if (!iconPanel) {
        return;
    }
    auto tile = FindChildByName(iconPanel, kTileImageName)
                    .try_as<wux::Controls::Border>();

    std::wstring uri;
    if (!g_unloadingTiles) {
        int number = ButtonFolderNumber(button);
        if (number > 0) {
            std::lock_guard<std::mutex> lock(g_wideTilesMutex);
            auto it = g_wideTileUris.find(number);
            if (it != g_wideTileUris.end()) {
                uri = it->second;
            }
        }
    }
    if (uri.empty()) {
        if (tile) {
            RemoveTile(iconPanel, tile);
        }
        return;
    }

    auto icon = FindChildByName(iconPanel, L"Icon");
    double iconSize = icon ? icon.Width() : 0;
    if (!(iconSize > 0) && icon) {
        iconSize = icon.ActualWidth();
    }
    if (!(iconSize > 0)) {
        iconSize = 24;
    }
    double tileH = std::round(iconSize * 1.5);
    double tileW = std::round(WideTileWidth(static_cast<float>(tileH)));
    double columnW = tileW + 8;

    auto columns = iconPanel.ColumnDefinitions();
    if (!tile) {
        TileTag tag;
        if (columns.Size() > 0) {
            auto width = columns.GetAt(0).Width();
            tag.columnWidth = width.Value;
            tag.columnUnit = static_cast<int>(width.GridUnitType);
        }
        tag.panelWidth = iconPanel.Width();

        wux::Controls::Image image;
        image.IsHitTestVisible(false);
        image.Stretch(wux::Media::Stretch::Uniform);

        tile = wux::Controls::Border();
        tile.Name(kTileImageName);
        tile.HorizontalAlignment(wux::HorizontalAlignment::Center);
        tile.VerticalAlignment(wux::VerticalAlignment::Center);
        tile.Child(image);
        wux::Controls::Grid::SetColumn(tile, 0);
        WriteTileTag(tile, tag);
        AddTileClickHandlers(tile, button);
        iconPanel.Children().Append(tile);

        std::lock_guard<std::mutex> lock(g_tiledButtonsMutex);
        g_tiledButtons.push_back(winrt::make_weak(button));
    }

    auto image = tile.Child().try_as<wux::Controls::Image>();
    TileTag tag = ReadTileTag(tile);
    if (image && tag.uri != uri) {
        wux::Media::Imaging::BitmapImage bitmap;
        bitmap.UriSource(winrt::Windows::Foundation::Uri(uri));
        image.Source(bitmap);
        tag.uri = uri;
        WriteTileTag(tile, tag);
    }
    if (tile.Width() != tileW) {
        tile.Width(tileW);
        tile.Height(tileH);
        tile.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(
            std::round(tileH * 0.3)));
    }
    auto color = TileBackgroundColor(button);
    auto brush = tile.Background().try_as<wux::Media::SolidColorBrush>();
    if (!brush || brush.Color() != color) {
        tile.Background(wux::Media::SolidColorBrush(color));
    }
    if (columns.Size() > 0) {
        auto width = columns.GetAt(0).Width();
        if (width.Value != columnW ||
            width.GridUnitType != wux::GridUnitType::Pixel) {
            columns.GetAt(0).Width(
                wux::GridLength{columnW, wux::GridUnitType::Pixel});
        }
    }
    if (!std::isnan(tag.panelWidth) && iconPanel.Width() < columnW) {
        iconPanel.Width(columnW);
    }
    if (icon && icon.Opacity() != 0) {
        icon.Opacity(0);
    }
}

void UpdateTiledButtons() {
    std::vector<winrt::weak_ref<wux::FrameworkElement>> buttons;
    {
        std::lock_guard<std::mutex> lock(g_tiledButtonsMutex);
        buttons.swap(g_tiledButtons);
    }
    for (auto& weak : buttons) {
        if (auto button = weak.get()) {
            try {
                // Adds it to the list again if it keeps its tile.
                UpdateButtonTile(button);
            } catch (...) {
            }
        }
    }
}

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);
    if (g_unloadingTiles) {
        return;
    }
    try {
        // The button's IUnknown, as Taskbar Labels and other mods find it.
        void* unknownPtr = reinterpret_cast<void**>(pThis) + 3;
        winrt::Windows::Foundation::IUnknown unknown;
        winrt::copy_from_abi(unknown, unknownPtr);
        if (auto button = unknown.try_as<wux::FrameworkElement>()) {
            UpdateButtonTile(button);
        }
    } catch (...) {
    }
}

HWND FindTaskbarWindow() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hwnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

// Runs `proc` on the thread of `hwnd`, and waits for it.
bool RunFromWindowThread(HWND hwnd, void (*proc)()) {
    static const UINT runMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    DWORD threadId = GetWindowThreadProcessId(hwnd, nullptr);
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runMsg) {
                    reinterpret_cast<void (*)()>(cwp->lParam)();
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }
    SendMessageW(hwnd, runMsg, 0, reinterpret_cast<LPARAM>(proc));
    UnhookWindowsHookEx(hook);
    return true;
}

// After the folders or their tiles changed: update the buttons that have a
// tile, and have the taskbar redraw its buttons so new ones get theirs.
void RefreshTaskbarTiles() {
    if (!g_taskbarHooked) {
        return;
    }
    HWND taskbar = FindTaskbarWindow();
    if (!taskbar) {
        return;
    }
    RunFromWindowThread(taskbar, UpdateTiledButtons);
    if (HWND rebar = FindWindowExW(taskbar, nullptr, L"ReBarWindow32", nullptr)) {
        if (HWND taskSwitcher =
                FindWindowExW(rebar, nullptr, L"MSTaskSwWClass", nullptr)) {
            // The same refresh Taskbar Labels uses: the taskbar's buttons
            // update their look.
            PostMessageW(taskSwitcher, 0x452, 3, 0);
        }
    }
}

HMODULE GetTaskbarViewModule() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }
    return module;
}

bool HookTaskbarView(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"Couldn't hook the Windows 11 taskbar; buttons stay square");
        return false;
    }
    g_taskbarHooked = true;
    return true;
}

std::atomic<bool> g_taskbarViewHandled{false};

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName, HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module && !g_taskbarViewHandled && module == GetTaskbarViewModule() &&
        !g_taskbarViewHandled.exchange(true)) {
        Wh_Log(L"Taskbar view loaded");
        if (HookTaskbarView(module)) {
            Wh_ApplyHookOperations();
            PostControl(WM_APP_REFRESH_TILES);
        }
    }
    return module;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ButtonWndProc), &g_module);

    // Catch the launch a pinned folder's shortcut makes.
    if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
        void* target = reinterpret_cast<void*>(
            GetProcAddress(kernelBase, "CreateProcessInternalW"));
        if (!target ||
            !Wh_SetFunctionHook(
                target, reinterpret_cast<void*>(CreateProcessInternalW_Hook),
                reinterpret_cast<void**>(&CreateProcessInternalW_Original))) {
            Wh_Log(L"Couldn't hook CreateProcessInternalW");
        }
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(DispatchMessageW),
            reinterpret_cast<void*>(DispatchMessageW_Hook),
            reinterpret_cast<void**>(&DispatchMessageW_Original))) {
        Wh_Log(L"Couldn't hook DispatchMessageW");
    }

    // Wide folder buttons on Windows 11. The taskbar's module may load later.
    if (HMODULE taskbarView = GetTaskbarViewModule()) {
        g_taskbarViewHandled = true;
        HookTaskbarView(taskbarView);
    } else if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
        auto target = reinterpret_cast<LoadLibraryExW_t>(
            reinterpret_cast<void*>(GetProcAddress(kernelBase, "LoadLibraryExW")));
        if (target) {
            Wh_SetFunctionHook(reinterpret_cast<void*>(target),
                               reinterpret_cast<void*>(LoadLibraryExW_Hook),
                               reinterpret_cast<void**>(&LoadLibraryExW_Original));
        }
    }

    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, 10000);
    return TRUE;
}

void Wh_ModAfterInit() {
    // The hooks are on now: give the existing buttons their tiles.
    PostControl(WM_APP_REFRESH_TILES);
}

void Wh_ModBeforeUninit() {
    // Put the folder buttons back to normal while the mod's code is still
    // there.
    g_unloadingTiles = true;
    if (g_taskbarHooked) {
        if (HWND taskbar = FindTaskbarWindow()) {
            RunFromWindowThread(taskbar, UpdateTiledButtons);
        }
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_thread) {
        PostControl(WM_APP_EXIT);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    if (g_threadId) {
        PostControl(WM_APP_RELOAD);
    }
}
