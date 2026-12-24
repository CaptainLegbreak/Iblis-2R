#include <stdlib.h>
// Writes a k-d tree again in depth-first order with its axes renamed or turned round: a leaf is copied; an inner node's
// near child follows it and its first word holds the distance to the far one.
struct Node_14104E340
{
    unsigned int nFlags;                    // 0x00: bit 0 leaf, bits 1-2 axis, the rest the offset of the far child
    float fSplit;                           // 0x04
};
struct Bits_14104E340
{
    unsigned int bLeaf : 1;
    unsigned int nRest : 31;
};
struct Vector3_14104E340
{
    float a[3];
};

// 0x000000014104E340
Node_14104E340* sub_000000014104E340(const Node_14104E340* pNode, Node_14104E340* pOut, const int* pAxes, const Vector3_14104E340* pMin, const Vector3_14104E340* pMax)
{
    Node_14104E340* pNext = pOut + 1;
    if (*(const unsigned char*)pNode & 1)
    {
        *pOut = *pNode;
        return pNext;
    }
    unsigned long long nBits = pNode->nFlags;
    const unsigned long long nIndex = (nBits >> 1) & 3;
    float fSplit = pNode->fSplit;
    const int nMapped = pAxes[nIndex];
    const unsigned int nAxis = abs(nMapped) - 1;
    const unsigned long long nFar = nBits & 0xFFFFFFF8u;
    if (nMapped < 0)
        fSplit = -fSplit;
    Vector3_14104E340 tMin = *pMin;
    Vector3_14104E340 tMax = *pMax;
    const Node_14104E340* pNear = (const Node_14104E340*)((const char*)pNode + (nMapped >= 0 ? 8 : nFar));
    tMax.a[nAxis] = fSplit - tMin.a[nAxis];
    Node_14104E340* pSecond = sub_000000014104E340(pNear, pNext, pAxes, &tMin, &tMax);
    tMin.a[nAxis] = fSplit;
    tMax.a[nAxis] = pMax->a[nAxis] - fSplit;
    const Node_14104E340* pFar = (const Node_14104E340*)((const char*)pNode + (nMapped >= 0 ? nFar : 8));
    Node_14104E340* pEnd = sub_000000014104E340(pFar, pSecond, pAxes, &tMin, &tMax);
    pOut->nFlags = (unsigned int)((char*)pSecond - (char*)pOut) | (nAxis * 2);
    pOut->fSplit = fSplit;
    return pEnd;
}
