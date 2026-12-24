#include <algorithm>
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 __declspec(noinline)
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
    virtual void OnActivate();              // +0x30
    virtual void OnDeactivate();            // +0x38
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    const char* name;                       // 0x08
    char unk0x10[0x30 - 0x10];
    Widget* pParent;                        // 0x30
    char unk0x38[0x50 - 0x38];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    bool bFitToParent;                      // 0x52
    char unk0x53[5];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x70 - 0x68];
    D2UIRectStrc tRect;                     // 0x70
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename T, WidgetType* (*pfnType)()>
__forceinline T* FindTyped(Widget* pPanel, const char* szName)
{
    if (Widget* pChild = UI_FindDescendantByName(pPanel, szName))
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return static_cast<T*>(pChild);
        }
    }
    return nullptr;
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_0000000140477D70(&tKey); }
struct Point;
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
void sub_00000001405F84D0(Widget* pWidget, Point* pPosition);   // 0x00000001405F84D0
// iblis: differs the same widget and position under this unit's types
struct Size_140660030
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
};
struct Style_140664260;
Size_140660030 sub_0000000140660030(const char* szText, void* pFont, float fScale, const Style_140664260* pStyle);   // 0x0000000140660030

// The parts of D2UI's rectangles that this function uses.
struct Position
{
    int x;
    int y;
};
struct Extent
{
    int nWidth;
    int nHeight;
};
__forceinline Extent Scaled(const Extent& tSize, float fScale)
{
    Extent tResult;
    tResult.nWidth = static_cast<int>(tSize.nWidth / fScale);
    tResult.nHeight = static_cast<int>(tSize.nHeight / fScale);
    return tResult;
}
struct ScreenRect
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;

    __forceinline ScreenRect(int x, int y, int w, int h) : nX(x), nY(y), nWidth(w), nHeight(h) {}
    __forceinline ScreenRect(Position p, Extent s) : nX(p.x), nY(p.y), nWidth(s.nWidth), nHeight(s.nHeight) {}
    __forceinline Position GetPosition() const { const Position t = { nX, nY }; return t; }
    __forceinline Extent GetSize() const { const Extent t = { nWidth, nHeight }; return t; }
};
__forceinline Extent GetScreenSize(const Widget* pWidget)
{
    return reinterpret_cast<const Extent&>(static_cast<const D2UIPointStrc&>(reinterpret_cast<const D2UIWidgetStrc*>(pWidget)->sub_0000000140154A90()));
}
__forceinline float GetScreenScale(const Widget* pWidget)
{
    // non-original: the widget is read through a reference to the local pointer, which settles where the size is loaded
    const D2UIWidgetStrc* pHere = reinterpret_cast<const D2UIWidgetStrc*>(pWidget);
    const D2UIWidgetStrc*& p = pHere;
    return (p->pParent ? sub_0000000140154A50(reinterpret_cast<sub_0000000140154A50_Node*>(p->pParent)) : 1.0f) * p->fScale;
}
__forceinline ScreenRect GetScreenRect(const Widget* pWidget)
{
    Position tOut;
    const Position tPosition = *reinterpret_cast<Position*>(PositionPhysical_140C87220(reinterpret_cast<Widget_1405F8380*>(const_cast<Widget*>(pWidget)), reinterpret_cast<Point*>(&tOut)));
    const Extent tSize = GetScreenSize(pWidget);
    return ScreenRect(tPosition, tSize);
}
__forceinline void SetScreenPosition(Widget* pWidget, const Position& tPosition)
{
    sub_00000001405F84D0(pWidget, reinterpret_cast<Point*>(const_cast<Position*>(&tPosition)));
}
__forceinline void SetScreenSize(Widget* pWidget, Extent tSize)
{
    const Extent tNew = Scaled(tSize, GetScreenScale(pWidget));
    pWidget->tRect.tSize.nX = tNew.nWidth;
    pWidget->tRect.tSize.nY = tNew.nHeight;
}
__forceinline void SetScreenRect(Widget* pWidget, const ScreenRect& tRect)
{
    SetScreenPosition(pWidget, tRect.GetPosition());
    SetScreenSize(pWidget, tRect.GetSize());
}
struct TextBoxWidget : Widget
{
    float fScale;                           // 0x80
    char unk0x84[0xB4 - 0x84];
    char tFont[8];                          // 0xB4
};
struct LootFilterRuleSummaryListItem : Widget
{
    char unk0x080[0x830 - 0x80];
    Widget* m_enabledToggle;                // 0x830
    TextBoxWidget* m_ruleTypeText;          // 0x838
    TextBoxWidget* m_ruleNameText;          // 0x840
    Widget* m_moveRuleUpButton;             // 0x848
    Widget* m_moveRuleDownButton;           // 0x850
    Widget* m_ruleOptionsButton;            // 0x858

