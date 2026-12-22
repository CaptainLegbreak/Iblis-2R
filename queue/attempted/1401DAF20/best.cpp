struct D2UIWidgetStrc
{
    unsigned char unk00[0x30];              // 0x00
    D2UIWidgetStrc* pParent;                // 0x30
    unsigned char unk38[0x48];              // 0x38
    float fScale;                           // 0x80
    unsigned char unk84[4];                 // 0x84
};
// Both bodies are here because the original keeps values in registers their code leaves alone.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(D2UIWidgetStrc* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}
// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_14021BED0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_14021BED0
{
    Flag_14021BED0* pFlag;                  // 0x00
};

struct Value_14021BED0
{
    char unk0x00[0x10];
    Holder_14021BED0* pHolder;              // 0x10
};

struct Node_14021BED0
{
    Node_14021BED0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_14021BED0* pValue;                // 0x10
};

struct Registry_14021BED0
{
    unsigned long long nBuckets;            // 0x00
    Node_14021BED0** ppBuckets;             // 0x08
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918

inline Node_14021BED0** FindLink_14021BED0(Registry_14021BED0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_14021BED0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_14021BED0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

// 0x000000014021BED0
static __declspec(noinline) bool sub_000000014021BED0()
{
    Registry_14021BED0* pRegistry = static_cast<Registry_14021BED0*>(g_0000000141EF6918);
    if (!pRegistry->ppBuckets)
        return false;
    Node_14021BED0* pNode = *FindLink_14021BED0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_14021BED0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}
extern "C" float __cdecl floorf(float fValue);   // 0x00000001415A8098

struct Point_1401DAF20
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    Point_1401DAF20() {}
    Point_1401DAF20(int x, int y) : nX(x), nY(y) {}
};

inline Point_1401DAF20 operator+(const Point_1401DAF20& a, const Point_1401DAF20& b) { return Point_1401DAF20(a.nX + b.nX, a.nY + b.nY); }
inline Point_1401DAF20 AddV(Point_1401DAF20 a, Point_1401DAF20 b) { return Point_1401DAF20(a.nX + b.nX, a.nY + b.nY); }
inline Point_1401DAF20 AddL(Point_1401DAF20 a, Point_1401DAF20 b) { Point_1401DAF20 r; r.nX = a.nX + b.nX; r.nY = a.nY + b.nY; return r; }
inline Point_1401DAF20 AddE(Point_1401DAF20 a, const Point_1401DAF20& b) { a.nX += b.nX; a.nY += b.nY; return a; }

inline int Max(int a, int b) { return a > b ? a : b; }
struct PointF_1401DAF20 { float x, y; PointF_1401DAF20(float fx, float fy) : x(fx), y(fy) {} 
 Point_1401DAF20 Floor(float s) const { int nX = (int)floorf(x * s); int nY = (int)floorf(y * s); return Point_1401DAF20(nX, nY); } };

struct GridWidget_1401DAF20 : D2UIWidgetStrc
{
    unsigned char unk88[0x530];             // 0x88
    int nCellWidth;                         // 0x5B8
    int nCellHeight;                        // 0x5BC
    unsigned char unk5C0[0x68];             // 0x5C0
    int nLeft;                              // 0x628
    int nTop;                               // 0x62C
    unsigned char unk630[8];                // 0x630
    int nGapX;                              // 0x638
    int nGapY;                              // 0x63C
    unsigned char unk640[0x60];             // 0x640
    bool bMultiRow;                         // 0x6A0
    int nCells;                             // 0x6A4

    __forceinline float GetScale() { return (pParent ? sub_0000000140189160(pParent) : 1.0f) * fScale; }
    __forceinline int GetRowCount()
    {
        if (bMultiRow && nCells > 4 && !sub_000000014021BED0())
        {
            int nRows = (nCells + 3) / 4;
            return 1;
        }
        return 1;
    }
    Point_1401DAF20 GetCellPosition(long long nIndex);
};

// Where a cell of the four-column grid goes, in scaled pixels; the first row is the bottom one.
// 0x00000001401DAF20
Point_1401DAF20 GridWidget_1401DAF20::GetCellPosition(long long nIndex)
{
    int nCell = (int)nIndex;
    float fScale1 = GetScale();
    Point_1401DAF20 tBase((int)((float)nLeft * fScale1), (int)((float)nTop * fScale1));
    int iW = nCellWidth + nGapX, iH = nCellHeight + nGapY;
    float fW = (float)iW, fH = (float)iH;
    float fScale2 = GetScale();
    int nW = (int)floorf(fW * fScale2);
    int nH = (int)floorf(fH * fScale2);
    int nRow = nCell / 4;
    int nColumn = nCell % 4;
    int nRows = 1;
    if (bMultiRow && nCells > 4 && !sub_000000014021BED0())
    {
        nRows = (nCells + 3) / 4;
        if (nRows <= 1)
            nRows = 1;
    }
    Point_1401DAF20 tPos(nColumn * nW, (nRows - nRow - 1) * nH);
    tPos.nX += tBase.nX;
    tPos.nY += tBase.nY;
    return Point_1401DAF20(tPos);
}
