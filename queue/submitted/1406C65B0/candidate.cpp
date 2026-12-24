// The scrolling text view fits its content to the scroll area's width, and starts its scroll bar at the top or the bottom.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58
    virtual void SetRatio(float fRatio, bool bNotify);   // +0x60

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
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
// Returns scaled dimensions from the selected local or parent rectangle.
__declspec(noinline)
// 0x00000001401891A0
D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0()const {auto p=this;float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}
struct Widget_1406C62C0
{
    char pad0000[0x3590];
    bool bAtEnd;                            // 0x3590
};
extern Widget_1406C62C0* g_0000000141EF6E18;   // 0x0000000141EF6E18
struct Point
{
    int x;
    int y;
};
struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
void sub_0000000140675870();   // 0x0000000140675870
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001406B4FE0();   // 0x00000001406B4FE0
EnumType_000000014014D5A0* sub_0000000140688240();   // 0x0000000140688240
struct Component_0000000140CFA0E0;
struct Target_0000000140CFA0E0;
Target_0000000140CFA0E0* sub_0000000140689120(Component_0000000140CFA0E0* pComponent);   // 0x0000000140689120
struct ScrollController_1406B6360;
void sub_00000001406B6580(ScrollController_1406B6360* pThis, float fRatio, bool bFlag);   // 0x00000001406B6580
struct Scroll_1406C65B0 : Widget
{
    char pad68[0x5C8 - 0x68];
    bool bNotify;                           // 0x5C8
    float fRatio;                           // 0x5CC
    char pad5D0[0x690 - 0x5D0];
    ScrollController_1406B6360* pController;   // 0x690

    __forceinline void SetRatio_1406C65B0(float fNew)
    {
        if (Widget* pTarget = reinterpret_cast<Widget*>(sub_0000000140689120(reinterpret_cast<Component_0000000140CFA0E0*>(this))))
        {
            fRatio = fNew;
            pTarget->SetRatio(fNew, bNotify);
            sub_00000001406B6580(pController, fRatio, false);
        }
    }
};
struct Content_1406C65B0
{
    char pad00[0xD0];
    Widget* pBody;                          // 0xD0
};
struct View_1406C65B0 : Widget
{
    char pad68[0x1A0 - 0x68];
    Content_1406C65B0* pContent;                    // 0x1A0
};
void sub_00000001406C67B0(View_1406C65B0* pView);   // 0x00000001406C67B0

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_1406C65B0(Widget* const& pPanel, const char* szName)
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

inline D2UIRectStrc GetScreenRect_1406C65B0(const void* pWidget)
{
    Point tBuffer;
    const Point tPosition = *PositionPhysical_140D096B0(static_cast<Widget_140667CC0*>(const_cast<void*>(pWidget)), &tBuffer);
    D2UIPointStrc tSize;
    tSize = static_cast<const D2UIWidgetStrc*>(pWidget)->sub_00000001401891A0();
    return D2UIRectStrc(tPosition.x, tPosition.y, tSize.nX, tSize.nY);
}
inline float GetScale_1406C65B0(const Widget* pWidget)
{
    const D2UIWidgetStrc* p = reinterpret_cast<const D2UIWidgetStrc*>(pWidget);
    return (p->pParent ? sub_0000000140189160((sub_0000000140189160_Node*)p->pParent) : 1.0f) * p->fScale;
}
inline D2UIRectStrc GetRect_1406C65B0(const Widget* pWidget)
{
    const D2UIWidgetStrc* p = reinterpret_cast<const D2UIWidgetStrc*>(pWidget);
    D2UIRectStrc tRect;
    if (p->bFitToParent)
    {
        const D2UIRectStrc tParent = p->pParent->GetRect();
        tRect.tSize.nX = tParent.tSize.nX;
        tRect.tSize.nY = tParent.tSize.nY;
    }
    else
        tRect = p->tRect;
    return tRect;
}
inline void SetSize_1406C65B0(Widget* pWidget, int nWidth, int nHeight)
{
    D2UIWidgetStrc* p = reinterpret_cast<D2UIWidgetStrc*>(pWidget);
    p->tRect.tSize.nX = nWidth;
    p->tRect.tSize.nY = nHeight;
}

// 0x00000001406C65B0
void sub_00000001406C65B0(View_1406C65B0* pView)
{
    sub_0000000140675870();
    if (!g_0000000141EF6E18)
        return;
    const int nWidth = static_cast<int>(static_cast<float>(GetScreenRect_1406C65B0(g_0000000141EF6E18).tSize.nX) / GetScale_1406C65B0(pView));
    Widget* pBody = pView->pContent->pBody;
    const int nHeight = GetRect_1406C65B0(pBody).tSize.nY;
    SetSize_1406C65B0(pBody, nWidth, nHeight);
    SetSize_1406C65B0(FindTyped_1406C65B0<EnumType_000000014014D5A0, sub_00000001406B4FE0>(pView->pContent->pBody, "Image"), nWidth, nHeight);
    if (Scroll_1406C65B0* pScroll = static_cast<Scroll_1406C65B0*>(FindTyped_1406C65B0<EnumType_000000014014D5A0, sub_0000000140688240>(pView, "ScrollController")))
    {
        if (!g_0000000141EF6E18->bAtEnd)
            pScroll->SetRatio_1406C65B0(0.0f);
        else
            pScroll->SetRatio_1406C65B0(1.0f);
    }
    sub_00000001406C67B0(pView);
}
