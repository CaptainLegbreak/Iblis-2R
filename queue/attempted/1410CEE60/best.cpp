
// Clips a convex polygon against the vertical line x = fValue, keeping the side where (x - fValue) * fSide >= 0
// (Sutherland-Hodgman, one edge).

struct PlaceTag_1410CEE60 {};
inline void* operator new(unsigned long long, void* pWhere, PlaceTag_1410CEE60) noexcept { return pWhere; }
inline void operator delete(void*, void*, PlaceTag_1410CEE60) noexcept {}

struct Point_1410CEE60
{
    float x;                                    // 0x00
    float y;                                    // 0x04

    Point_1410CEE60(float fX, float fY) : x(fX), y(fY) {}
};

// A fixed-capacity list of points kept in raw storage after its count.
struct PointList_1410CEE60
{
    unsigned int nCount;                        // 0x00
    unsigned char aStorage[16 * sizeof(Point_1410CEE60)];   // 0x04

    Point_1410CEE60* Data() { return reinterpret_cast<Point_1410CEE60*>((reinterpret_cast<unsigned long long>(aStorage) + 3) & ~3ull); }
    void Push(float fX, float fY) { new (&Data()[nCount++], PlaceTag_1410CEE60()) Point_1410CEE60(fX, fY); }
    void Push(const Point_1410CEE60& tPoint) { new (&Data()[nCount++], PlaceTag_1410CEE60()) Point_1410CEE60(tPoint); }
};

// 0x00000001410CEE60
void sub_00000001410CEE60(PointList_1410CEE60* pIn, PointList_1410CEE60* pOut, float fValue, float fSide)
{
    pOut->nCount = 0;
    if (pIn->nCount == 0)
        return;
    Point_1410CEE60* pPoints = pIn->Data();
    unsigned int nPrev = pIn->nCount - 1;
    for (unsigned int i = 0; i < pIn->nCount; ++i)
    {
        unsigned int nLast = nPrev;
        nPrev = i;
        Point_1410CEE60& tPrev = pPoints[nLast];
        Point_1410CEE60& tCur = pPoints[i];
        bool bPrevIn = (tPrev.x - fValue) * fSide >= 0.0f;
        bool bCurIn = (tCur.x - fValue) * fSide >= 0.0f;
        if ((bPrevIn && !bCurIn) || (!bPrevIn && bCurIn))
            pOut->Push(fValue, (fValue - tPrev.x) / (tCur.x - tPrev.x) * (tCur.y - tPrev.y) + tPrev.y);
        if (bCurIn)
            pOut->Push(tCur);
    }
}
