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


extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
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

struct Rect_140673810 { int nX, nY, nWidth, nHeight; };
struct Pair_1406BE250 { int nA, nB; };

// How a tooltip is drawn: the defaults come from its constructor, the caller overrides a few.
struct TipStyle_1406BE250
{
    unsigned char pad000[0x38];
    int n38;                                    // 0x38
    unsigned char pad03C[0xA0 - 0x3C];
    int nColor;                                 // 0xA0
    unsigned char pad0A4[0xD0 - 0xA4];
    bool bD0;                                   // 0xD0
    unsigned char pad0D1[0x13C - 0xD1];
    Pair_1406BE250 t13C;                        // 0x13C
    unsigned char pad144[0x258 - 0x144];
};

// A widget that shows a colored tooltip while it is focused.
struct TipWidget_1406BE250 : Widget
{
    unsigned char pad68[0x20];
    const char* szTip;                          // 0x88
    unsigned long long nTip;                    // 0x90
    unsigned char pad98[0x588 - 0x98];
    int nRed;                                   // 0x588
    int nGreen;                                 // 0x58C
    int nBlue;                                  // 0x590
    unsigned char pad594[4];
    Pair_1406BE250 t598;                        // 0x598
    bool bOnlyWhenIdle;                         // 0x5A0
};

struct Hover_1406B2E40
{
    char pad000[0x178];
    void* pFocus;                               // 0x178
};
struct UI_1406B2E40
{
    char pad000[0xB9];
    bool bB9;                                   // 0xB9
    char pad0BA[0xD0 - 0xBA];
    Hover_1406B2E40* pState;                    // 0xD0
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
Widget* sub_00000001401E3850();   // 0x00000001401E3850
void sub_0000000140679B60(Widget* pTooltip, const char* szName, Rect_140673810 tRect, void* pText, const char* szExtra);   // 0x0000000140679B60
void sub_000000014009A9A0(void* pMember);   // 0x000000014009A9A0
int sub_00000001406D88F0(int nC0, int nC1, int nC2);   // 0x00000001406D88F0

// Shows the widget's tooltip in its own color while it is focused, then updates every visible child through its vtable slot 3.
// 0x00000001406BE250
void sub_00000001406BE250(TipWidget_1406BE250* pWidget)
{
    if (((UI_1406B2E40*)g_0000000141EF6910)->pState->pFocus == pWidget && pWidget->nTip && (!pWidget->bOnlyWhenIdle || ((UI_1406B2E40*)g_0000000141EF6910)->bB9))
    {
        TipStyle_1406BE250 tStyle;
        sub_000000014009A9A0(&tStyle);
        tStyle.t13C = pWidget->t598;
        tStyle.bD0 = false;
        // non-original: the two volatile reads only keep the original's order of the three loads.
        tStyle.nColor = sub_00000001406D88F0(*(volatile int*)&pWidget->nRed, *(volatile int*)&pWidget->nGreen, pWidget->nBlue);
        tStyle.n38 = 1;
        Point tTemp;
        Point tPos = *PositionPhysical_140D096B0((Widget_140667CC0*)pWidget, &tTemp);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)pWidget)->sub_00000001401891A0();
        const char* szTip = pWidget->szTip;
        Rect_140673810 tRect;
        tRect.nX = tPos.x;
        tRect.nY = tPos.y;
        tRect.nWidth = tSize.nX;
        tRect.nHeight = tSize.nY;
        if (strlen(szTip))
        {
            Widget* pTooltip = sub_00000001401E3850();
            if (pTooltip)
                sub_0000000140679B60(pTooltip, szTip, tRect, &tStyle, "");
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
