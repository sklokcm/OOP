#include "framework.h"
#include "shape_editor.h"
#include "editor.h"

ShapeObjectsEditor::ShapeObjectsEditor() : pse(nullptr), currentToolId(0) {}


ShapeObjectsEditor::~ShapeObjectsEditor() {
	if (pse) delete pse;
	ShapeEditor::ClearShapes();
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd) {
	if (pse) delete pse;
	pse = new PointEditor();
	currentToolId = IDM_POINT;
	SetWindowText(hWnd, L"Point");
}

void ShapeObjectsEditor::StartLineEditor(HWND hWnd) {
	if (pse) delete pse;
	pse = new LineEditor();
	currentToolId = IDM_LINE;
	SetWindowText(hWnd, L"Line");
}

void ShapeObjectsEditor::OnLBdown(HWND hWnd) {
	if (pse) pse->OnLBdown(hWnd);
}

void ShapeObjectsEditor::OnLBup(HWND hWnd) {
	if (pse) pse->OnLBup(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd) {
	if (pse) pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnPaint(HWND hWnd) {
	if (pse) pse->OnPaint(hWnd);
	else {
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hWnd, &ps);
		EndPaint(hWnd, &ps);
	}
}

void ShapeObjectsEditor::StartRectEditor(HWND hWnd){
	if (pse) delete pse;
	pse = new RectEditor();
	currentToolId = IDM_RECT;
	SetWindowText(hWnd, L"Rectangle");
}

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd) {
	if (pse) delete pse;
	currentToolId = IDM_ELLIPSE;
	pse = new EllipseEditor();
	SetWindowText(hWnd, L"Ellipse");
}

void ShapeObjectsEditor::OnInitMenuPopup(HWND hWnd, HMENU hMenu) {
	CheckMenuItem(hMenu, IDM_POINT, MF_BYCOMMAND | MF_UNCHECKED);
	CheckMenuItem(hMenu, IDM_LINE, MF_BYCOMMAND | MF_UNCHECKED);
	CheckMenuItem(hMenu, IDM_RECT, MF_BYCOMMAND | MF_UNCHECKED);
	CheckMenuItem(hMenu, IDM_ELLIPSE, MF_BYCOMMAND | MF_UNCHECKED);
	if (currentToolId != 0) {
		CheckMenuItem(hMenu, currentToolId, MF_BYCOMMAND | MF_CHECKED);
	}
}