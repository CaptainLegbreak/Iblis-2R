#include <string.h>
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
 __declspec(noinline) D2UIPointStrc sub_00000001401891A0()const;
};
struct sub_0000000140189160_Node {char unk0x00[0x30];sub_0000000140189160_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140189160(sub_0000000140189160_Node* p); // 0x0000000140189160
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140189160
static float sub_0000000140189160(sub_0000000140189160_Node* p){return (p->pParent?sub_0000000140189160(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_1401891A0(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
// 0x00000001401891A0
D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0()const {auto p=this;float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}

struct Point { int x, y; };
struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void update();
    unsigned char pad[73];
    bool visible;
    Widget** begin;
    unsigned long long count;
};

// A widget that shows a tooltip: its text and the tooltip's own data.
struct TipWidget_140673810 : Widget
{
    unsigned char pad68[0x20];
    const char* szTip;                          // 0x88
    unsigned char pad90[0x20];
    unsigned char aTooltip[0x10];               // 0xB0
};

struct Rect_140673810
{
    Rect_140673810(int a, int b, int c, int d) : nA(a), nB(b), nC(c), nD(d) {}
    int nA;                                     // 0x00
    int nB;                                     // 0x04
    int nC;                                     // 0x08
    int nD;                                     // 0x0C
};

struct Manager_140673810
{
    unsigned char pad000[0x178];
    Widget* pFocused;                           // 0x178
    unsigned char pad180[0x10];
    Widget* pHovered;                           // 0x190
};
struct State_140673810
{
    unsigned char pad00[0xD0];
    Manager_140673810* pManager;                // 0xD0
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
Widget* sub_00000001401E3850();   // 0x00000001401E3850
void sub_0000000140679B60(Widget* pTooltip, const char* szName, Rect_140673810 tRect, void* pText, const char* szExtra);   // 0x0000000140679B60

// Shows the widget's tooltip when it is focused or hovered, then updates every visible child through its vtable slot 3.
// 0x0000000140673810
void sub_0000000140673810(TipWidget_140673810* pWidget)
{
    Manager_140673810* pManager = ((State_140673810*)g_0000000141EF6910)->pManager;
    if (pManager->pFocused == pWidget || pManager->pHovered == pWidget)
    {
        Point tFirst;
        Point tPos = *PositionPhysical_140D096B0((Widget_140667CC0*)pWidget, &tFirst);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)pWidget)->sub_00000001401891A0();
        const char* szName = pWidget->szTip;
        Rect_140673810 tRect(tPos.x, tPos.y, tSize.nX, tSize.nY);
        if (strlen(szName))
        {
            Widget* pTooltip = sub_00000001401E3850();
            if (pTooltip)
                sub_0000000140679B60(pTooltip, szName, tRect, pWidget->aTooltip, "");
        }
    }
    if (pWidget->visible)
    {
        Widget** ppEnd = pWidget->begin + pWidget->count;
        for (Widget** ppChild = pWidget->begin; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->visible)
                (*ppChild)->update();
        }
    }
}
