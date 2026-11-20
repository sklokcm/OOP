#pragma once
#include "framework.h"

class Shape {
protected:
	long xs1 =0, ys1 =0, xs2 =0, ys2 =0;
public:
	virtual ~Shape(){}
	void Set(long x1, long y1, long x2, long y2);
	virtual void Show(HDC hdc)=0;
	virtual Shape* Clone() const = 0;
};

class PointShape : virtual public Shape {
public:
	virtual void Show(HDC hdc) override;
	Shape* Clone() const override;
};

class LineShape : virtual public Shape {
public:
	virtual void Show(HDC hdc) override;
	Shape* Clone() const override;
};

class RectShape : virtual public Shape {
protected:
	bool isFilled;
public:
	RectShape() : isFilled(true) {}
	virtual void Show(HDC hdc) override;
	Shape* Clone() const override;
};

class EllipseShape : virtual public Shape {
public:
	virtual void Show(HDC hdc) override;
	Shape* Clone() const override;
};

class LineWithCircles : public LineShape, public EllipseShape {
public:
	virtual void Show(HDC hdc) override;
	Shape* Clone() const override;
};

class CubeShape : public RectShape, public LineShape {
public:
	CubeShape() { isFilled = false; }
	virtual void Show(HDC hdc) override;
	Shape* Clone() const override;
};