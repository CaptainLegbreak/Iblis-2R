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
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 D2UIPointStrc sub_0000000140154A90()const;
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
__declspec(noinline)
// 0x0000000140154A90
D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90()const {auto p=this;float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}
struct Widget_1406569E0
{
    char pad0000[0x3590];
    bool bAtEnd;                            // 0x3590
};
extern Widget_1406569E0* g_0000000141E07B48;   // 0x0000000141E07B48
struct Point
{
    int x;
    int y;
};
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
void sub_0000000140605FC0();   // 0x0000000140605FC0
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001406457F0();   // 0x00000001406457F0
EnumType_0000000140122310* sub_0000000140618850();   // 0x0000000140618850
struct Component_0000000140C772C0;
struct Target_0000000140C772C0;
Target_0000000140C772C0* sub_0000000140619730(Component_0000000140C772C0* pComponent);   // 0x0000000140619730
struct ScrollController_140646BB0;
void sub_0000000140646DD0(ScrollController_140646BB0* pThis, float fRatio, bool bFlag);   // 0x0000000140646DD0
struct Scroll_140656CD0 : Widget
{
    char pad68[0x5C8 - 0x68];
    bool bNotify;                           // 0x5C8
    float fRatio;                           // 0x5CC
    char pad5D0[0x690 - 0x5D0];
    ScrollController_140646BB0* pController;   // 0x690

    __forceinline void SetRatio_140656CD0(float fNew)
    {
        if (Widget* pTarget = reinterpret_cast<Widget*>(sub_0000000140619730(reinterpret_cast<Component_0000000140C772C0*>(this))))
        {
            fRatio = fNew;
            pTarget->SetRatio(fNew, bNotify);
            sub_0000000140646DD0(pController, fRatio, false);
        }
    }
};
struct Content_140656CD0
{
    char pad00[0xD0];
    Widget* pBody;                          // 0xD0
};
struct View_140656CD0 : Widget
{
    char pad68[0x1A0 - 0x68];
    Content_140656CD0* pContent;                    // 0x1A0
};
void sub_0000000140656ED0(View_140656CD0* pView);   // 0x0000000140656ED0

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140656CD0(Widget* const& pPanel, const char* szName)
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

inline D2UIRectStrc GetScreenRect_140656CD0(const void* pWidget)
{
    Point tBuffer;
    const Point tPosition = *PositionPhysical_140C87220(static_cast<Widget_1405F8380*>(const_cast<void*>(pWidget)), &tBuffer);
    D2UIPointStrc tSize;
    tSize = static_cast<const D2UIWidgetStrc*>(pWidget)->sub_0000000140154A90();
    return D2UIRectStrc(tPosition.x, tPosition.y, tSize.nX, tSize.nY);
}
inline float GetScale_140656CD0(const Widget* pWidget)
{
    const D2UIWidgetStrc* p = reinterpret_cast<const D2UIWidgetStrc*>(pWidget);
    return (p->pParent ? sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent) : 1.0f) * p->fScale;
}
inline D2UIRectStrc GetRect_140656CD0(const Widget* pWidget)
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
inline void SetSize_140656CD0(Widget* pWidget, int nWidth, int nHeight)
{
    D2UIWidgetStrc* p = reinterpret_cast<D2UIWidgetStrc*>(pWidget);
    p->tRect.tSize.nX = nWidth;
    p->tRect.tSize.nY = nHeight;
}

// 0x0000000140656CD0
void sub_0000000140656CD0(View_140656CD0* pView)
{
    sub_0000000140605FC0();
    if (!g_0000000141E07B48)
        return;
    const int nWidth = static_cast<int>(static_cast<float>(GetScreenRect_140656CD0(g_0000000141E07B48).tSize.nX) / GetScale_140656CD0(pView));
    Widget* pBody = pView->pContent->pBody;
    const int nHeight = GetRect_140656CD0(pBody).tSize.nY;
    SetSize_140656CD0(pBody, nWidth, nHeight);
    SetSize_140656CD0(FindTyped_140656CD0<EnumType_0000000140122310, sub_00000001406457F0>(pView->pContent->pBody, "Image"), nWidth, nHeight);
    if (Scroll_140656CD0* pScroll = static_cast<Scroll_140656CD0*>(FindTyped_140656CD0<EnumType_0000000140122310, sub_0000000140618850>(pView, "ScrollController")))
    {
        if (!g_0000000141E07B48->bAtEnd)
            pScroll->SetRatio_140656CD0(0.0f);
        else
            pScroll->SetRatio_140656CD0(1.0f);
    }
    sub_0000000140656ED0(pView);
}
