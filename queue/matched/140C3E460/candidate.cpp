// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 __declspec(noinline) D2UIPointStrc sub_0000000140154A90()const;
};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140154A50
static float sub_0000000140154A50(sub_0000000140154A50_Node* p){return (p->pParent?sub_0000000140154A50(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_140154A90(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
// 0x0000000140154A90
D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90()const {auto p=this;float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}

extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct Point { int x, y; };
struct Widget;
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
struct Rect_140603F60 { int nX, nY, nWidth, nHeight; };
Widget* sub_00000001401A0FC0();   // 0x00000001401A0FC0
void sub_000000014060A1C0(Widget* pTooltip, const char* szName, Rect_140603F60 tRect, void* pText, const char* szExtra);   // 0x000000014060A1C0
struct TipWidget_140603F60;
void sub_0000000140603F60(TipWidget_140603F60* pWidget);   // 0x0000000140603F60

struct Hover_140C3E460
{
    char pad000[0x178];
    void* pFocus;                           // 0x178
    char pad180[0x190 - 0x180];
    void* pHover;                           // 0x190
};
struct UI_140C3E460
{
    char pad000[0xD0];
    Hover_140C3E460* pState;                // 0xD0
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Part_140C3E460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Refresh();
};

struct TipButton_140C3E460
{
    char pad000[0x558];
    Part_140C3E460 tPart;                   // 0x558
    char pad560[0x698 - 0x560];
    const char* szTip;                      // 0x698
    char pad6A0[0x6C0 - 0x6A0];
    char tTipText[0x28];                    // 0x6C0

    void Update();
};

// 0x0000000140C3E460
void TipButton_140C3E460::Update()
{
    sub_0000000140603F60((TipWidget_140603F60*)this);
    tPart.Refresh();
    Hover_140C3E460* pState = ((UI_140C3E460*)g_0000000141E076A8)->pState;
    if (pState->pHover == this || pState->pFocus == this)
    {
        Point tTemp;
        Point tPos = *PositionPhysical_140C87220((Widget_1405F8380*)((Widget*)this), &tTemp);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)this)->sub_0000000140154A90();
        Rect_140603F60 tRect;
        tRect.nX = tPos.x;
        tRect.nY = tPos.y;
        tRect.nWidth = tSize.nX;
        tRect.nHeight = tSize.nY;
        const char* szText = szTip;
        if (strlen(szText))
        {
            Widget* pTooltip = sub_00000001401A0FC0();
            if (pTooltip)
                sub_000000014060A1C0(pTooltip, szText, tRect, tTipText, "");
        }
    }
}
