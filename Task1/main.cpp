#include <windows.h>
#include <string>
#include <cwchar>

#define ID_EDIT_X 101
#define ID_EDIT_Y 102
#define ID_EDIT_Z 103
#define ID_BUTTON 104
#define ID_RESULT 105

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"Lab3Task1";
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, L"Lab3Task1",
        L"Обчислення f(x, y, z) = x² + y² + z²",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        500, 300, 420, 280, nullptr, nullptr, hInstance, nullptr);
    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}

// Читання числа з поля редагування (обмеження, щоб квадрат не переповнив long long)
static bool ReadNumber(HWND hEdit, long long& value)
{
    wchar_t buf[64]{};
    GetWindowTextW(hEdit, buf, 63);
    try
    {
        size_t pos = 0;
        value = std::stoll(buf, &pos);
        if (pos != wcslen(buf)) return false;
        return value >= -1000000000LL && value <= 1000000000LL;
    }
    catch (...) { return false; }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    static HWND hEditX, hEditY, hEditZ, hButton, hResult;

    switch (message)
    {
    case WM_CREATE:
    {
        HINSTANCE hInst = reinterpret_cast<LPCREATESTRUCTW>(lParam)->hInstance;
        HFONT font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));

        auto make = [&](const wchar_t* cls, const wchar_t* text, DWORD style,
                        int x, int y, int w, int h, int id)
        {
            HWND h2 = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style,
                x, y, w, h, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                hInst, nullptr);
            SendMessageW(h2, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
            return h2;
        };

        make(L"STATIC", L"Введіть значення x, y, z:", 0, 30, 20, 300, 20, 0);
        make(L"STATIC", L"x =", 0, 30, 55, 25, 20, 0);
        hEditX = make(L"EDIT", L"0", WS_BORDER | ES_RIGHT, 58, 52, 80, 24, ID_EDIT_X);
        make(L"STATIC", L"y =", 0, 150, 55, 25, 20, 0);
        hEditY = make(L"EDIT", L"0", WS_BORDER | ES_RIGHT, 178, 52, 80, 24, ID_EDIT_Y);
        make(L"STATIC", L"z =", 0, 270, 55, 25, 20, 0);
        hEditZ = make(L"EDIT", L"0", WS_BORDER | ES_RIGHT, 298, 52, 80, 24, ID_EDIT_Z);

        hButton = make(L"BUTTON", L"Розрахувати", BS_PUSHBUTTON, 30, 100, 120, 30, ID_BUTTON);
        make(L"STATIC", L"Результат:", 0, 30, 155, 80, 20, 0);
        hResult = make(L"STATIC", L"0", 0, 115, 155, 260, 20, ID_RESULT);
        break;
    }

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_BUTTON && HIWORD(wParam) == BN_CLICKED)
        {
            long long x, y, z;
            if (ReadNumber(hEditX, x) && ReadNumber(hEditY, y) && ReadNumber(hEditZ, z))
            {
                long long f = x * x + y * y + z * z;
                SetWindowTextW(hResult, std::to_wstring(f).c_str());
            }
            else
            {
                SetWindowTextW(hResult, L"Помилка введення");
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    return 0;
}
