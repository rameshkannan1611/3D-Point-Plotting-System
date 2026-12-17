#pragma once

#include <vector>
#include "Point3D.h"

struct Node
{
	int iPtIndx;
	int iAxis;
	Node* pLeftNode;
	Node* pRightNode;
	Node(int i, int a) : iPtIndx(i), iAxis(a), pLeftNode(nullptr), pRightNode(nullptr) {}
};

struct Heap
{
	int iPtIndx;
	double dSqDist;
};

class KD_Tree
{
public:
	KD_Tree(const std::vector<Point3D>& vecpt3dPts);
	~KD_Tree();

	// k nearest neighbors
	void FindTheNearestNeighborPoints(const Point3D& pt3dPt, int iNbNNPts, std::vector<int>& veciNNPtsIndx) const;

private:

	Node* m_pRoot;
	const std::vector<Point3D>& m_vec3dCludPts;

	// Build KD-tree recursively
	Node* BuildDataStruct(std::vector<int>& veciPtIndx, int iDepth);

	// Squared distance
	static double ComputeSquareDistance(const Point3D& pt3dPtA, const Point3D& pt3dPtB);

	// Maintain max-heap of size k
	void tryInsert(int iPtIndx, double dSqDist, int iNbNNPts, std::vector<Heap>& vecHeap) const;

	// Recursive search
	void Search(Node* pNode, const Point3D& pt3dSrchPt, int iNbNNPts, std::vector<Heap>& vecHeap) const;

	void Destroy(Node* pNode);
};
