// Object2.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "Object2.h"


#define MAX_LOADSTRING 100
#define WM_OBJ2_READY (WM_USER + 1)
#define WM_OBJ2_DONE  (WM_USER + 2)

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
    LoadStringW(hInstance, IDC_OBJECT2, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_OBJECT2));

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



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    srand((unsigned)time(nullptr));
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_OBJECT2));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_OBJECT2);
    wcex.lpszClassName  = L"OBJECT2_CLASS";
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(L"OBJECT2_CLASS", szTitle, WS_OVERLAPPEDWINDOW,
      420, 50, 550, 250, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

int PutTextToClipboard(HWND hWnd, const wchar_t* src)
{
    HGLOBAL hglbCopy;
    BYTE* pTmp;
  

    if (src == NULL) return 0;
    if (src[0] == 0) return 0;
    size_t bytes = (wcslen(src) + 1) * sizeof(wchar_t);
    hglbCopy = GlobalAlloc(GHND, bytes);
    if (hglbCopy == NULL) return 0;
    pTmp = (BYTE*)GlobalLock(hglbCopy);
    memcpy(pTmp, src, bytes);
    GlobalUnlock(hglbCopy);

    if (!OpenClipboard(hWnd))
    {
        GlobalFree(hglbCopy);
        return 0;
    }
    EmptyClipboard();
    SetClipboardData(CF_UNICODETEXT, hglbCopy);
    CloseClipboard();
    return 1;
}

std::wstring matrixText;
void Matrix(int n, int min, int max) {
    matrixText.clear();
    wchar_t num[32];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val = min + rand() % (max - min + 1);
            swprintf_s(num, L"%d", val);
            matrixText += num;
            if (j + 1 < n) matrixText += L"\t";
        }
        matrixText += L"\r\n";
    }
    
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE: {
        HWND hLab6 = FindWindowW(L"LAB6_CLASS", nullptr);
        PostMessage(hLab6, WM_OBJ2_READY, 0, (LPARAM)hWnd);
    }
        break;
    case WM_COPYDATA: {
        COPYDATASTRUCT* cds = (COPYDATASTRUCT*)lParam;
        if (cds && cds->cbData == 3 * sizeof(int)) {
            int* p = (int*)cds->lpData;
            Matrix(p[0], p[1], p[2]);
            PutTextToClipboard(hWnd, matrixText.c_str());
            InvalidateRect(hWnd, nullptr, TRUE);

            HWND hLab6 = FindWindowW(L"LAB6_CLASS", nullptr);
            if (hLab6) PostMessageW(hLab6, WM_OBJ2_DONE, 0, 0);
        }
        return TRUE;
    }
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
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
            RECT rc = { 15, 15, 450, 350 };
            DrawTextW(hdc, matrixText.c_str(), -1, &rc, DT_LEFT | DT_EXPANDTABS | DT_TABSTOP | (4 << 8));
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
