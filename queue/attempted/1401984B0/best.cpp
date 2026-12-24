struct D2UIWidgetStrc
{
    unsigned char unk00[0x30];              // 0x00
    D2UIWidgetStrc* pParent;                // 0x30
    unsigned char unk38[0x48];              // 0x38
    float fScale;                           // 0x80
    unsigned char unk84[4];                 // 0x84
};
// Both bodies are here because the original keeps values in registers their code leaves alone.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(D2UIWidgetStrc* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}
// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_1401D87B0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_1401D87B0
{
    Flag_1401D87B0* pFlag;                  // 0x00
};

struct Value_1401D87B0
{
    char unk0x00[0x10];
    Holder_1401D87B0* pHolder;              // 0x10
};

struct Node_1401D87B0
{
    Node_1401D87B0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1401D87B0* pValue;                // 0x10
};

struct Registry_1401D87B0
{
    unsigned long long nBuckets;            // 0x00
    Node_1401D87B0** ppBuckets;             // 0x08
};

extern void* g_0000000141E076B0;   // 0x0000000141E076B0

inline Node_1401D87B0** FindLink_1401D87B0(Registry_1401D87B0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_1401D87B0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_1401D87B0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

// 0x00000001401D87B0
static __declspec(noinline) bool sub_00000001401D87B0()
{
    Registry_1401D87B0* pRegistry = static_cast<Registry_1401D87B0*>(g_0000000141E076B0);
    if (!pRegistry->ppBuckets)
        return false;
    Node_1401D87B0* pNode = *FindLink_1401D87B0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_1401D87B0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}
extern "C" float __cdecl floorf(float fValue);   // 0x00000001415199D8

struct Point_1401984B0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    Point_1401984B0() {}
    Point_1401984B0(int x, int y) : nX(x), nY(y) {}
};

inline Point_1401984B0 operator+(const Point_1401984B0& a, const Point_1401984B0& b) { return Point_1401984B0(a.nX + b.nX, a.nY + b.nY); }
inline Point_1401984B0 AddV(Point_1401984B0 a, Point_1401984B0 b) { return Point_1401984B0(a.nX + b.nX, a.nY + b.nY); }
inline Point_1401984B0 AddL(Point_1401984B0 a, Point_1401984B0 b) { Point_1401984B0 r; r.nX = a.nX + b.nX; r.nY = a.nY + b.nY; return r; }
inline Point_1401984B0 AddE(Point_1401984B0 a, const Point_1401984B0& b) { a.nX += b.nX; a.nY += b.nY; return a; }

inline int Max(int a, int b) { return a > b ? a : b; }
struct PointF_1401984B0 { float x, y; PointF_1401984B0(float fx, float fy) : x(fx), y(fy) {} 
 Point_1401984B0 Floor(float s) const { int nX = (int)floorf(x * s); int nY = (int)floorf(y * s); return Point_1401984B0(nX, nY); } };

struct GridWidget_1401984B0 : D2UIWidgetStrc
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

    __forceinline float GetScale() { return (pParent ? sub_0000000140154A50(pParent) : 1.0f) * fScale; }
    __forceinline int GetRowCount()
    {
        if (bMultiRow && nCells > 4 && !sub_00000001401D87B0())
        {
            int nRows = (nCells + 3) / 4;
            return 1;
        }
        return 1;
    }
    Point_1401984B0 GetCellPosition(long long nIndex);
};

// Where a cell of the four-column grid goes, in scaled pixels; the first row is the bottom one.
// 0x00000001401984B0
Point_1401984B0 GridWidget_1401984B0::GetCellPosition(long long nIndex)
{
    int nCell = (int)nIndex;
    float fScale1 = GetScale();
    Point_1401984B0 tBase((int)((float)nLeft * fScale1), (int)((float)nTop * fScale1));
    int iW = nCellWidth + nGapX, iH = nCellHeight + nGapY;
    float fW = (float)iW, fH = (float)iH;
    float fScale2 = GetScale();
    int nW = (int)floorf(fW * fScale2);
    int nH = (int)floorf(fH * fScale2);
    int nRow = nCell / 4;
    int nColumn = nCell % 4;
    int nRows = 1;
    if (bMultiRow && nCells > 4 && !sub_00000001401D87B0())
    {
        nRows = (nCells + 3) / 4;
        if (nRows <= 1)
            nRows = 1;
    }
    Point_1401984B0 tPos(nColumn * nW, (nRows - nRow - 1) * nH);
    tPos.nX += tBase.nX;
    tPos.nY += tBase.nY;
    return Point_1401984B0(tPos);
}
