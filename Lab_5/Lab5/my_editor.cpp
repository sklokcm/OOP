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

MyEditor& MyEditor::getInstance() {
	static MyEditor instance;
	return instance;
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
		if (observer) {
			observer->OnShapeAdded(pShape);
		}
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
	selectedIndex = -1;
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
	hMainWnd = hWnd;

	if (!pCurShape) return;
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hWnd, &ps);

	for (int i = 0; i < count; i++) {
		if (pshape[i]) {
			pshape[i]->SetSelected(i == selectedIndex);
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

void MyEditor::SelectShape(int index) {
	selectedIndex = index;
	InvalidateRect(hMainWnd, nullptr, TRUE);
}

void MyEditor::DeleteShape(int index) {
	if (index < 0) return;
	delete pshape[index];
	for (int i = index; i<count-1; i++) {
		pshape[i] = pshape[i+1];
	}
	pshape[--count] = nullptr;
	if (selectedIndex == index) {
		selectedIndex = -1;
	}
	else if (selectedIndex > index) {
		--selectedIndex;
	}
	InvalidateRect(hMainWnd, nullptr, TRUE);
}


void MyEditor::Clear() {
	for (int i = 0; i < count; ++i) {
		delete pshape[i];
		pshape[i] = nullptr;
	}
	count = 0;
	selectedIndex = -1;
	observer->OnShapesCleared();
}

Shape* MyEditor::CreateShapeByName(const wchar_t* name) {
	if (wcscmp(name, L"Point") == 0)             return new PointShape();
	if (wcscmp(name, L"Line") == 0)              return new LineShape();
	if (wcscmp(name, L"Rectangle") == 0)        return new RectShape();
	if (wcscmp(name, L"Ellipse") == 0)              return new EllipseShape();
	if (wcscmp(name, L"Line with Circles") == 0) return new LineWithCirclesShape();
	if (wcscmp(name, L"Cube") == 0)        return new CubeShape();
	return nullptr;
}

void MyEditor::Save() {
	wchar_t fileName[MAX_PATH] = L"";
	OPENFILENAME ofn = { 0 };
	ofn.lStructSize = sizeof(ofn);
	ofn.lpstrFile = fileName;
	ofn.lpstrDefExt = L"txt";
	ofn.nMaxFile = MAX_PATH;

	if (!GetSaveFileNameW(&ofn)) return;

	FILE* f = nullptr;
	if (_wfopen_s(&f, fileName, L"wt, ccs=UTF-8") == 0 && f != nullptr) {
		fwprintf(f, L"Name\tx1\ty1\tx2\ty2\n");

		for (int i = 0; i < count; i++) {
			if (pshape[i]) {
				long x1, y1, x2, y2;
				pshape[i]->Get(x1, y1, x2, y2);
				fwprintf(f, L"%s\t%ld\t%ld\t%ld\t%ld\n",
					pshape[i]->GetName(), x1, y1, x2, y2);
			}
		}
		fclose(f);
	}

}

void MyEditor::Load(HWND hWnd) {
	wchar_t fileName[MAX_PATH] = L"";
	OPENFILENAME ofn = { 0 };
	ofn.lStructSize = sizeof(ofn);
	ofn.lpstrFile = fileName;
	ofn.lpstrDefExt = L"txt";
	ofn.nMaxFile = MAX_PATH;

	if (!GetOpenFileNameW(&ofn)) return;

	FILE* f = nullptr;
	if (_wfopen_s(&f, fileName, L"rt, ccs=UTF-8") == 0 && f != nullptr) {
		Clear();
		wchar_t line[256];
		wchar_t name[64];
		long x1, y1, x2, y2;
		while (fgetws(line, _countof(line), f)) {
			if (swscanf_s(line, L"%63[^\t]\t%ld\t%ld\t%ld\t%ld",
				name, (unsigned)_countof(name), &x1, &y1, &x2, &y2) == 5) {
				Shape* pShape = CreateShapeByName(name);
				if (pShape) {
					pShape->Set(x1, y1, x2, y2);
					AddShape(pShape);
				}
			}
		}
		fclose(f);
		InvalidateRect(hWnd, nullptr, TRUE);
	}
}