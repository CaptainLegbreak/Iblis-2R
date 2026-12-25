struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
namespace callee_1405F8000
{
namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;
};

__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}
}
using callee_1405F8000::D2UIPointStrc;
using callee_1405F8000::D2UIRectStrc;
using callee_1405F8000::D2UIWidgetStrc;
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
};
struct Box_140C7DC20 : Widget
{
    char unk0x08[0x80 - 0x08];
    __forceinline D2UIRectStrc GetRect() const
    {
        const D2UIWidgetStrc* pWidget = reinterpret_cast<const D2UIWidgetStrc*>(this);
        if (pWidget->bFitToParent)
        {
            const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }
        return pWidget->tRect;
    }
};
struct Slider_140C7DC20 : Box_140C7DC20
{
    char unk0x80[0x5BC - 0x80];
    int nMinimum;                           // 0x5BC
    int nMaximum;                           // 0x5C0
};
struct Panel_140C7DC20 : Widget
{
    char unk0x008[0x188 - 0x8];
    Widget* pGoldToggle;                    // 0x188
    Slider_140C7DC20* pGoldSlider;          // 0x190
    Widget* pSliderText;                    // 0x198
    Widget* pGoldDescription;               // 0x1A0
    Box_140C7DC20* pSliderWrapper;         // 0x1A8
    int nSliderWidth;                       // 0x1B0
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
void sub_0000000140C8A140(Panel_140C7DC20* pPanel);   // 0x0000000140C8A140
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
WidgetType* sub_0000000140657B40();   // 0x0000000140657B40
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140C7DC20(Panel_140C7DC20* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}
// Looks up the gold filter's child widgets by name, sets the slider's limits and keeps the width of the box around it.
// 0x0000000140C7DC20
void sub_0000000140C7DC20(Panel_140C7DC20* pPanel)
{
    sub_0000000140C8A140(pPanel);
    pPanel->pGoldToggle = FindTyped_140C7DC20<sub_000000014060BB50>(pPanel, "FilterGoldToggle");
    pPanel->pGoldSlider = static_cast<Slider_140C7DC20*>(FindTyped_140C7DC20<sub_0000000140657B40>(pPanel, "GoldSlider"));
    if (pPanel->pGoldSlider)
    {
        pPanel->pGoldSlider->nMinimum = 1;
        pPanel->pGoldSlider->nMaximum = 100000;
    }
    pPanel->pGoldDescription = FindTyped_140C7DC20<sub_00000001406063D0>(pPanel, "GoldDescription");
    pPanel->pSliderText = FindTyped_140C7DC20<sub_00000001406063D0>(pPanel, "SliderText");
    pPanel->pSliderWrapper = static_cast<Box_140C7DC20*>(FindTyped_140C7DC20<sub_00000001405FC760>(pPanel, "GoldSliderWrapper"));
    if (pPanel->pSliderWrapper)
        pPanel->nSliderWidth = pPanel->pSliderWrapper->GetRect().tSize.nX;
}
