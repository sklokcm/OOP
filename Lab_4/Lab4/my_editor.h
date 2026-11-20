#pragma once
#include <windows.h>
#include "framework.h"
#include "Resource.h"
#include "shape.h"

class MyEditor {
private:
	Shape **pshape;
	int count;
	int capacity;

	Shape* pCurShape;      

	long xstart, ystart, xend, yend;    
	bool isDrawing;

	UINT currentToolId;

	void AddShape(Shape* pShape);
	void DrawRubberTrace(HWND hWnd);
public:
	MyEditor(void);
	~MyEditor();
	void Start(Shape* pShape, UINT toolId = 0);
	void OnLBdown(HWND);
	void OnLBup(HWND);
	void OnMouseMove(HWND);
	void OnPaint(HWND);
	void OnInitMenuPopup(HWND hWnd, HMENU hMenu);
};



