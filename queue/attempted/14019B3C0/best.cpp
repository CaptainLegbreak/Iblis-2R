struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140C87220(Widget*, Point*);   // 0x00000001405F8380
struct sub_0000000140154A50_Node;
float sub_0000000140154A50(sub_0000000140154A50_Node* pNode);   // 0x0000000140154A50
struct sub_00000001401B0790_Object;
int sub_0000000140198410(sub_00000001401B0790_Object* pObj);   // 0x0000000140198410

struct Rect_14019B3C0
{
    Rect_14019B3C0() {}
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Panel_14019B3C0;
Rect_14019B3C0* sub_00000001401B15D0(Panel_14019B3C0* pThis, Rect_14019B3C0* pRect);   // 0x00000001401B15D0
Point* sub_00000001401984B0(Panel_14019B3C0* pThis, Point* pPoint, void* pArg);   // 0x00000001401984B0

struct Panel_14019B3C0
{
    char pad000[0x30];
    sub_0000000140154A50_Node* pParent;     // 0x030
    char pad038[0x80 - 0x38];
    float fScale;                           // 0x080
    char pad084[0x630 - 0x84];
    int nOffsetX;                           // 0x630
    int nOffsetY;                           // 0x634

    Rect_14019B3C0 GetPlacedRect(void* pUnused, void* pArg);
};

// The panel's rectangle placed on screen: its own size, at its anchor plus its physical position plus its offset at
// the widget's total scale, raised by the header height.
// 0x000000014019B3C0
Rect_14019B3C0 Panel_14019B3C0::GetPlacedRect(void* pUnused, void* pArg)
{
    Rect_14019B3C0 tTemp;
    Rect_14019B3C0* pRect = sub_00000001401B15D0(this, &tTemp);
    int nWidth = pRect->nWidth;
    int nHeight = pRect->nHeight;
    float fScale = (pParent ? sub_0000000140154A50(pParent) : 1.0f) * this->fScale;
    int nOffsetX = (int)((float)this->nOffsetX * fScale);
    int nOffsetY = (int)((float)this->nOffsetY * fScale);
    Point tAnchor;
    Point* pAnchor = sub_00000001401984B0(this, &tAnchor, pArg);
    Point tPosition;
    Point* pPosition = PositionPhysical_140C87220(reinterpret_cast<Widget*>(this), &tPosition);
    int nX = pAnchor->x + pPosition->x + nOffsetX;
    nOffsetY += pAnchor->y + pPosition->y;
    int nY = nOffsetY - sub_0000000140198410(reinterpret_cast<sub_00000001401B0790_Object*>(this));
    Rect_14019B3C0 tResult;
    tResult.nX = nX;
    tResult.nY = nY;
    tResult.nWidth = nWidth;
    tResult.nHeight = nHeight;
    return tResult;
}
