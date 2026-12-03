#include "my_table.h"

MyTable* MyTable::pSelf = nullptr;

void MyTable::Create(HINSTANCE hInst, HWND hParent) {
	hDlg = CreateDialog(hInst, MAKEINTRESOURCE(IDD_TABLE), hParent, DlgProc);
	MyEditor::getInstance().SetObserver(this);
}

void MyTable::Show() {
	ShowWindow(hDlg, SW_SHOW);
	SetForegroundWindow(hDlg);
}

void MyTable::InitColumns() {
	hList = GetDlgItem(hDlg, IDC_LIST_TABLE);
	ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	const wchar_t* headers[] = {L"Name", L"x1: ", L"y1: ", L"x2: ", L"y2: "};
	int widths[] = { 135, 55, 55, 55, 55 };

	LVCOLUMNW lvc = { 0 };
	lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
	lvc.fmt = LVCFMT_LEFT;

	for (int i = 0; i < 5; ++i) {
		lvc.cx = widths[i];
		lvc.pszText = const_cast<LPWSTR>(headers[i]);
		ListView_InsertColumn(hList, i, &lvc);
	}
}

void MyTable::OnShapeAdded(const Shape* pShape) {
	int row = ListView_GetItemCount(hList);

	LVITEMW lvi = { 0 };
	lvi.mask = LVIF_TEXT;
	lvi.iItem = row;
	lvi.pszText = const_cast<LPWSTR>(pShape->GetName());
	ListView_InsertItem(hList, &lvi);

	long cord[4];
	pShape->Get(cord[0], cord[1], cord[2], cord[3]);

	wchar_t buf[32];
	for (int col = 0; col < 4; ++col) {
		swprintf_s(buf, L"%ld", cord[col]);
		ListView_SetItemText(hList, row, col + 1, buf);
	}
}

bool MyTable::IsDialogMessage(MSG* pMsg) {
	return (hDlg != nullptr && ::IsDialogMessage(hDlg, pMsg) != 0);
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
	switch (message) {
	case WM_INITDIALOG:
		pSelf->hDlg = hDlg;
		pSelf->InitColumns();
		return TRUE;
	case WM_NOTIFY: {
		LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
		if (pnmh->idFrom == IDC_LIST_TABLE) {
			if (pnmh->code == LVN_ITEMCHANGED) {
				LPNMLISTVIEW pnmv = reinterpret_cast<LPNMLISTVIEW>(lParam);
				if (pnmv->uChanged & LVIF_STATE) {
					if (pnmv->uNewState & LVIS_SELECTED) {
						MyEditor::getInstance().SelectShape(pnmv->iItem);
					}
					else if ((pnmv->uOldState & LVIS_SELECTED) &&
						ListView_GetNextItem(pSelf->hList, -1, LVNI_SELECTED) == -1) {
						MyEditor::getInstance().SelectShape(-1);
					}
				}
			}
			else if (pnmh->code == LVN_KEYDOWN) {
				LPNMLVKEYDOWN pnkd = reinterpret_cast<LPNMLVKEYDOWN>(lParam);
				if (pnkd->wVKey == VK_DELETE) {
					int sel = ListView_GetNextItem(pSelf->hList, -1, LVNI_SELECTED);
					if (sel != -1) {
						ListView_DeleteItem(pSelf->hList, sel);
						MyEditor::getInstance().DeleteShape(sel);
					}
				}
			}
		}
		return TRUE;
	}
	case WM_CLOSE:
		ShowWindow(hDlg, SW_HIDE);
		MyEditor::getInstance().SelectShape(-1);
		return TRUE;
	}
	return FALSE;
}

void MyTable::OnShapesCleared() {
	ListView_DeleteAllItems(hList);
}