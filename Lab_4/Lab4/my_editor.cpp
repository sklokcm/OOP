#include "my_editor.h"

MyEditor::MyEditor(void) : pshape(nullptr), count(0), capacity(0),pCurShape(nullptr), 
xstart(0), ystart(0), xend(0), yend(0), isDrawing(false), currentToolId(0) {}

MyEditor::~MyEditor() {
	if (pshape) {
		for (int i = 0; i < count; i++) {
			delete pshape[i];
		}
		delete[] pshape;
		pshape = nullptr;
	}
	if (pCurShape) {
		delete pCurShape;
		pCurShape = nullptr;
	}
}

void MyEditor::Start(Shape *pShape, UINT toolID) {
	if (pCurShape) {
		delete pCurShape;
	}
	pCurShape = pShape;
	isDrawing = false;
	currentToolId = toolID;
}

void MyEditor::AddShape(Shape* pShape) {
	if (count >= capacity) {
		int newCapacity = count + 10;
		Shape** newArray = new Shape * [newCapacity];
		for (int i = 0; i < count && i < newCapacity; ++i) {
				newArray[i] = pshape[i];
		}
		delete[] pshape;
		pshape = newArray;
		capacity = newCapacity;
	}
	if (pshape != nullptr && count < capacity) {
		pshape[count++] = pShape;
	}
}

void MyEditor::DrawRubberTrace(HWND hWnd) {
	HDC hdc = GetDC(hWnd);
	SetROP2(hdc, R2_NOTXORPEN);

	HPEN hPen = CreatePen(PS_DASH, 1, RGB(0, 0, 255));
	HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
	HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

	pCurShape->Set(xstart, ystart, xend, yend);
	pCurShape->Show(hdc);

	SelectObject(hdc, hOldBrush);
	SelectObject(hdc, hOldPen);
	DeleteObject(hPen);
	ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBdown(HWND hWnd) {
	if (!pCurShape) return;
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);
	xstart = xend = pt.x;
	ystart = yend = pt.y;
	isDrawing = true;
	DrawRubberTrace(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd) {
	if (!pCurShape) return;
	if (!isDrawing) return;
	DrawRubberTrace(hWnd);
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);
	xend = pt.x;
	yend = pt.y;
	DrawRubberTrace(hWnd);
}

void MyEditor::OnLBup(HWND hWnd) {
	if (!pCurShape) return;
	if (!isDrawing) return;
	DrawRubberTrace(hWnd);
	isDrawing = false;

	pCurShape->Set(xstart, ystart, xend, yend);
	AddShape(pCurShape);
	pCurShape = pCurShape->Clone();

	InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd) {
	if (!pCurShape) return;
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hWnd, &ps);

	for (int i = 0; i < count; i++) {
		if (pshape[i]) {
			pshape[i]->Show(hdc);
		}
	}
	EndPaint(hWnd, &ps);
}

void MyEditor::OnInitMenuPopup(HWND hWnd, HMENU hMenu) {
	UINT ids[] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINE_WITH_CIRCLES, IDM_CUBE};
	for (UINT id : ids) {
		CheckMenuItem(hMenu, id, MF_BYCOMMAND | MF_UNCHECKED);
	}
	if (currentToolId != 0) {
		CheckMenuItem(hMenu, currentToolId, MF_BYCOMMAND | MF_CHECKED);
	}
}