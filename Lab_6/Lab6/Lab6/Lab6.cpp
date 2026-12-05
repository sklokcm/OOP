// Lab6.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "Lab6.h"

#define MAX_LOADSTRING 100
#define WM_OBJ2_READY (WM_USER + 1)
#define WM_OBJ2_DONE  (WM_USER + 2)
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
    LoadStringW(hInstance, IDC_LAB6, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_LAB6));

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
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_LAB6));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB6);
    wcex.lpszClassName = L"LAB6_CLASS";
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
    

    return RegisterClassExW(&wcex);
}


BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(L"LAB6_CLASS", szTitle, WS_OVERLAPPEDWINDOW,
      50, 50, 350, 250, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

int n;
int min;
int max;

INT_PTR CALLBACK InputDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                n = (int)GetDlgItemInt(hDlg, IDC_EDIT1, NULL, FALSE);
                min = (int)GetDlgItemInt(hDlg, IDC_EDIT2, NULL, TRUE);
                max = (int)GetDlgItemInt(hDlg, IDC_EDIT3, NULL, TRUE);
                EndDialog(hDlg, IDOK);
                return TRUE;
            }
            if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hDlg, IDCANCEL);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void SendDataToObj2(HWND hLab6, HWND hObj2) {
    int params[3] = { n, min, max };

    COPYDATASTRUCT cds;
    cds.dwData = 1;
    cds.cbData = sizeof(params);
    cds.lpData = params;

    SendMessage(hObj2, WM_COPYDATA, (WPARAM)hLab6, (LPARAM)&cds);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_START:
                if (DialogBox(hInst, MAKEINTRESOURCE(ID_DIALOG), hWnd, InputDlgProc) == IDOK) {
                    InvalidateRect(hWnd, nullptr, TRUE);

                    HWND hObj2 = FindWindowW(L"OBJECT2_CLASS", nullptr);
                    if(hObj2){
                        SendDataToObj2(hWnd, hObj2);
                    }
                    else {
                        WinExec("Object2.exe", SW_SHOW);
                    }
                }
                break;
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
    case WM_OBJ2_READY:
        SendDataToObj2(hWnd, (HWND)lParam);
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            wchar_t buf[128];
            swprintf_s(buf, L"N = %d\nMin = %d\nMax = %d", n, min, max);
            RECT rc = { 20, 20, 300, 150 };
            DrawTextW(hdc, buf, -1, &rc, DT_LEFT);
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_OBJ2_DONE: {
        HWND hObj3 = FindWindowW(L"OBJECT3_CLASS", nullptr);
        if (hObj3) {
            PostMessageW(hObj3, WM_OBJ3_START, (WPARAM)hWnd, 0);
        }
        else {
            WinExec("Object3.exe", SW_SHOW);
        }
        break;
    }
    case WM_OBJ3_READY:
        PostMessageW((HWND)lParam, WM_OBJ3_START, (WPARAM)hWnd, 0);
        break;
    case WM_OBJ3_DONE:
        SetForegroundWindow(hWnd);
        break;
    case WM_DESTROY:{
        HWND hObj2 = FindWindowW(L"OBJECT2_CLASS", nullptr);
        if (hObj2) PostMessageW(hObj2, WM_CLOSE, 0, 0);
        HWND hObj3 = FindWindowW(L"OBJECT3_CLASS", nullptr);
        if (hObj3) PostMessageW(hObj3, WM_CLOSE, 0, 0);
        break;
    }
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
