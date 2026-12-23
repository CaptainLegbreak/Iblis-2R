extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// The node's scale times all its ancestors' scales.
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

static __declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* pNode);

// 0x0000000140189160
float sub_0000000140189160(sub_0000000140189160_Node* pNode)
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

static __declspec(noinline) bool sub_000000014021BED0();

// 0x000000014021BED0
bool sub_000000014021BED0()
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

struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140D096B0(Widget*, Point*); // 0x140667CC0

// Which cell: its index, and a second part that is 0.
struct Cell_1401DCB60
{
    int nIndex;
    int nPart;
    Cell_1401DCB60(int nFirst, int nSecond) : nIndex(nFirst), nPart(nSecond) {}
};
struct PointF_1401DCB60 { float x, y; };
inline PointF_1401DCB60 ToFloat(const Point& t) { return PointF_1401DCB60{(float)t.x, (float)t.y}; }
inline PointF_1401DCB60 operator/(const PointF_1401DCB60& t, float f) { return PointF_1401DCB60{t.x / f, t.y / f}; }
inline Point ToInt(const PointF_1401DCB60& t) { return Point{(int)t.x, (int)t.y}; }
inline Point operator+(const Point& a, const Point& b) { return Point{a.x + b.x, a.y + b.y}; }
inline Point operator-(const Point& a, const Point& b) { return Point{a.x - b.x, a.y - b.y}; }

struct Grid_1401DCB60
{
    char pad000[0x30];
    sub_0000000140189160_Node* pParent;     // 0x030
    char pad038[0x80 - 0x38];
    float fScale;                           // 0x080
    char pad084[0x5B8 - 0x84];
    int nCellWidth;                         // 0x5B8
    int nCellHeight;                        // 0x5BC
    char pad5C0[0x628 - 0x5C0];
    int nLeft;                              // 0x628
    int nTop;                               // 0x62C
    char pad630[8];
    int nGapX;                              // 0x638
    int nGapY;                              // 0x63C
    char pad640[0x6A0 - 0x640];
    bool bEnabled;                          // 0x6A0
    char pad6A1[3];
    int nLevel;                             // 0x6A4

    Cell_1401DCB60 sub_00000001401DCB60(Point tPoint);
};
struct Widget_1401DAE00;
struct sub_00000001401F2EB0_Object;
int sub_00000001401DAE00(Widget_1401DAE00* pWidget);   // 0x00000001401DAE00
int sub_00000001401DAE80(sub_00000001401F2EB0_Object* pObj);   // 0x00000001401DAE80

// How many rows of four cells the grid has.
inline int GetRows(const Grid_1401DCB60* pGrid)
{
    if (pGrid->bEnabled && pGrid->nLevel > 4 && !sub_000000014021BED0())
    {
        int n = (pGrid->nLevel + 3) / 4;
        return n <= 1 ? 1 : n;
    }
    return 1;
}

// Finds the cell under a point on the screen, counted from the bottom row; both parts are -1 when there is none.
// 0x00000001401DCB60
Cell_1401DCB60 Grid_1401DCB60::sub_00000001401DCB60(Point tPoint)
{
    Grid_1401DCB60* pGrid = this;
    Point tHome;
    const Point& tPos = *PositionPhysical_140D096B0(reinterpret_cast<Widget*>(pGrid), &tHome);
    const int nDX = tPoint.x - tPos.x;
    const int nDY = tPoint.y - tPos.y;
    const int nTitle = sub_00000001401DAE00(reinterpret_cast<Widget_1401DAE00*>(pGrid));
    const int nHeight = sub_00000001401DAE80(reinterpret_cast<sub_00000001401F2EB0_Object*>(pGrid));
    int nBelow = nDY + nTitle;
    for (int nOnce = 1; nOnce; --nOnce) {}
    nBelow += nHeight;
    const Point tDelta = {nDX, nBelow};
    const float fScale = (pGrid->pParent ? sub_0000000140189160(pGrid->pParent) : 1.0f) * pGrid->fScale;
    const Point tLocal = ToInt(ToFloat(tDelta) / fScale);
    const Point tCell = {tLocal.x - pGrid->nLeft, tLocal.y - pGrid->nTop};
    const int nX = tCell.x;
    const int nY = tCell.y;
    if (nX < 0 || nY < 0)
        return Cell_1401DCB60(-1, -1);
    const int nRows = GetRows(pGrid);
    const Point tStep = {pGrid->nGapX + pGrid->nCellWidth, pGrid->nCellHeight + pGrid->nGapY};
    const int nColumn = nX / tStep.x;
    if (nColumn >= 4 || nX % tStep.x >= pGrid->nCellWidth)
        return Cell_1401DCB60(-1, -1);
    _ReadWriteBarrier();
    const int nRow = nY / tStep.y;
    if (nRow >= nRows || nY % tStep.y >= pGrid->nCellHeight)
        return Cell_1401DCB60(-1, -1);
    const int nIndex = (nRows - nRow - 1) * 4 + nColumn;
    if (nIndex >= pGrid->nLevel)
        return Cell_1401DCB60(-1, -1);
    return Cell_1401DCB60(nIndex, 0);
}
