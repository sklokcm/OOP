#pragma once
#include "framework.h"

class Shape {
protected:
	long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	bool isSelected = false;
public:
	virtual ~Shape(){}
	void Set(long x1, long y1, long x2, long y2);
	void Get(long& x1, long& y1, long& x2, long& y2) const; 
	void SetSelected(bool selected) { isSelected = selected; } 

	virtual void Show(HDC hdc)=0;
	virtual Shape* Clone() const = 0;
	virtual const wchar_t* GetName() const = 0; 
};

class PointShape : virtual public Shape {
public:
	virtual void Show(HDC hdc) override;
	virtual const wchar_t* GetName() const override;
	Shape* Clone() const override;
};

class LineShape : virtual public Shape {
public:
	virtual void Show(HDC hdc) override;
	virtual const wchar_t* GetName() const override;
	Shape* Clone() const override;
};

class RectShape : virtual public Shape {
protected:
	bool isFilled;
public:
	RectShape() : isFilled(true) {}
	virtual void Show(HDC hdc) override;
	virtual const wchar_t* GetName() const override;
	Shape* Clone() const override;
};

class EllipseShape : virtual public Shape {
public:
	virtual void Show(HDC hdc) override;
	virtual const wchar_t* GetName() const override;
	Shape* Clone() const override;
};

class LineWithCirclesShape : public LineShape, public EllipseShape {
public:
	virtual void Show(HDC hdc) override;
	virtual const wchar_t* GetName() const override;
	Shape* Clone() const override;
};

class CubeShape : public RectShape, public LineShape {
public:
	CubeShape() { isFilled = false; }
	virtual void Show(HDC hdc) override;
	virtual const wchar_t* GetName() const override;
	Shape* Clone() const override;
};