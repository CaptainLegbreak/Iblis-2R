// Places a point inside a widget: the widget's own rectangle, with its position moved by the point scaled by the
// widget's two step sizes (+0x5B8, +0x5BC) and by its total scale (its own times all its ancestors'), rounded.
#include <math.h>
// non-original: local linkage exposes the verified scale helper's register contract (it clobbers only xmm0), as LTCG did.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct sub_0000000140189160_Node {char unk0x00[0x30];sub_0000000140189160_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140189160(sub_0000000140189160_Node* p); // 0x0000000140189160
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140189160
static float sub_0000000140189160(sub_0000000140189160_Node* p){return (p->pParent?sub_0000000140189160(p->pParent):1.0f)*p->fScale;}
}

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
D2UIRectStrc* sub_00000001401F3DB0(Widget_140222270* pWidget, D2UIRectStrc* pRect);   // 0x00000001401F3DB0
D2UIPointStrc* PositionPhysical_140D096B0(Widget_140222270* pWidget, D2UIPointStrc* pPoint);   // 0x0000000140667CC0

// 0x0000000140222270
D2UIRectStrc* sub_0000000140222270(Widget_140222270* pWidget, D2UIRectStrc* pResult, void* pUnused, D2UIPointStrc tOffset)
{
    int nOffsetX = tOffset.nX;
    D2UIRectStrc tRect;
    D2UIRectStrc* pRect = sub_00000001401F3DB0(pWidget, &tRect);
    float fOffsetY;
    float fStepX;
    float fStepY;
    fStepY = (float)pWidget->nStepY;
    fStepX = (float)pWidget->nStepX;
    fOffsetY = (float)tOffset.nY;
    int nWidth = pRect->tSize.nX;
    int nHeight = pRect->tSize.nY;
    float fOffsetX = (float)nOffsetX;
    float fScale = (pWidget->pParent ? sub_0000000140189160(pWidget->pParent) : 1.0f) * pWidget->fScale;
    fStepX *= fScale;
    fStepX *= fOffsetX;
    int nDX = (int)roundf(fStepX);
    fStepY *= fScale;
    fStepY *= fOffsetY;
    int nDY = (int)roundf(fStepY);
    D2UIPointStrc* pPos = PositionPhysical_140D096B0(pWidget, &tOffset);
    pResult->tSize.nX = nWidth;
    int nX = pPos->nX + nDX;
    int nY = pPos->nY + nDY;
    pResult->tPosition.nY = nY;
    pResult->tPosition.nX = nX;
    pResult->tSize.nY = nHeight;
    return pResult;
}