    void OnLoaded();
};
__forceinline Size_140660030 MeasureText(TextBoxWidget* pWidget, const char* szName, const Extent& tSize)
{
    const float fScale = GetScreenScale(pWidget);
    void* const pFont = pWidget->tFont;
    return sub_0000000140660030(Localize({ szName, 8 }), pFont, fScale, reinterpret_cast<const Style_140664260*>(&tSize));
}

// Finds the parts of a rule's line, and makes the type's column wide enough for both of its words.
// 0x0000000140C48A10
void LootFilterRuleSummaryListItem::OnLoaded()
{
    m_enabledToggle = FindTyped<Widget, sub_000000014060BB50>(this, "EnableRuleToggle");
    m_ruleTypeText = FindTyped<TextBoxWidget, sub_00000001406063D0>(this, "RuleType");
    m_ruleNameText = FindTyped<TextBoxWidget, sub_00000001406063D0>(this, "RuleName");
    m_moveRuleUpButton = FindTyped<Widget, sub_00000001405FC760>(this, "RuleUpArrow");
    m_moveRuleDownButton = FindTyped<Widget, sub_00000001405FC760>(this, "RuleDownArrow");
    m_ruleOptionsButton = FindTyped<Widget, sub_00000001405FC760>(this, "RuleOptions");
    int nMore;
    {
        TextBoxWidget* const pType = m_ruleTypeText;
        const D2UIPointStrc tTypeExtent = reinterpret_cast<const D2UIWidgetStrc*>(pType)->sub_0000000140154A90();
        const Extent& tTypeSize = reinterpret_cast<const Extent&>(tTypeExtent);
        const Size_140660030 tShow = MeasureText(pType, "ShowRule", tTypeSize);
        const Size_140660030 tHide = MeasureText(m_ruleTypeText, "HideRule", tTypeSize);
        const int nWidth = tShow.nWidth >= tHide.nWidth ? tShow.nWidth : tHide.nWidth;
        if (nWidth <= tTypeSize.nWidth)
            return;
        nMore = nWidth - tTypeSize.nWidth;
        const Extent tNew = { nWidth, tTypeSize.nHeight };
        SetScreenSize(m_ruleTypeText, tNew);
    }
    if (Widget* pDivider = UI_FindDescendantByName(this, "ruleDiv"))
    {
        Position tPosition;
        PositionPhysical_140C87220(reinterpret_cast<Widget_1405F8380*>(pDivider), reinterpret_cast<Point*>(&tPosition));
        const Position tMoved = { tPosition.x + nMore, tPosition.y };
        SetScreenPosition(pDivider, tMoved);
    }
    if (m_ruleNameText)
    {
        TextBoxWidget* const pName = m_ruleNameText;
        const ScreenRect tRect = GetScreenRect(pName);
        SetScreenRect(pName, ScreenRect(tRect.nX + nMore, tRect.nY, tRect.nWidth - nMore, tRect.nHeight));
    }
}
