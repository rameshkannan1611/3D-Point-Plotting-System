#pragma once

struct Point3D
{
	double x, y, z;

	Point3D() :x(0.0f), y(0.0f), z(0.0f) {}
	Point3D(double X, double Y, double Z) :x(X), y(Y), z(Z){}

	Point3D operator-(const Point3D& pt3dPt) const
	{
		return { x - pt3dPt.x, y - pt3dPt.y, z - pt3dPt.z };
	}

	Point3D operator+(const Point3D& pt3dPt) const
	{
		return { x + pt3dPt.x, y + pt3dPt.y, z + pt3dPt.z };
	}

	Point3D operator*(double dVal) const
	{
		return { x * dVal, y * dVal, z * dVal };
	}

	Point3D operator/(double dVal) const
	{
		return { x / dVal, y / dVal, z / dVal };
	}

};

