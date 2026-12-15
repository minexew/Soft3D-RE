// Windows launcher for the SDL application: edits settings.ini beside the executable and
// starts seven_days.exe. Uses only Win32 so it adds no dependencies.
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <commctrl.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace {

enum ControlId {
    IdResolution = 101,
    IdMode,
    IdOrientation,
    IdIntegerScale,
    IdSmooth,
    IdVsync,
    IdAudio,
    IdShowFps,
    IdRender,
    IdKeepClassic,
    IdSpeed,
    IdPlay,
    IdSave,
    IdQuit,
};

struct Settings {
    int width = 0;
    int height = 0;
    bool fullscreen = false;
    bool exclusive = false;
    std::string orientation = "auto";
    bool integerScale = false;
    bool smooth = false;
    bool vsync = true;
    bool audio = true;
    bool showFps = false;
    std::string render = "screen";   // "original", "screen" or "WxH"
    bool keepClassic = false;
    int speed = 100;   // percent of the original 17 FPS
};

const int speedChoices[] = {100, 110, 120, 130, 150};

// 3D render resolutions offered besides "original" and "screen".
const std::pair<int, int> renderSizes[] = {
    {640, 480}, {960, 720}, {1280, 960}, {1600, 1200},
    {854, 480}, {1280, 720}, {1600, 900}, {1920, 1080}, {2560, 1440},
};

HWND mainWindow = nullptr;
HFONT uiFont = nullptr;
int dpi = 96;
std::vector<std::pair<int, int>> resolutions;   // index 0 = original scale-based size
std::wstring baseDirectory;

int Scale(int value)
{
    return MulDiv(value, dpi, 96);
}

std::wstring ExecutableDirectory()
{
    wchar_t buffer[MAX_PATH * 4];
    const DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
    std::wstring path(buffer, length);
    const std::size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? L"." : path.substr(0, slash);
}

std::filesystem::path SettingsPath()
{
    return std::filesystem::path(baseDirectory) / L"settings.ini";
}

std::string Trim(const std::string& text)
{
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool IsTrue(const std::string& value)
{
    return value == "1" || value == "true" || value == "yes" || value == "on";
}

Settings LoadSettings()
{
    Settings settings;
    std::ifstream file(SettingsPath());
    std::string line;
    while (std::getline(file, line)) {
        line = Trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';' || line[0] == '[') continue;
        const std::size_t equals = line.find('=');
        if (equals == std::string::npos) continue;
        const std::string key = Trim(line.substr(0, equals));
        const std::string value = Trim(line.substr(equals + 1));
        if (key == "width") settings.width = std::max(0, atoi(value.c_str()));
        else if (key == "height") settings.height = std::max(0, atoi(value.c_str()));
        else if (key == "fullscreen") settings.fullscreen = IsTrue(value);
        else if (key == "fullscreen_mode") settings.exclusive = value == "exclusive";
        else if (key == "orientation") settings.orientation = value;
        else if (key == "integer_scale") settings.integerScale = IsTrue(value);
        else if (key == "smooth") settings.smooth = IsTrue(value);
        else if (key == "vsync") settings.vsync = IsTrue(value);
        else if (key == "audio") settings.audio = IsTrue(value);
        else if (key == "show_fps") settings.showFps = IsTrue(value);
        else if (key == "render_resolution") settings.render = value;
        else if (key == "keep_4_3") settings.keepClassic = IsTrue(value);
        else if (key == "game_speed") settings.speed = std::clamp(atoi(value.c_str()), 25, 400);
    }
    return settings;
}

bool SaveSettings(const Settings& settings)
{
    std::ofstream file(SettingsPath(), std::ios::trunc);
    if (!file) return false;
    file << "# 7 Days: Salvation - display settings (written by the launcher)\n"
         << "# width/height 0 = original window size (320x240 x scale)\n"
         << "width=" << settings.width << '\n'
         << "height=" << settings.height << '\n'
         << "fullscreen=" << (settings.fullscreen ? 1 : 0) << '\n'
         << "fullscreen_mode=" << (settings.exclusive ? "exclusive" : "desktop") << '\n'
         << "orientation=" << settings.orientation << '\n'
         << "integer_scale=" << (settings.integerScale ? 1 : 0) << '\n'
         << "smooth=" << (settings.smooth ? 1 : 0) << '\n'
         << "vsync=" << (settings.vsync ? 1 : 0) << '\n'
         << "audio=" << (settings.audio ? 1 : 0) << '\n'
         << "show_fps=" << (settings.showFps ? 1 : 0) << '\n'
         << "# render_resolution: original (320x240), screen (match window/fullscreen), or WxH\n"
         << "render_resolution=" << settings.render << '\n'
         << "keep_4_3=" << (settings.keepClassic ? 1 : 0) << '\n'
         << "# game_speed: percent of the original 17 FPS (100 = original)\n"
         << "game_speed=" << settings.speed << '\n';
    return static_cast<bool>(file);
}

void CollectResolutions()
{
    std::set<std::pair<int, int>> unique;
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    for (DWORD index = 0; EnumDisplaySettingsW(nullptr, index, &mode); ++index) {
        if (mode.dmBitsPerPel >= 24 && mode.dmPelsWidth >= 640 && mode.dmPelsHeight >= 480) {
            unique.insert({static_cast<int>(mode.dmPelsWidth), static_cast<int>(mode.dmPelsHeight)});
        }
    }
    // Exact multiples of the 320x240 game screen, useful for windowed play.
    for (int factor = 2; factor <= 6; ++factor) {
        unique.insert({320 * factor, 240 * factor});
    }
    resolutions.clear();
    resolutions.push_back({0, 0});
    std::vector<std::pair<int, int>> sorted(unique.begin(), unique.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& left, const auto& right) {
        return left.first * left.second > right.first * right.second ||
               (left.first * left.second == right.first * right.second && left.first > right.first);
    });
    resolutions.insert(resolutions.end(), sorted.begin(), sorted.end());
}

