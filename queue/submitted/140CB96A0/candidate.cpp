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
struct Widget;
Point* PositionPhysical_140D096B0(Widget*, Point*); // 0x140667CC0
struct Rect_140673810 { int nX, nY, nWidth, nHeight; };
Widget* sub_00000001401E3850();   // 0x00000001401E3850
void sub_0000000140679B60(Widget* pTooltip, const char* szName, Rect_140673810 tRect, void* pText, const char* szExtra);   // 0x0000000140679B60
struct TipWidget_140673810;
void sub_0000000140673810(TipWidget_140673810* pWidget);   // 0x0000000140673810
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Hover_140CB96A0
{
    char pad000[0x178];
    void* pFocus;                           // 0x178
    char pad180[0x190 - 0x180];
    void* pHover;                           // 0x190
};
struct UI_140CB96A0
{
    char pad000[0xD0];
    Hover_140CB96A0* pState;                // 0xD0
};
extern UI_140CB96A0* g_0000000141EF6910;   // 0x0000000141EF6910
// iblis: differs only the UI fields this unit reads, the focus and hover widgets under +0xD0

struct Part_140CB96A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();
};

struct TipButton_140CB96A0
{
    char pad000[0x558];
    Part_140CB96A0 tPart;                   // 0x558
    char pad560[0x698 - 0x560];
    const char* szTip;                      // 0x698
    char pad6A0[0x6C0 - 0x6A0];
    char tTipText[0x28];                    // 0x6C0

    void Update();
};

// 0x0000000140CB96A0
void TipButton_140CB96A0::Update()
{
    sub_0000000140673810((TipWidget_140673810*)this);
    tPart.Refresh();
    Hover_140CB96A0* pState = g_0000000141EF6910->pState;
    if (pState->pHover == this || pState->pFocus == this)
    {
        Point tTemp;
        Point tPos = *PositionPhysical_140D096B0((Widget*)this, &tTemp);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)this)->sub_00000001401891A0();
        Rect_140673810 tRect;
        tRect.nX = tPos.x;
        tRect.nY = tPos.y;
        tRect.nWidth = tSize.nX;
        tRect.nHeight = tSize.nY;
        const char* szText = szTip;
        if (strlen(szText))
        {
            Widget* pTooltip = sub_00000001401E3850();
            if (pTooltip)
                sub_0000000140679B60(pTooltip, szText, tRect, tTipText, g_00000001415F6C40);
        }
    }
}
