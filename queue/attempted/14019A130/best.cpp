extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// The node's scale times all its ancestors' scales.
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140154A50_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* pNode);

// 0x0000000140154A50
float sub_0000000140154A50(sub_0000000140154A50_Node* pNode)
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

static __declspec(noinline) bool sub_00000001401D87B0();

// 0x00000001401D87B0
bool sub_00000001401D87B0()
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

struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140C87220(Widget*, Point*); // 0x1405F8380

// Which cell: its index, and a second part that is 0.
struct Cell_14019A130
{
    int nIndex;
    int nPart;
    Cell_14019A130(int nFirst, int nSecond) : nIndex(nFirst), nPart(nSecond) {}
};
struct PointF_14019A130 { float x, y; };
inline PointF_14019A130 ToFloat(const Point& t) { return PointF_14019A130{(float)t.x, (float)t.y}; }
inline PointF_14019A130 operator/(const PointF_14019A130& t, float f) { return PointF_14019A130{t.x / f, t.y / f}; }
inline Point ToInt(const PointF_14019A130& t) { return Point{(int)t.x, (int)t.y}; }
inline Point operator+(const Point& a, const Point& b) { return Point{a.x + b.x, a.y + b.y}; }
inline Point operator-(const Point& a, const Point& b) { return Point{a.x - b.x, a.y - b.y}; }

struct Grid_14019A130
{
    char pad000[0x30];
    sub_0000000140154A50_Node* pParent;     // 0x030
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

    Cell_14019A130 sub_000000014019A130(Point tPoint);
};
struct Widget_140198390;
struct sub_00000001401B0790_Object;
int sub_0000000140198390(Widget_140198390* pWidget);   // 0x0000000140198390
int sub_0000000140198410(sub_00000001401B0790_Object* pObj);   // 0x0000000140198410

// How many rows of four cells the grid has.
inline int GetRows(const Grid_14019A130* pGrid)
{
    if (pGrid->bEnabled && pGrid->nLevel > 4 && !sub_00000001401D87B0())
    {
        int n = (pGrid->nLevel + 3) / 4;
        return n <= 1 ? 1 : n;
    }
    return 1;
}

// Finds the cell under a point on the screen, counted from the bottom row; both parts are -1 when there is none.
// 0x000000014019A130
Cell_14019A130 Grid_14019A130::sub_000000014019A130(Point tPoint)
{
    Grid_14019A130* pGrid = this;
    Point tHome;
    const Point& tPos = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pGrid), &tHome);
    const int nDX = tPoint.x - tPos.x;
    const int nDY = tPoint.y - tPos.y;
    const int nTitle = sub_0000000140198390(reinterpret_cast<Widget_140198390*>(pGrid));
    const int nHeight = sub_0000000140198410(reinterpret_cast<sub_00000001401B0790_Object*>(pGrid));
    int nBelow = nDY + nTitle;
    for (int nOnce = 1; nOnce; --nOnce) {}
    nBelow += nHeight;
    const Point tDelta = {nDX, nBelow};
    const float fScale = (pGrid->pParent ? sub_0000000140154A50(pGrid->pParent) : 1.0f) * pGrid->fScale;
    const Point tLocal = ToInt(ToFloat(tDelta) / fScale);
    const Point tCell = {tLocal.x - pGrid->nLeft, tLocal.y - pGrid->nTop};
    const int nX = tCell.x;
    const int nY = tCell.y;
    if (nX < 0 || nY < 0)
        return Cell_14019A130(-1, -1);
    const int nRows = GetRows(pGrid);
    const Point tStep = {pGrid->nGapX + pGrid->nCellWidth, pGrid->nCellHeight + pGrid->nGapY};
    const int nColumn = nX / tStep.x;
    if (nColumn >= 4 || nX % tStep.x >= pGrid->nCellWidth)
        return Cell_14019A130(-1, -1);
    _ReadWriteBarrier();
    const int nRow = nY / tStep.y;
    if (nRow >= nRows || nY % tStep.y >= pGrid->nCellHeight)
        return Cell_14019A130(-1, -1);
    const int nIndex = (nRows - nRow - 1) * 4 + nColumn;
    if (nIndex >= pGrid->nLevel)
        return Cell_14019A130(-1, -1);
    return Cell_14019A130(nIndex, 0);
}
