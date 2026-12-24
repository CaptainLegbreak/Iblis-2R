// The widget's content rectangle: its position (0x1401984B0), its size (the two size fields plus the two margins,
// scaled by its total scale and floored), moved up by the two heights 0x140198390 / 0x140198410 with the first
// added to the height, then offset by its physical position.
#include <math.h>
// non-original: local linkage exposes the verified scale helper's register contract (it clobbers only xmm0), as LTCG did.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140154A50
static float sub_0000000140154A50(sub_0000000140154A50_Node* p){return (p->pParent?sub_0000000140154A50(p->pParent):1.0f)*p->fScale;}
}

struct Widget_140199F10
{
    char pad000[0x30];
    sub_0000000140154A50_Node* pParent;     // 0x30
    char pad038[0x48];
    float fScale;                           // 0x80
    char pad084[0x5B8 - 0x84];
    int nWidth;                             // 0x5B8
    int nHeight;                            // 0x5BC
    char pad5C0[0x638 - 0x5C0];
    int nMarginX;                           // 0x638
    int nMarginY;                           // 0x63C
};
D2UIPointStrc* sub_00000001401984B0(Widget_140199F10* pWidget, D2UIPointStrc* pPoint);   // 0x00000001401984B0
int sub_0000000140198390(Widget_140199F10* pWidget);   // 0x0000000140198390
// iblis: differs the same widget, seen through this unit's view
int sub_0000000140198410(Widget_140199F10* pWidget);   // 0x0000000140198410
// iblis: differs the same widget, seen through this unit's view
D2UIPointStrc* PositionPhysical_140C87220(Widget_140199F10* pWidget, D2UIPointStrc* pPoint);   // 0x00000001405F8380
// iblis: differs the same widget, seen through this unit's view

// 0x0000000140199F10
D2UIRectStrc* sub_0000000140199F10(Widget_140199F10* pWidget, D2UIRectStrc* pResult)
{
    D2UIPointStrc tTemp;
    D2UIPointStrc tPosition = *sub_00000001401984B0(pWidget, &tTemp);
    float fWidth = (float)(pWidget->nWidth + pWidget->nMarginX);
    float fHeight = (float)(pWidget->nHeight + pWidget->nMarginY);
    float fScale = (pWidget->pParent ? sub_0000000140154A50(pWidget->pParent) : 1.0f) * pWidget->fScale;
    int nWidth = (int)floorf(fWidth * fScale);
    int nHeight = (int)floorf(fHeight * fScale);
    pResult->tPosition.nX = tPosition.nX;
    pResult->tPosition.nY = tPosition.nY;
    pResult->tSize.nX = nWidth;
    pResult->tSize.nY = nHeight;
    pResult->tPosition.nY = pResult->tPosition.nY - sub_0000000140198390(pWidget) - sub_0000000140198410(pWidget);
    pResult->tSize.nY += sub_0000000140198390(pWidget);
    D2UIPointStrc* pOffset = PositionPhysical_140C87220(pWidget, &tTemp);
    pResult->tPosition.nX += pOffset->nX;
    pResult->tPosition.nY += pOffset->nY;
    return pResult;
}
