#include "toolbar.h"

Toolbar::Toolbar() : hWndToolbar(NULL) {}
Toolbar::~Toolbar() {}
UINT ids[6] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINE_WITH_CIRCLES, IDM_CUBE};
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

	TBBUTTON tbb[sizeof(ids)];

	TBADDBITMAP tbBitmap;
	tbBitmap.hInst = GetModuleHandle(NULL);
	tbBitmap.nID = IDB_BITMAP1;
	SendMessage(hWndToolbar, TB_ADDBITMAP, sizeof(ids), (LPARAM)&tbBitmap);

	ZeroMemory(tbb, sizeof(tbb));

	for (int i = 0; i < sizeof(ids); i++) {
		tbb[i].iBitmap = i;
		tbb[i].fsState = TBSTATE_ENABLED;
		tbb[i].fsStyle = BTNS_CHECKGROUP;
		tbb[i].idCommand = ids[i];
	}

	SendMessage(hWndToolbar, TB_ADDBUTTONS, sizeof(ids), (LPARAM)&tbb);
	SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);

	return hWndToolbar;
}

void Toolbar::CheckButton(UINT buttonID) {
	if (!hWndToolbar) return;
	for (UINT id : ids) {
		SendMessage(hWndToolbar, TB_CHECKBUTTON, id, MAKELONG(FALSE, 0));
	}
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
		case IDM_LINE_WITH_CIRCLES:
			lstrcpy(lpttt->szText, L"Line with circles");
			break;
		case IDM_CUBE:
			lstrcpy(lpttt->szText, L"Cube");
			break;
		}
		
	}
}