HWND Control(HWND parent, const wchar_t* className, const wchar_t* text, DWORD style,
             int x, int y, int width, int height, int id)
{
    HWND control = CreateWindowExW(0, className, text, WS_CHILD | WS_VISIBLE | style,
                                   Scale(x), Scale(y), Scale(width), Scale(height), parent,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                   GetModuleHandleW(nullptr), nullptr);
    SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(uiFont), TRUE);
    return control;
}

void AddComboItem(HWND combo, const std::wstring& text)
{
    SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text.c_str()));
}

void SetCheck(int id, bool value)
{
    CheckDlgButton(mainWindow, id, value ? BST_CHECKED : BST_UNCHECKED);
}

bool GetCheck(int id)
{
    return IsDlgButtonChecked(mainWindow, id) == BST_CHECKED;
}

int ComboIndex(int id)
{
    return static_cast<int>(SendDlgItemMessageW(mainWindow, id, CB_GETCURSEL, 0, 0));
}

void UpdateEnabledState()
{
    // Exclusive fullscreen needs a concrete resolution.
    const bool exclusive = ComboIndex(IdMode) == 2;
    const bool defaultSize = ComboIndex(IdResolution) <= 0;
    if (exclusive && defaultSize && resolutions.size() > 1) {
        SendDlgItemMessageW(mainWindow, IdResolution, CB_SETCURSEL, 1, 0);
    }
}

void ApplySettingsToControls(const Settings& settings)
{
    int resolutionIndex = 0;
    if (settings.width > 0 && settings.height > 0) {
        const auto found = std::find(resolutions.begin(), resolutions.end(),
                                     std::make_pair(settings.width, settings.height));
        if (found == resolutions.end()) {
            resolutions.push_back({settings.width, settings.height});
            AddComboItem(GetDlgItem(mainWindow, IdResolution),
                         std::to_wstring(settings.width) + L" x " + std::to_wstring(settings.height));
            resolutionIndex = static_cast<int>(resolutions.size()) - 1;
        } else {
            resolutionIndex = static_cast<int>(found - resolutions.begin());
        }
    }
    SendDlgItemMessageW(mainWindow, IdResolution, CB_SETCURSEL, resolutionIndex, 0);
    SendDlgItemMessageW(mainWindow, IdMode, CB_SETCURSEL,
                        !settings.fullscreen ? 0 : (settings.exclusive ? 2 : 1), 0);
    int orientation = 0;
    if (settings.orientation == "landscape") orientation = 1;
    else if (settings.orientation == "portrait") orientation = 2;
    SendDlgItemMessageW(mainWindow, IdOrientation, CB_SETCURSEL, orientation, 0);
    SetCheck(IdIntegerScale, settings.integerScale);
    SetCheck(IdSmooth, settings.smooth);
    SetCheck(IdVsync, settings.vsync);
    SetCheck(IdAudio, settings.audio);
    SetCheck(IdShowFps, settings.showFps);
    SetCheck(IdKeepClassic, settings.keepClassic);
    int renderIndex = 1;   // screen
    if (settings.render == "original") {
        renderIndex = 0;
    } else if (settings.render != "screen") {
        for (std::size_t index = 0; index < std::size(renderSizes); ++index) {
            const std::string name = std::to_string(renderSizes[index].first) + "x" +
                                     std::to_string(renderSizes[index].second);
            if (name == settings.render) renderIndex = static_cast<int>(index) + 2;
        }
    }
    SendDlgItemMessageW(mainWindow, IdRender, CB_SETCURSEL, renderIndex, 0);
    int speedIndex = 0;
    for (std::size_t index = 0; index < std::size(speedChoices); ++index) {
        if (speedChoices[index] == settings.speed) speedIndex = static_cast<int>(index);
    }
    SendDlgItemMessageW(mainWindow, IdSpeed, CB_SETCURSEL, speedIndex, 0);
}

