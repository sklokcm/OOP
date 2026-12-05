#include "framework.h"
#include "Object3.h"

#define MAX_LOADSTRING 100
#define WM_OBJ3_READY (WM_USER + 3)
#define WM_OBJ3_START (WM_USER + 4)
#define WM_OBJ3_DONE  (WM_USER + 5)

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_OBJECT3, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_OBJECT3));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}


ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_OBJECT3));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_OBJECT3);
    wcex.lpszClassName  = L"OBJECT3_CLASS";
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(L"OBJECT3_CLASS", szTitle, WS_OVERLAPPEDWINDOW,
      1020, 50, 350, 250, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}




long GetTextFromClipboard(HWND hWnd, wchar_t* dest, long maxsize)
{
    HGLOBAL hglb;
    LPTSTR lptstr;
    long res;

    res = 0;
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) return 0;
    if (!OpenClipboard(hWnd)) return 0;
    hglb = GetClipboardData(CF_UNICODETEXT);
    if (hglb != NULL)
    {
        lptstr = (wchar_t*)GlobalLock(hglb);
        if (lptstr != NULL)
        {
            wcsncpy_s(dest, maxsize, lptstr, _TRUNCATE);
            res = wcslen(lptstr);
            GlobalUnlock(hglb);
        }
    }
    CloseClipboard();
    return res;
}

long long Determinant(int a[20][20], int n)
{
    if (n == 1) return a[0][0];
    if (n == 2) return (long long)a[0][0] * a[1][1] - (long long)a[0][1] * a[1][0];

    long long det = 0;
    int sub[20][20];
    int sign = 1;

    for (int j = 0; j < n; j++)
    {
        
        for (int r = 1; r < n; r++)
        {
            int col = 0;
            for (int c = 0; c < n; c++)
            {
                if (c == j) continue;
                sub[r - 1][col++] = a[r][c];
            }
        }

        det += sign * a[0][j] * Determinant(sub, n - 1);
        sign = -sign;
    }

    return det;
}

int detResult = 0;

void ReadAndCompute(HWND hWnd)
{
    wchar_t buf[8192];
    if (GetTextFromClipboard(hWnd, buf, _countof(buf)) > 0)
    {
        std::wstringstream ss(buf);
        int nums[400], count = 0;

        while (count < 400 && (ss >> nums[count]))
            count++;

        int n = 0;
        while ((n + 1) * (n + 1) <= count)
            n++;

        int mat[20][20];
        int k = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                mat[i][j] = nums[k++];

        if (n > 0 && n * n == count)
        {
            detResult = Determinant(mat, n);
            InvalidateRect(hWnd, nullptr, TRUE);
        }
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE: {
        HWND hLab6 = FindWindowW(L"LAB6_CLASS", nullptr);
        PostMessage(hLab6, WM_OBJ3_READY, 0, (LPARAM)hWnd);
    }
    case WM_OBJ3_START: {
        ReadAndCompute(hWnd);
        HWND hLab6 = FindWindowW(L"LAB6_CLASS", nullptr);
        if (hLab6) PostMessage(hLab6, WM_OBJ3_DONE, 0, 0);
        break;
    }
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            wchar_t out[128];
            swprintf_s(out, L"Детермінант = %lld", detResult);
            RECT rc = { 20, 20, 310, 180 };
            DrawTextW(hdc, out, -1, &rc, DT_LEFT);

            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
