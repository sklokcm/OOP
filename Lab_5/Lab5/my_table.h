#pragma once
#include "framework.h"
#include <CommCtrl.h>
#pragma comment(lib, "comctl32.lib")
#include "my_editor.h"
#include <cstdio>

class MyTable : public ShapeObserver {
private:
	HWND hDlg = nullptr;
	HWND hList = nullptr;
	static MyTable* pSelf;
	
	static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
	void InitColumns();
public:
	MyTable() { pSelf = this;}
	~MyTable() override = default;

	void Create(HINSTANCE hInst, HWND hParent);
	void Show();
	bool IsDialogMessage(MSG* pMsg);

	void OnShapeAdded(const Shape* pShape) override;
	void OnShapesCleared() override;
};