Settings ReadControls()
{
    Settings settings;
    const int resolutionIndex = ComboIndex(IdResolution);
    if (resolutionIndex > 0 && resolutionIndex < static_cast<int>(resolutions.size())) {
        settings.width = resolutions[static_cast<std::size_t>(resolutionIndex)].first;
        settings.height = resolutions[static_cast<std::size_t>(resolutionIndex)].second;
    }
    const int mode = ComboIndex(IdMode);
    settings.fullscreen = mode >= 1;
    settings.exclusive = mode == 2;
    static const char* orientations[] = {"auto", "landscape", "portrait"};
    settings.orientation = orientations[std::clamp(ComboIndex(IdOrientation), 0, 2)];
    settings.integerScale = GetCheck(IdIntegerScale);
    settings.smooth = GetCheck(IdSmooth);
    settings.vsync = GetCheck(IdVsync);
    settings.audio = GetCheck(IdAudio);
    settings.showFps = GetCheck(IdShowFps);
    settings.keepClassic = GetCheck(IdKeepClassic);
    settings.speed = speedChoices[std::clamp(ComboIndex(IdSpeed), 0,
                                             static_cast<int>(std::size(speedChoices)) - 1)];
    const int renderIndex = ComboIndex(IdRender);
    if (renderIndex == 0) {
        settings.render = "original";
    } else if (renderIndex >= 2 && renderIndex - 2 < static_cast<int>(std::size(renderSizes))) {
        const auto& size = renderSizes[renderIndex - 2];
        settings.render = std::to_string(size.first) + "x" + std::to_string(size.second);
    } else {
        settings.render = "screen";
    }
    return settings;
}

