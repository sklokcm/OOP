#include "framework.h"
#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2) {
	xs1 = x1;
	ys1 = y1;
	xs2 = x2;
	ys2 = y2;
}

void Shape::Get(long& x1, long& y1, long& x2, long& y2) const {
	x1 = xs1;
	y1 = ys1;
	x2 = xs2;
	y2 = ys2;
}

void PointShape::Show(HDC hdc) {
	isSelected
		? SetPixel(hdc, xs1, ys1, RGB(255, 0, 0))
		: SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
}
Shape* PointShape::Clone() const {
	return new PointShape();
}
const wchar_t* PointShape::GetName() const {
	return L"Point";
}

void LineShape::Show(HDC hdc) {
	if (GetROP2(hdc) != R2_NOTXORPEN) {
		HPEN hPen = isSelected
			? CreatePen(PS_SOLID, 2, RGB(255, 0, 0))
			: CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
		MoveToEx(hdc, xs1, ys1, NULL);
		LineTo(hdc, xs2, ys2);
		SelectObject(hdc, hOldPen);
		DeleteObject(hPen);
	}
	else {
		MoveToEx(hdc, xs1, ys1, NULL);
		LineTo(hdc, xs2, ys2);
	}
}
Shape* LineShape::Clone() const {
	return new LineShape();
}
const wchar_t* LineShape::GetName() const {
	return L"Line";
}

void RectShape::Show(HDC hdc) {
	if (GetROP2(hdc) != R2_NOTXORPEN) {
		HPEN hPen = isSelected
			? CreatePen(PS_SOLID, 2, RGB(255, 0, 0))
			: CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		HBRUSH hBrush = isFilled
			? CreateSolidBrush(RGB(0, 255, 255))
			: (HBRUSH)GetStockObject(NULL_BRUSH);
		HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
		HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
		Rectangle(hdc, min(xs1, xs2), min(ys1, ys2), max(xs1, xs2), max(ys1, ys2));
		SelectObject(hdc, hOldPen);
		SelectObject(hdc, hOldBrush);
		DeleteObject(hPen);
		DeleteObject(hBrush);
	}
	else {
		Rectangle(hdc, xs1, ys1, xs2, ys2);
	}
}
Shape* RectShape::Clone() const {
	return new RectShape();
}
const wchar_t* RectShape::GetName() const {
	return L"Rectangle";
}

void EllipseShape::Show(HDC hdc) {
	if (GetROP2(hdc) != R2_NOTXORPEN) {
		HPEN hPen = isSelected
			? CreatePen(PS_SOLID, 2, RGB(255, 0, 0))
			: CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		HBRUSH hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
		HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
		Ellipse(hdc, min(xs1, xs2), min(ys1, ys2), max(xs1, xs2), max(ys1, ys2));
		SelectObject(hdc, hOldPen);
		SelectObject(hdc, hOldBrush);
		DeleteObject(hPen);
		DeleteObject(hBrush);
	}
	else {
		Ellipse(hdc, min(xs1, xs2), min(ys1, ys2), max(xs1, xs2), max(ys1, ys2));
	}
}
Shape* EllipseShape::Clone() const {
	return new EllipseShape();
}
const wchar_t* EllipseShape::GetName() const {
	return L"Ellipse";
}

void LineWithCirclesShape::Show(HDC hdc) {
	const int r = 20;
	long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
	LineShape::Show(hdc);

	Set(x1 - r, y1 - r, x1 + r, y1 + r);
	EllipseShape::Show(hdc);
	Set(x2 - r, y2 - r, x2 + r, y2 + r);
	EllipseShape::Show(hdc);

	Set(x1, y1, x2, y2);
}
Shape* LineWithCirclesShape::Clone() const {
	return new LineWithCirclesShape();
}
const wchar_t* LineWithCirclesShape::GetName() const {
	return L"Line with Circles";
}

void CubeShape::Show(HDC hdc) {
	long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;

	long dx = (x2 - x1) / 4;
	long dy = (y2 - y1) / 4;

	Set(x1, y1 + dy, x2 - dx, y2);
	RectShape::Show(hdc);
	Set(x1 + dx, y1, x2, y2 - dy);
	RectShape::Show(hdc);

	Set(x1, y1 + dy, x1 + dx, y1);
	LineShape::Show(hdc);
	Set(x2 - dx, y1 + dy, x2, y1);
	LineShape::Show(hdc);
	Set(x2 - dx, y2, x2, y2 - dy);
	LineShape::Show(hdc);
	Set(x1, y2, x1 + dx, y2 - dy);
	LineShape::Show(hdc);

	Set(x1, y1, x2, y2);
}

Shape* CubeShape::Clone() const {
	return new CubeShape();
}
const wchar_t* CubeShape::GetName() const {
	return L"Cube";
}