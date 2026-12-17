#pragma once

#include "Point3D.h"

class PointStruct
{
public:
	PointStruct();
	~PointStruct();
	void SetXYZValue(Point3D xyz);
	void SetRGB(Point3D rgb);
	void SetID(int id);
	Point3D GetXYZValue();
	Point3D GetRGB();
	int GetID();

	Point3D xyz;
	Point3D rgb;
	int id;
};

