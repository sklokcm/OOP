#pragma once
#include <windows.h>
#include "framework.h"
#include <commdlg.h>
#include <cstdio>
#include <cwchar>
#include "Resource.h"
#include "shape.h"

class ShapeObserver {
public:
	virtual ~ShapeObserver() {}
	virtual void OnShapeAdded(const Shape* pShape) = 0;
	virtual void OnShapesCleared() = 0;
};

class MyEditor {
private:
	Shape **pshape;
	int count;
	int capacity;
	int selectedIndex = -1;

	Shape* pCurShape;      

	long xstart, ystart, xend, yend;    
	bool isDrawing;

	UINT currentToolId;

	HWND hMainWnd = nullptr; 
	ShapeObserver* observer = nullptr; 

	void AddShape(Shape* pShape);
	void DrawRubberTrace(HWND hWnd);

	void Clear();
	Shape* CreateShapeByName(const wchar_t* name);

	MyEditor(void); 
	~MyEditor();

	MyEditor(const MyEditor&) = delete; 
	MyEditor& operator = (const MyEditor&) = delete;
public:
	static MyEditor& getInstance();

	void SetObserver(ShapeObserver* obs) { observer = obs; }

	void Start(Shape* pShape, UINT toolId = 0);
	void OnLBdown(HWND);
	void OnLBup(HWND);
	void OnMouseMove(HWND);
	void OnPaint(HWND);
	void OnInitMenuPopup(HWND hWnd, HMENU hMenu);

	void SelectShape(int index);
	void DeleteShape(int index);

	void Save();
	void Load(HWND hWnd);
};



