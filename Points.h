#ifndef POINTS_H
#define POINTS_H

#include "Colors.h"

template<typename T>
class Point2D
{
public:
	Point2D() :x(0), y(0), w(1), c(Color(0u, 0u, 0u, 0u)) {};
	Point2D(T x, T y) :x(x), y(y), w(1), c(Color(0u, 0u, 0u, 0u)) {};
	Point2D(T x, T y, Color c) :x(x), y(y), w(1), c(c) {};
	Point2D(const Point2D& p) :x(p.x), y(p.y), w(p.w), c(p.c) {};
	Point2D& operator =(const Point2D& p)
	{
		x = p.x;
		y = p.y;
		w = p.w;
		c = p.c;
		return *this;
	}
	~Point2D() = default;
public://演算子のオーバーロード
	friend inline const Point2D operator +(const Point2D& p1, const Point2D& p2) { return Point2D(p1.x + p2.x, p1.y + p2.y); }
	friend inline const Point2D operator -(const Point2D& p1, const Point2D& p2) { return Point2D(p1.x - p2.x, p1.y - p2.y); }
	friend inline const Point2D operator *(const Point2D& p1, T k) { return Point2D(p1.x * k, p1.y * k); }
	friend inline const Point2D operator *(T k, const Point2D& p1) { return Point2D(p1.x * k, p1.y * k); }
	friend inline const Point2D operator /(const Point2D& p1, T k) { return Point2D(p1.x / k, p1.y / k); }
	friend inline const Point2D operator+=(Point2D& p1, const Point2D& p2) { p1 = p1 + p2; return p1; }
	friend inline const Point2D operator-=(Point2D& p1, const Point2D& p2) { p1 = p1 - p2; return p1; }
	friend inline const Point2D operator*=(Point2D& p1, T k) { p1 = p1 * k; return p1; }
	friend inline const Point2D operator/=(Point2D& p1, T k) { p1 = p1 / k; return p1; }
	friend inline const bool	operator==(const Point2D& p1, const Point2D& p2) { return p1.x == p2.x && p1.y == p2.y; }
	friend inline const bool	operator!=(const Point2D& p1, const Point2D& p2) { return !(p1 == p2); }
public:
	T x; //x座標
	T y; //y座標
	T w; //同次座標
	Color c; //色
};

template<class T>
class Point3D :public Point2D<T>
{
public:
	Point3D() : z(0) {};
	Point3D(T x, T y, T z) :Point2D(x, y), z(z) {};
	Point3D(T x, T y, T z, Color c) : Point2D(x, y, c), z(z) {};
	Point3D(Point2D<T> p, T z) : Point2D(p.x, p.y), z(z) {};
	Point3D(const Point3D& p) :Point2D(p.x, p.y, p.c), z(p.z) {};
	Point3D& operator =(const Point3D& p)
	{
		this->x = p.x;
		this->y = p.y;
		this->z = p.z;
		this->w = p.w;
		this->c = p.c;
		return *this;
	}
	~Point3D() = default;
public://演算子のオーバーロード
	friend inline const Point3D operator +(const Point3D& p1, const Point3D& p2) { return Point3D(p1.x + p2.x, p1.y + p2.y, p1.z + p2.z); }
	friend inline const Point3D operator -(const Point3D& p1, const Point3D& p2) { return Point3D(p1.x - p2.x, p1.y - p2.y, p1.z - p2.z); }
	friend inline const Point3D operator *(const Point3D& p1, T k) { return Point3D(p1.x * k, p1.y * k, p1.z * k); }
	friend inline const Point3D operator *(T k, const Point3D& p1) { return Point3D(p1.x * k, p1.y * k, p1.z * k); }
	friend inline const Point3D operator /(const Point3D& p1, T k) { return Point3D(p1.x / k, p1.y / k, p1.z / k); }
	friend inline const Point3D operator+=(Point3D& p1, const Point3D& p2) { p1 = p1 + p2; return p1; }
	friend inline const Point3D operator-=(Point3D& p1, const Point3D& p2) { p1 = p1 - p2; return p1; }
	friend inline const Point3D operator*=(Point3D& p1, T k) { p1 = p1 * k; return p1; }
	friend inline const Point3D operator/=(Point3D& p1, T k) { p1 = p1 / k; return p1; }
	friend inline const bool	operator==(const Point3D& p1, const Point3D& p2) { return p1.x == p2.x && p1.y == p2.y && p1.z == p2.z; }
	friend inline const bool	operator!=(const Point3D& p1, const Point3D& p2) { return !(p1 == p2); }
public:
	T z;//z座標
};

#endif