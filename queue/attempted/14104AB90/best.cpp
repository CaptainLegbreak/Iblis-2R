
// Clips a convex polygon against the vertical line x = fValue, keeping the side where (x - fValue) * fSide >= 0
// (Sutherland-Hodgman, one edge).

struct PlaceTag_14104AB90 {};
inline void* operator new(unsigned long long, void* pWhere, PlaceTag_14104AB90) noexcept { return pWhere; }
inline void operator delete(void*, void*, PlaceTag_14104AB90) noexcept {}

struct Point_14104AB90
{
    float x;                                    // 0x00
    float y;                                    // 0x04

    Point_14104AB90(float fX, float fY) : x(fX), y(fY) {}
};

// A fixed-capacity list of points kept in raw storage after its count.
struct PointList_14104AB90
{
    unsigned int nCount;                        // 0x00
    unsigned char aStorage[16 * sizeof(Point_14104AB90)];   // 0x04

    Point_14104AB90* Data() { return reinterpret_cast<Point_14104AB90*>((reinterpret_cast<unsigned long long>(aStorage) + 3) & ~3ull); }
    void Push(float fX, float fY) { new (&Data()[nCount++], PlaceTag_14104AB90()) Point_14104AB90(fX, fY); }
    void Push(const Point_14104AB90& tPoint) { new (&Data()[nCount++], PlaceTag_14104AB90()) Point_14104AB90(tPoint); }
};

// 0x000000014104AB90
void sub_000000014104AB90(PointList_14104AB90* pIn, PointList_14104AB90* pOut, float fValue, float fSide)
{
    pOut->nCount = 0;
    if (pIn->nCount == 0)
        return;
    Point_14104AB90* pPoints = pIn->Data();
    unsigned int nPrev = pIn->nCount - 1;
    for (unsigned int i = 0; i < pIn->nCount; ++i)
    {
        unsigned int nLast = nPrev;
        nPrev = i;
        Point_14104AB90& tPrev = pPoints[nLast];
        Point_14104AB90& tCur = pPoints[i];
        bool bPrevIn = (tPrev.x - fValue) * fSide >= 0.0f;
        bool bCurIn = (tCur.x - fValue) * fSide >= 0.0f;
        if ((bPrevIn && !bCurIn) || (!bPrevIn && bCurIn))
            pOut->Push(fValue, (fValue - tPrev.x) / (tCur.x - tPrev.x) * (tCur.y - tPrev.y) + tPrev.y);
        if (bCurIn)
            pOut->Push(tCur);
    }
}
