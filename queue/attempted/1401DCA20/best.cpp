#include <math.h>
struct FPoint_1401DCA20
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    __forceinline FPoint_1401DCA20(float x, float y) : fX(x), fY(y) {}
    __forceinline FPoint_1401DCA20 Scaled(float f) const { return FPoint_1401DCA20(fX * f, fY * f); }
};
struct Point_1401DCA20
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    __forceinline Point_1401DCA20() : nX(0), nY(0) {}
    __forceinline Point_1401DCA20(int x, int y) : nX(x), nY(y) {}
};
static __forceinline Point_1401DCA20 operator-(const Point_1401DCA20& a, int n) { return Point_1401DCA20(a.nX - n, a.nY - n); }
static __forceinline Point_1401DCA20 operator+(const Point_1401DCA20& a, const Point_1401DCA20& b) { return Point_1401DCA20(a.nX + b.nX, a.nY + b.nY); }
static __forceinline FPoint_1401DCA20 ToFloat(const Point_1401DCA20& a) { const float x = (float)a.nX; const float y = (float)a.nY; return FPoint_1401DCA20(x, y); }
static __forceinline FPoint_1401DCA20 operator*(const FPoint_1401DCA20& a, float f) { const float x = a.fX * f; const float y = a.fY * f; return FPoint_1401DCA20(x, y); }
static __forceinline FPoint_1401DCA20 operator*(const FPoint_1401DCA20& a, const FPoint_1401DCA20& b) { const float x = a.fX * b.fX; const float y = a.fY * b.fY; return FPoint_1401DCA20(x, y); }
static __forceinline Point_1401DCA20 Round(const FPoint_1401DCA20& a) { const int x = (int)roundf(a.fX); const int y = (int)roundf(a.fY); return Point_1401DCA20(x, y); }
struct Rect_1401DCA20
{
    Point_1401DCA20 tPos;                   // 0x00
    Point_1401DCA20 tSize;                  // 0x08
    __forceinline Rect_1401DCA20() {}
    __forceinline const Point_1401DCA20& GetPos() const { return tPos; }
    __forceinline void SetPos(const Point_1401DCA20& t) { tPos = t; }
    __forceinline void Move(const Point_1401DCA20& t) { tPos.nX += t.nX; tPos.nY += t.nY; }
};
// The node's scale times all its ancestors' scales.
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];                     // 0x00
    sub_0000000140154A50_Node* pParent;     // 0x30
    char unk0x38[0x48];                     // 0x38
    float fScale;                           // 0x80
};
// Verified body, kept in this unit so that the compiler knows which registers it leaves alone.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}
class Widget_1401DCA20
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual Rect_1401DCA20 GetRect(Point_1401DCA20 tScale, Point_1401DCA20 tCell);   // +0xF0
    unsigned char pad008[0x28];
    sub_0000000140154A50_Node* pParent;                // 0x30
    unsigned char pad038[0x48];
    float fScale;                           // 0x80
    unsigned char pad084[0x534];
    Point_1401DCA20 tCellSize;              // 0x5B8

    Point_1401DCA20 sub_00000001401DFA10();   // 0x00000001401DFA10
    __forceinline float GetWorldScale() const { return (pParent ? sub_0000000140154A50(pParent) : 1.0f) * fScale; }
    __forceinline FPoint_1401DCA20 GetScaledCellSize() const { const FPoint_1401DCA20 t = ToFloat(tCellSize); return t * GetWorldScale(); }
    Rect_1401DCA20 sub_00000001401DCA20(Point_1401DCA20 tCell);
};

// The rectangle of a cell of the grid, moved by half of the item's own size; empty when there is no cell.
// 0x00000001401DCA20
Rect_1401DCA20 Widget_1401DCA20::sub_00000001401DCA20(Point_1401DCA20 tCell)
{
    Rect_1401DCA20 tResult;
    if (tCell.nX != -1 && tCell.nY != -1)
    {
        tResult = GetRect(Point_1401DCA20(1, 1), tCell);
        const Point_1401DCA20 tLast = sub_00000001401DFA10() - 1;
        FPoint_1401DCA20 tSize = ToFloat(tCellSize);
        const FPoint_1401DCA20 tHalf = ToFloat(tLast).Scaled(0.5f);
        const float fWorld = GetWorldScale();
        tSize.fX *= fWorld; tSize.fX *= tHalf.fX;
        const int nX = (int)roundf(tSize.fX);
        tSize.fY *= fWorld; tSize.fY *= tHalf.fY;
        const int nY = (int)roundf(tSize.fY);
        tResult.Move(Point_1401DCA20(nX, nY));
    }
    return tResult;
}
