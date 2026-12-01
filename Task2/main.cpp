#include <windows.h>
#include <commdlg.h>
#pragma comment(lib, "comdlg32.lib")

// Ідентифікатори пунктів меню
#define IDM_DRAW   1001
#define IDM_COLOR  1002
#define IDM_ADD    1003
#define IDM_ABOUT  1004
#define IDM_EXIT   1005

// Стан програми
static bool     imageDrawn  = false;               // чи виведено рисунок
static bool     extraObject = false;               // чи додано ще один об'єкт
static COLORREF houseColor  = RGB(230, 190, 120);  // колір стін будинку
static HMENU    hMenu       = nullptr;

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// ---------- Допоміжні функції малювання ----------
static void FillRect2(HDC hdc, int l, int t, int r, int b, COLORREF c)
{
    HBRUSH br  = CreateSolidBrush(c);
    HBRUSH old = (HBRUSH)SelectObject(hdc, br);
    Rectangle(hdc, l, t, r, b);
    SelectObject(hdc, old);
    DeleteObject(br);
}

static void FillEllipse2(HDC hdc, int l, int t, int r, int b, COLORREF c)
{
    HBRUSH br  = CreateSolidBrush(c);
    HBRUSH old = (HBRUSH)SelectObject(hdc, br);
    Ellipse(hdc, l, t, r, b);
    SelectObject(hdc, old);
    DeleteObject(br);
}

static void FillPolygon2(HDC hdc, const POINT* pts, int n, COLORREF c)
{
    HBRUSH br  = CreateSolidBrush(c);
    HBRUSH old = (HBRUSH)SelectObject(hdc, br);
    Polygon(hdc, pts, n);
    SelectObject(hdc, old);
    DeleteObject(br);
}

// Малювання сцени
static void DrawScene(HDC hdc)
{
    HPEN pen    = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);

    // Будинок
    FillRect2(hdc, 150, 250, 350, 420, houseColor);                  // стіни
    POINT roof[3] = { {130, 250}, {250, 150}, {370, 250} };
    FillPolygon2(hdc, roof, 3, RGB(150, 50, 40));                    // дах
    FillRect2(hdc, 225, 330, 275, 420, RGB(110, 70, 40));            // двері
    FillRect2(hdc, 170, 280, 215, 325, RGB(170, 220, 255));          // вікно 1
    FillRect2(hdc, 285, 280, 330, 325, RGB(170, 220, 255));          // вікно 2

    // Додатковий об'єкт - дерево
    if (extraObject)
    {
        FillRect2(hdc, 505, 340, 535, 420, RGB(110, 70, 40));        // стовбур
        FillEllipse2(hdc, 450, 230, 590, 360, RGB(60, 160, 60));     // крона
    }

    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

// ---------- Створення меню ----------
static HMENU CreateAppMenu()
{
    HMENU bar = CreateMenu();

    HMENU mImage = CreatePopupMenu();
    AppendMenuW(mImage, MF_STRING, IDM_DRAW, L"Рисунок...");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)mImage, L"Зображення");

    HMENU mTransform = CreatePopupMenu();
    AppendMenuW(mTransform, MF_STRING | MF_GRAYED, IDM_COLOR, L"Зміна кольору...");
    AppendMenuW(mTransform, MF_STRING | MF_GRAYED, IDM_ADD,   L"Додати об'єкт");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)mTransform, L"Трансформації");

    HMENU mInfo = CreatePopupMenu();
    AppendMenuW(mInfo, MF_STRING, IDM_ABOUT, L"Про програму");
    AppendMenuW(mInfo, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(mInfo, MF_STRING, IDM_EXIT,  L"Вихід");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)mInfo, L"Інформація");

    return bar;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"Lab3Task2";
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, L"Lab3Task2", L"Лабораторна робота 3 - Завдання 2",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, 800, 560,
        nullptr, nullptr, hInstance, nullptr);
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

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        hMenu = CreateAppMenu();
        SetMenu(hWnd, hMenu);
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_DRAW:
            imageDrawn  = true;
            extraObject = false;
            EnableMenuItem(hMenu, IDM_COLOR, MF_BYCOMMAND | MF_ENABLED);
            EnableMenuItem(hMenu, IDM_ADD,   MF_BYCOMMAND | MF_ENABLED);
            InvalidateRect(hWnd, nullptr, TRUE);
            break;

        case IDM_COLOR:
        {
            static COLORREF custom[16] = {};
            CHOOSECOLORW cc{};
            cc.lStructSize  = sizeof(cc);
            cc.hwndOwner    = hWnd;
            cc.lpCustColors = custom;
            cc.rgbResult    = houseColor;
            cc.Flags        = CC_FULLOPEN | CC_RGBINIT;
            if (ChooseColorW(&cc))
            {
                houseColor = cc.rgbResult;
                InvalidateRect(hWnd, nullptr, TRUE);
            }
            break;
        }

        case IDM_ADD:
            extraObject = true;
            EnableMenuItem(hMenu, IDM_ADD, MF_BYCOMMAND | MF_GRAYED);
            InvalidateRect(hWnd, nullptr, TRUE);
            break;

        case IDM_ABOUT:
            MessageBoxW(hWnd,
                L"Лабораторна робота №3\nВаріант 29\nМеню та робота із зображенням",
                L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        if (imageDrawn) DrawScene(hdc);
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}
