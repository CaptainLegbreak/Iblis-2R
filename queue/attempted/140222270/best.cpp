// Places a point inside a widget: the widget's own rectangle, with its position moved by the point scaled by the
// widget's two step sizes (+0x5B8, +0x5BC) and by its total scale (its own times all its ancestors'), rounded.
#include <math.h>
struct Point { int x, y; };
struct Rect_140222270
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};
float sub_0000000140189160(sub_0000000140189160_Node* pNode);   // 0x0000000140189160

struct Widget_140222270
{
    char pad000[0x30];
    sub_0000000140189160_Node* pParent;     // 0x30
    char pad038[0x48];
    float fScale;                           // 0x80
    char pad084[0x5B8 - 0x84];
    int nStepX;                             // 0x5B8
    int nStepY;                             // 0x5BC
};
Rect_140222270* sub_00000001401F3DB0(Widget_140222270* pWidget, Rect_140222270* pRect);   // 0x00000001401F3DB0
Point* PositionPhysical_140D096B0(Widget_140222270* pWidget, Point* pPoint);   // 0x0000000140667CC0

// 0x0000000140222270
Rect_140222270* sub_0000000140222270(Widget_140222270* pWidget, Rect_140222270* pResult, void* pUnused, Point tOffset)
{
    Rect_140222270 tRect;
    Rect_140222270* pRect = sub_00000001401F3DB0(pWidget, &tRect);
    int nWidth = pRect->nWidth;
    int nHeight = pRect->nHeight;
    float fScale = (pWidget->pParent ? sub_0000000140189160(pWidget->pParent) : 1.0f) * pWidget->fScale;
    int nDX = (int)roundf((float)pWidget->nStepX * fScale * (float)tOffset.x);
    int nDY = (int)roundf((float)pWidget->nStepY * fScale * (float)tOffset.y);
    Point* pPos = PositionPhysical_140D096B0(pWidget, &tOffset);
    pResult->nX = pPos->x + nDX;
    pResult->nY = pPos->y + nDY;
    pResult->nWidth = nWidth;
    pResult->nHeight = nHeight;
    return pResult;
}
