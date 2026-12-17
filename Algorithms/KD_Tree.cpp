#include "KD_Tree.h"
#include <algorithm>

KD_Tree::KD_Tree(const std::vector<Point3D>& vec3dCludPts) : m_vec3dCludPts(vec3dCludPts)
{
	m_pRoot = nullptr;

	int iNbCludPts = static_cast<int>(m_vec3dCludPts.size());
	std::vector<int> veciPtIndx(iNbCludPts);
	for (int i = 0; i < iNbCludPts; ++i)
	{
		veciPtIndx[i] = i;
	}
	m_pRoot = BuildDataStruct(veciPtIndx, 0);
}
//********************************************************************************************************************************
KD_Tree::~KD_Tree()
{
	Destroy(m_pRoot);
}
//********************************************************************************************************************************
// k nearest neighbors
void KD_Tree::FindTheNearestNeighborPoints(const Point3D& pt3dPt, int iNbNNPts, std::vector<int>& veciNNPtsIndx) const
{
	veciNNPtsIndx.clear();

	std::vector<Heap> vecHeap;
	vecHeap.reserve(iNbNNPts);

	Search(m_pRoot, pt3dPt, iNbNNPts, vecHeap);
	veciNNPtsIndx.reserve(vecHeap.size());
	for (auto& ObjHeap : vecHeap)
	{
		veciNNPtsIndx.push_back(ObjHeap.iPtIndx);
	}
}
//********************************************************************************************************************************
	// Build KD-tree recursively
Node* KD_Tree::BuildDataStruct(std::vector<int>& veciPtIndx, int iDepth)
{
	if (veciPtIndx.empty())
		return nullptr;

	int iAxis = iDepth % 3;
	auto coord = [&](int i)
		{
			const auto& pt3dPt = m_vec3dCludPts[i];
			return iAxis == 0 ? pt3dPt.x : (iAxis == 1 ? pt3dPt.y : pt3dPt.z);
		};

	size_t uillMid = veciPtIndx.size() / 2;
	std::nth_element(veciPtIndx.begin(), veciPtIndx.begin() + uillMid, veciPtIndx.end(),
		[&](int a, int b) { return coord(a) < coord(b); });

	int iBest = veciPtIndx[uillMid];
	Node* pNode = new Node(iBest, iAxis);

	std::vector<int> veciLeftSide(veciPtIndx.begin(), veciPtIndx.begin() + uillMid);
	std::vector<int> veciRightSide(veciPtIndx.begin() + uillMid + 1, veciPtIndx.end());

	pNode->pLeftNode = BuildDataStruct(veciLeftSide, iDepth + 1);
	pNode->pRightNode = BuildDataStruct(veciRightSide, iDepth + 1);

	return pNode;
}
//********************************************************************************************************************************
// Squared distance
double KD_Tree::ComputeSquareDistance(const Point3D& pt3dPtA, const Point3D& pt3dPtB)
{
	double dX = pt3dPtA.x - pt3dPtB.x;
	double dY = pt3dPtA.y - pt3dPtB.y;
	double dZ = pt3dPtA.z - pt3dPtB.z;

	return ((dX * dX) + (dY * dY) + (dZ * dZ));
}
//********************************************************************************************************************************
 // Maintain max-heap of size k
void KD_Tree::tryInsert(int iPtIndx, double dSqDist, int iNbNNPts, std::vector<Heap>& vecHeap) const
{
	if ((int)vecHeap.size() < iNbNNPts)
	{
		vecHeap.push_back({ iPtIndx, dSqDist });
		std::push_heap(vecHeap.begin(), vecHeap.end(),
			[](auto& a, auto& b)
			{ return a.dSqDist < b.dSqDist; });
	}
	else if (dSqDist < vecHeap.front().dSqDist)
	{
		std::pop_heap(vecHeap.begin(), vecHeap.end(),
			[](auto& a, auto& b) { return a.dSqDist < b.dSqDist; });
		vecHeap.back() = { iPtIndx, dSqDist };
		std::push_heap(vecHeap.begin(), vecHeap.end(),
			[](auto& a, auto& b) { return a.dSqDist < b.dSqDist; });
	}
}
//********************************************************************************************************************************
void KD_Tree::Search(Node* pNode, const Point3D& pt3dQPt, int iNbNNPts, std::vector<Heap>& vecHeap) const
{
	if (!pNode)
		return;

	const Point3D& pt3dPPt = m_vec3dCludPts[pNode->iPtIndx];
	double dSqDist = ComputeSquareDistance(pt3dQPt, pt3dPPt);
	tryInsert(pNode->iPtIndx, dSqDist, iNbNNPts, vecHeap);

	double dQV = pNode->iAxis == 0 ? pt3dQPt.x : (pNode->iAxis == 1 ? pt3dQPt.y : pt3dQPt.z);
	double dPV = pNode->iAxis == 0 ? pt3dPPt.x : (pNode->iAxis == 1 ? pt3dPPt.y : pt3dPPt.z);

	Node* pNodeNear = dQV < dPV ? pNode->pLeftNode : pNode->pRightNode;
	Node* pNodeFar = dQV < dPV ? pNode->pRightNode : pNode->pLeftNode;

	Search(pNodeNear, pt3dQPt, iNbNNPts, vecHeap);

	double dDiff = dQV - dPV;
	double dDiffSq = dDiff * dDiff;

	if ((int)vecHeap.size() < iNbNNPts || dDiffSq < vecHeap.front().dSqDist)
		Search(pNodeFar, pt3dQPt, iNbNNPts, vecHeap);
}
//********************************************************************************************************************************
void KD_Tree::Destroy(Node* pNode)
{
	if (!pNode)
		return;
	Destroy(pNode->pLeftNode);
	Destroy(pNode->pRightNode);
	delete pNode;
}
//********************************************************************************************************************************