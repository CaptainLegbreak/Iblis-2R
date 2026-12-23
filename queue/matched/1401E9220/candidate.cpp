// The gold panel's tooltip: with the mouse on the amount, shows what the button there does; then its children draw theirs.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Point
{
    int x;
    int y;
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Draw();                    // slot 3
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual bool Contains(Point tPoint);    // +0x40
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Rect_140673810
{
    int x;
    int y;
    int w;
    int h;
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
unsigned char sub_00000001401EA0F0(Widget*);   // 0x00000001401EA0F0
// iblis: differs it gives a kind from 0 to 4 back, which this caller switches on
extern Point g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs the mouse position is passed on whole here, both coordinates in one read
struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
 D2UIPointStrc sub_00000001401891A0()const;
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
// 0x00000001401891A0 with its recorded body: the caller keeps a value in r10 across it.
// Returns scaled dimensions from the selected local or parent rectangle.
__declspec(noinline)
// 0x00000001401891A0
D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0()const {auto p=this;float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}
void* sub_00000001401EB9D0(bool bScaled);   // 0x00000001401EB9D0
Widget* sub_00000001401E3850();   // 0x00000001401E3850
struct Style_1406732B0;
extern Style_1406732B0 g_0000000141A883D0;   // 0x0000000141A883D0
void sub_0000000140679B60(Widget* pTooltip, const char* szName, Rect_140673810 tRect, void* pText, const char* szText);   // 0x0000000140679B60

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_1401E9220(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

inline Rect_140673810 GetScreenRect_1401E9220(Widget* pWidget)
{
    Point tPositionBuffer;
    const Point tPosition = *PositionPhysical_140D096B0(reinterpret_cast<Widget_140667CC0*>(pWidget), &tPositionBuffer);
    D2UIPointStrc tSize;
    tSize = reinterpret_cast<const D2UIWidgetStrc*>(pWidget)->sub_00000001401891A0();
    Rect_140673810 tRect = {tPosition.x, tPosition.y, tSize.nX, tSize.nY};
    return tRect;
}
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

// 0x00000001401E9220
void sub_00000001401E9220(Widget* pPanel)
{
    if (!FindTyped_1401E9220<WidgetType, sub_0000000140675C90>(pPanel, "gold_max"))
    {
        Widget* pAmount = FindTyped_1401E9220<WidgetType, sub_0000000140675C90>(pPanel, "gold_amount");
        switch (sub_00000001401EA0F0(pPanel))
        {
        case 2:
        case 3:
        case 4:
            break;
        default:
            if (pAmount && pAmount->Contains(g_0000000141EDADD0))
            {
                Rect_140673810 tRect = GetScreenRect_1401E9220(pAmount);
                const char* szText = static_cast<const char*>(sub_00000001401EB9D0(sub_00000001401EA0F0(pPanel) == 1));
                if (strlen(szText))
                {
                    Widget* pTooltip = sub_00000001401E3850();
                    if (pTooltip)
                        sub_0000000140679B60(pTooltip, szText, tRect, &g_0000000141A883D0, "");
                }
            }
        }
    }
    if (pPanel->visible)
        for (Widget* pChild : *pPanel)
            if (pChild->visible)
                pChild->Draw();
}
