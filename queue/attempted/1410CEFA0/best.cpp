
// Clips a convex polygon against the horizontal line y = fValue, keeping the side where (y - fValue) * fSide >= 0
// (Sutherland-Hodgman, one edge).

struct PlaceTag_1410CEFA0 {};
inline void* operator new(unsigned long long, void* pWhere, PlaceTag_1410CEFA0) noexcept { return pWhere; }
inline void operator delete(void*, void*, PlaceTag_1410CEFA0) noexcept {}

struct Point_1410CEFA0
{
    float x;                                    // 0x00
    float y;                                    // 0x04

    Point_1410CEFA0(float fX, float fY) : x(fX), y(fY) {}
};

// A fixed-capacity list of points kept in raw storage after its count.
struct PointList_1410CEFA0
{
    unsigned int nCount;                        // 0x00
    unsigned char aStorage[16 * sizeof(Point_1410CEFA0)];   // 0x04

    Point_1410CEFA0* Data() { return reinterpret_cast<Point_1410CEFA0*>((reinterpret_cast<unsigned long long>(aStorage) + 3) & ~3ull); }
    void Push(float fX, float fY) { new (&Data()[nCount++], PlaceTag_1410CEFA0()) Point_1410CEFA0(fX, fY); }
    void Push(const Point_1410CEFA0& tPoint) { new (&Data()[nCount++], PlaceTag_1410CEFA0()) Point_1410CEFA0(tPoint); }
};

// 0x00000001410CEFA0
void sub_00000001410CEFA0(PointList_1410CEFA0* pIn, PointList_1410CEFA0* pOut, float fValue, float fSide)
{
    pOut->nCount = 0;
    if (pIn->nCount == 0)
        return;
    Point_1410CEFA0* pPoints = pIn->Data();
    unsigned int nPrev = pIn->nCount - 1;
    for (unsigned int i = 0; i < pIn->nCount; ++i)
    {
        unsigned int nLast = nPrev;
        nPrev = i;
        Point_1410CEFA0& tPrev = pPoints[nLast];
        Point_1410CEFA0& tCur = pPoints[i];
        bool bPrevIn = (tPrev.y - fValue) * fSide >= 0.0f;
        bool bCurIn = (tCur.y - fValue) * fSide >= 0.0f;
        if (bPrevIn != bCurIn)
        {
            Point_1410CEFA0* pDst = pOut->Data();
            new (&pDst[pOut->nCount++], PlaceTag_1410CEFA0()) Point_1410CEFA0((fValue - tPrev.y) / (tCur.y - tPrev.y) * (tCur.x - tPrev.x) + tPrev.x, fValue);
            if (bCurIn)
                new (&pDst[pOut->nCount++], PlaceTag_1410CEFA0()) Point_1410CEFA0(tCur);
        }
        else if (bPrevIn)
            pOut->Push(tCur);
    }
}
