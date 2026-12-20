// Walks the quadtree down to the leaf that holds the point. Inner nodes store, per quadrant, the offset from the
// node to its child; a negative entry marks a leaf. Returns the leaf's index.
struct Vec2_00000001410D63D0
{
    float x, y;
};

struct QuadTree_00000001410D63D0
{
    int* pNodes;                        // 0x00
    unsigned long long nNodes;          // 0x08
    Vec2_00000001410D63D0 tMin;         // 0x10
    Vec2_00000001410D63D0 tMax;         // 0x18
};

// 0x00000001410D63D0
unsigned int sub_00000001410D63D0(QuadTree_00000001410D63D0* pThis, const Vec2_00000001410D63D0* pPoint)
{
    unsigned int nNode = 0;
    const int* pNodes = pThis->pNodes;
    float fHalf = 0.5f;
    float fCenterX = 0.5f;
    float fCenterY = 0.5f;
    float fU = (pPoint->x - pThis->tMin.x) / (pThis->tMax.x - pThis->tMin.x);
    float fV = (pPoint->y - pThis->tMin.y) / (pThis->tMax.y - pThis->tMin.y);
    while (pNodes[nNode] >= 0)
    {
        fHalf *= 0.5f;
        int nRight = fU >= fCenterX;
        float fOldY = fCenterY;
        fCenterX += (float)(nRight * 2 - 1) * fHalf;
        fCenterY += (float)(fV >= fCenterY ? 1 : -1) * fHalf;
        nNode += pNodes[nNode + nRight + (fV >= fOldY ? 2 : 0)];
    }
    return nNode;
}
