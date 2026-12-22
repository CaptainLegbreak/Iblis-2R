struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140D096B0(Widget*, Point*);   // 0x0000000140667CC0
struct sub_0000000140189160_Node;
float sub_0000000140189160(sub_0000000140189160_Node* pNode);   // 0x0000000140189160
struct sub_00000001401F2EB0_Object;
int sub_00000001401DAE80(sub_00000001401F2EB0_Object* pObj);   // 0x00000001401DAE80

struct Rect_1401DDE00
{
    Rect_1401DDE00() {}
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Panel_1401DDE00;
Rect_1401DDE00* sub_00000001401F3DB0(Panel_1401DDE00* pThis, Rect_1401DDE00* pRect);   // 0x00000001401F3DB0
Point* sub_00000001401DAF20(Panel_1401DDE00* pThis, Point* pPoint, void* pArg);   // 0x00000001401DAF20

struct Panel_1401DDE00
{
    char pad000[0x30];
    sub_0000000140189160_Node* pParent;     // 0x030
    char pad038[0x80 - 0x38];
    float fScale;                           // 0x080
    char pad084[0x630 - 0x84];
    int nOffsetX;                           // 0x630
    int nOffsetY;                           // 0x634

    Rect_1401DDE00 GetPlacedRect(void* pUnused, void* pArg);
};

// The panel's rectangle placed on screen: its own size, at its anchor plus its physical position plus its offset at
// the widget's total scale, raised by the header height.
// 0x00000001401DDE00
Rect_1401DDE00 Panel_1401DDE00::GetPlacedRect(void* pUnused, void* pArg)
{
    Rect_1401DDE00 tTemp;
    Rect_1401DDE00* pRect = sub_00000001401F3DB0(this, &tTemp);
    int nWidth = pRect->nWidth;
    int nHeight = pRect->nHeight;
    float fScale = (pParent ? sub_0000000140189160(pParent) : 1.0f) * this->fScale;
    int nOffsetX = (int)((float)this->nOffsetX * fScale);
    int nOffsetY = (int)((float)this->nOffsetY * fScale);
    Point tAnchor;
    Point* pAnchor = sub_00000001401DAF20(this, &tAnchor, pArg);
    Point tPosition;
    Point* pPosition = PositionPhysical_140D096B0(reinterpret_cast<Widget*>(this), &tPosition);
    int nX = pAnchor->x + pPosition->x + nOffsetX;
    nOffsetY += pAnchor->y + pPosition->y;
    int nY = nOffsetY - sub_00000001401DAE80(reinterpret_cast<sub_00000001401F2EB0_Object*>(this));
    Rect_1401DDE00 tResult;
    tResult.nX = nX;
    tResult.nY = nY;
    tResult.nWidth = nWidth;
    tResult.nHeight = nHeight;
    return tResult;
}
