#include "toolbar.h"

Toolbar::Toolbar() : hWndToolbar(NULL) {}
Toolbar::~Toolbar() {}

HWND Toolbar::Create(HWND hWndParent) {
	INITCOMMONCONTROLSEX icex;
	icex.dwSize=sizeof(INITCOMMONCONTROLSEX);   
	icex.dwICC = ICC_BAR_CLASSES;     
	InitCommonControlsEx(&icex);

	hWndToolbar = CreateWindowEx(
		0,
		TOOLBARCLASSNAME,
		NULL,
		WS_CHILD | WS_VISIBLE | WS_BORDER | TBSTYLE_FLAT | TBSTYLE_TOOLTIPS | CCS_TOP,
		0, 0, 0, 0,
		hWndParent,
		(HMENU)IDC_MY_TOOLBAR,
		GetModuleHandle(NULL),
		NULL
	);
	
	if (!hWndToolbar) return NULL; 

	SendMessage(hWndToolbar, TB_BUTTONSTRUCTSIZE, (WPARAM)sizeof(TBBUTTON), 0);
	SendMessage(hWndToolbar, TB_SETBITMAPSIZE, 0, (LPARAM)MAKELONG(24, 24));

	TBBUTTON tbb[4];

	TBADDBITMAP tbBitmap;
	tbBitmap.hInst = GetModuleHandle(NULL);
	tbBitmap.nID = IDB_BITMAP1;
	SendMessage(hWndToolbar, TB_ADDBITMAP, 4, (LPARAM)&tbBitmap);
	
	ZeroMemory(tbb, sizeof(tbb));

	tbb[0].iBitmap = 0;
	tbb[0].fsState = TBSTATE_ENABLED;
	tbb[0].fsStyle = BTNS_CHECKGROUP;
	tbb[0].idCommand = IDM_POINT;

	tbb[1].iBitmap = 1;
	tbb[1].fsState = TBSTATE_ENABLED;
	tbb[1].fsStyle = BTNS_CHECKGROUP;
	tbb[1].idCommand = IDM_LINE;

	tbb[2].iBitmap = 2;
	tbb[2].fsState = TBSTATE_ENABLED;
	tbb[2].fsStyle = BTNS_CHECKGROUP;
	tbb[2].idCommand = IDM_RECT;

	tbb[3].iBitmap = 3;
	tbb[3].fsState = TBSTATE_ENABLED;
	tbb[3].fsStyle = BTNS_CHECKGROUP;
	tbb[3].idCommand = IDM_ELLIPSE;


	SendMessage(hWndToolbar, TB_ADDBUTTONS, 4, (LPARAM)&tbb);
	SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);

	return hWndToolbar;
}

void Toolbar::CheckButton(UINT buttonID) {
	if (!hWndToolbar) return;

	SendMessage(hWndToolbar, TB_CHECKBUTTON, IDM_POINT, MAKELONG(FALSE, 0));
	SendMessage(hWndToolbar, TB_CHECKBUTTON, IDM_LINE, MAKELONG(FALSE, 0));
	SendMessage(hWndToolbar, TB_CHECKBUTTON, IDM_RECT, MAKELONG(FALSE, 0));
	SendMessage(hWndToolbar, TB_CHECKBUTTON, IDM_ELLIPSE, MAKELONG(FALSE, 0));

	SendMessage(hWndToolbar, TB_CHECKBUTTON, buttonID, MAKELONG(TRUE, 0));
}

void Toolbar::OnSize() {
	if (hWndToolbar) {
		SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);
	}
}

void Toolbar::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	LPNMHDR pnmh = (LPNMHDR)lParam;
	if (pnmh->code == TTN_NEEDTEXT)
	{
		LPTOOLTIPTEXT lpttt = (LPTOOLTIPTEXT)lParam;
		switch (lpttt->hdr.idFrom)
		{
		case IDM_POINT:
			lstrcpy(lpttt->szText, L"Point");
			break;
		case IDM_LINE:
			lstrcpy(lpttt->szText, L"Line");
			break;
		case IDM_RECT:
			lstrcpy(lpttt->szText, L"Rectangle");
			break;
		case IDM_ELLIPSE:
			lstrcpy(lpttt->szText, L"Ellipse");
			break;
		}
	}
}