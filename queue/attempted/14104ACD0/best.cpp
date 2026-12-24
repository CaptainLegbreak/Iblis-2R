
// Clips a convex polygon against the horizontal line y = fValue, keeping the side where (y - fValue) * fSide >= 0
// (Sutherland-Hodgman, one edge).

struct PlaceTag_14104ACD0 {};
inline void* operator new(unsigned long long, void* pWhere, PlaceTag_14104ACD0) noexcept { return pWhere; }
inline void operator delete(void*, void*, PlaceTag_14104ACD0) noexcept {}

struct Point_14104ACD0
{
    float x;                                    // 0x00
    float y;                                    // 0x04

    Point_14104ACD0(float fX, float fY) : x(fX), y(fY) {}
};

// A fixed-capacity list of points kept in raw storage after its count.
struct PointList_14104ACD0
{
    unsigned int nCount;                        // 0x00
    unsigned char aStorage[16 * sizeof(Point_14104ACD0)];   // 0x04

    Point_14104ACD0* Data() { return reinterpret_cast<Point_14104ACD0*>((reinterpret_cast<unsigned long long>(aStorage) + 3) & ~3ull); }
    void Push(float fX, float fY) { new (&Data()[nCount++], PlaceTag_14104ACD0()) Point_14104ACD0(fX, fY); }
    void Push(const Point_14104ACD0& tPoint) { new (&Data()[nCount++], PlaceTag_14104ACD0()) Point_14104ACD0(tPoint); }
};

// 0x000000014104ACD0
void sub_000000014104ACD0(PointList_14104ACD0* pIn, PointList_14104ACD0* pOut, float fValue, float fSide)
{
    pOut->nCount = 0;
    if (pIn->nCount == 0)
        return;
    Point_14104ACD0* pPoints = pIn->Data();
    unsigned int nPrev = pIn->nCount - 1;
    for (unsigned int i = 0; i < pIn->nCount; ++i)
    {
        unsigned int nLast = nPrev;
        nPrev = i;
        Point_14104ACD0& tPrev = pPoints[nLast];
        Point_14104ACD0& tCur = pPoints[i];
        bool bPrevIn = (tPrev.y - fValue) * fSide >= 0.0f;
        bool bCurIn = (tCur.y - fValue) * fSide >= 0.0f;
        if (bPrevIn != bCurIn)
        {
            Point_14104ACD0* pDst = pOut->Data();
            new (&pDst[pOut->nCount++], PlaceTag_14104ACD0()) Point_14104ACD0((fValue - tPrev.y) / (tCur.y - tPrev.y) * (tCur.x - tPrev.x) + tPrev.x, fValue);
            if (bCurIn)
                new (&pDst[pOut->nCount++], PlaceTag_14104ACD0()) Point_14104ACD0(tCur);
        }
        else if (bPrevIn)
            pOut->Push(tCur);
    }
}