bool LaunchGame()
{
    const std::wstring executable = baseDirectory + L"\\seven_days.exe";
    if (GetFileAttributesW(executable.c_str()) == INVALID_FILE_ATTRIBUTES) {
        MessageBoxW(mainWindow, (L"No se encontró el juego:\n" + executable).c_str(),
                    L"7 Days: Salvation", MB_ICONERROR);
        return false;
    }
    std::wstring commandLine = L"\"" + executable + L"\"";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    // Working directory = game folder so saves and config.sdt live beside the game.
    if (!CreateProcessW(executable.c_str(), commandLine.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, baseDirectory.c_str(), &startup, &process)) {
        MessageBoxW(mainWindow, L"No se pudo iniciar seven_days.exe.", L"7 Days: Salvation",
                    MB_ICONERROR);
        return false;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

void CreateControls(HWND window)
{
    const DWORD comboStyle = CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP;
    const DWORD checkStyle = BS_AUTOCHECKBOX | WS_TABSTOP;
    int y = 14;
    Control(window, L"STATIC", L"Resolución:", SS_LEFT, 16, y + 3, 110, 20, 0);
    HWND resolution = Control(window, WC_COMBOBOXW, L"", comboStyle, 130, y, 214, 300, IdResolution);
    AddComboItem(resolution, L"Original (320x240 × 3)");
    for (std::size_t index = 1; index < resolutions.size(); ++index) {
        AddComboItem(resolution, std::to_wstring(resolutions[index].first) + L" x " +
                                     std::to_wstring(resolutions[index].second));
    }
    y += 32;
    Control(window, L"STATIC", L"Modo:", SS_LEFT, 16, y + 3, 110, 20, 0);
    HWND mode = Control(window, WC_COMBOBOXW, L"", comboStyle, 130, y, 214, 200, IdMode);
    AddComboItem(mode, L"Ventana");
    AddComboItem(mode, L"Pantalla completa (sin bordes)");
    AddComboItem(mode, L"Pantalla completa exclusiva");
    y += 32;
    Control(window, L"STATIC", L"Calidad 3D:", SS_LEFT, 16, y + 3, 110, 20, 0);
    HWND render = Control(window, WC_COMBOBOXW, L"", comboStyle, 130, y, 214, 320, IdRender);
    AddComboItem(render, L"Original 320x240 (pixelado)");
    AddComboItem(render, L"Igual que la pantalla (HD)");
    for (const auto& size : renderSizes) {
        const bool wide = size.first * 3 != size.second * 4;
        AddComboItem(render, std::to_wstring(size.first) + L" x " + std::to_wstring(size.second) +
                                 (wide ? L"  (16:9)" : L"  (4:3)"));
    }
    y += 30;
    Control(window, L"BUTTON", L"Mantener formato 4:3 original (sin panorámico)", checkStyle,
            16, y, 330, 20, IdKeepClassic);
    y += 30;
    Control(window, L"STATIC", L"Velocidad:", SS_LEFT, 16, y + 3, 110, 20, 0);
    HWND speed = Control(window, WC_COMBOBOXW, L"", comboStyle, 130, y, 214, 200, IdSpeed);
    for (int choice : speedChoices) {
        AddComboItem(speed, std::to_wstring(choice) + L"%" +
                                (choice == 100 ? L"  (original, 17 fps)" : L""));
    }
    y += 34;
    Control(window, L"STATIC", L"Orientación:", SS_LEFT, 16, y + 3, 110, 20, 0);
    HWND orientation = Control(window, WC_COMBOBOXW, L"", comboStyle, 130, y, 214, 200, IdOrientation);
    AddComboItem(orientation, L"Automática (como el móvil)");
    AddComboItem(orientation, L"Horizontal siempre");
    AddComboItem(orientation, L"Vertical siempre");
    y += 38;
    Control(window, L"BUTTON", L"Escalado entero (píxeles nítidos, con bordes)", checkStyle,
            16, y, 330, 20, IdIntegerScale);
    y += 24;
    Control(window, L"BUTTON", L"Filtro suave (imagen menos pixelada)", checkStyle,
            16, y, 330, 20, IdSmooth);
    y += 24;
    Control(window, L"BUTTON", L"Sincronización vertical (VSync)", checkStyle,
            16, y, 330, 20, IdVsync);
    y += 24;
    Control(window, L"BUTTON", L"Sonido", checkStyle, 16, y, 330, 20, IdAudio);
    y += 24;
    Control(window, L"BUTTON", L"Mostrar FPS", checkStyle, 16, y, 330, 20, IdShowFps);
    y += 32;
    Control(window, L"STATIC",
            L"En el juego: Esc = menú de pausa / volver, F11 o Alt+Enter = pantalla completa.",
            SS_LEFT, 16, y, 330, 34, 0);
    y += 44;
    Control(window, L"BUTTON", L"Jugar", BS_DEFPUSHBUTTON | WS_TABSTOP, 16, y, 104, 30, IdPlay);
    Control(window, L"BUTTON", L"Guardar", BS_PUSHBUTTON | WS_TABSTOP, 128, y, 104, 30, IdSave);
    Control(window, L"BUTTON", L"Salir", BS_PUSHBUTTON | WS_TABSTOP, 240, y, 104, 30, IdQuit);
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message) {
    case WM_CREATE:
        mainWindow = window;
        CreateControls(window);
        ApplySettingsToControls(LoadSettings());
        return 0;
    case WM_COMMAND: {
        const int id = LOWORD(wParam);
        const int code = HIWORD(wParam);
        if ((id == IdMode || id == IdResolution) && code == CBN_SELCHANGE) {
            UpdateEnabledState();
        } else if (id == IdPlay || id == IdSave) {
            if (!SaveSettings(ReadControls())) {
                MessageBoxW(window, L"No se pudo guardar settings.ini.", L"7 Days: Salvation",
                            MB_ICONERROR);
                return 0;
            }
            if (id == IdPlay) {
                if (LaunchGame()) DestroyWindow(window);
            } else {
                MessageBoxW(window, L"Configuración guardada.", L"7 Days: Salvation",
                            MB_ICONINFORMATION);
            }
        } else if (id == IdQuit || id == IDCANCEL) {
            DestroyWindow(window);
        }
        return 0;
    }
    case WM_CTLCOLORSTATIC:
        SetBkMode(reinterpret_cast<HDC>(wParam), TRANSPARENT);
        return reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_WINDOW));
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wParam, lParam);
    }
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    SetProcessDPIAware();
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);

    HDC screen = GetDC(nullptr);
    dpi = GetDeviceCaps(screen, LOGPIXELSY);
    ReleaseDC(nullptr, screen);

    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
    uiFont = CreateFontIndirectW(&metrics.lfMessageFont);

    baseDirectory = ExecutableDirectory();
    CollectResolutions();

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    windowClass.lpszClassName = L"SevenDaysLauncher";
    RegisterClassExW(&windowClass);

    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT bounds{0, 0, Scale(360), Scale(498)};
    AdjustWindowRect(&bounds, style, FALSE);
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    HWND window = CreateWindowExW(0, windowClass.lpszClassName, L"7 Days: Salvation - Configuración",
                                  style, (GetSystemMetrics(SM_CXSCREEN) - width) / 2,
                                  (GetSystemMetrics(SM_CYSCREEN) - height) / 2, width, height,
                                  nullptr, nullptr, instance, nullptr);
    if (window == nullptr) return 1;
    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(window, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    DeleteObject(uiFont);
    return 0;
}
