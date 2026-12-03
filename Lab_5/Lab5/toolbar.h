#pragma once
#include "framework.h"
#include <commctrl.h> 
#include "Resource.h"

#pragma comment(lib, "comctl32.lib")  

class Toolbar {
private:
	HWND hWndToolbar;

public:
	Toolbar();
	~Toolbar();

	HWND Create(HWND hWndParent); 
	void CheckButton(UINT buttonID); 
	void OnSize(); 
	void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lPAram); 
};