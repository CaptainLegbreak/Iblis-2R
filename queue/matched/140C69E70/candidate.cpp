// The opacity slider of the automap follows the choice beside it: with "Everything" chosen it shows its own value, and the
// text of the choice reads "Custom".
#include <string.h>
inline unsigned long long Length_140C69E70(const char* szText)
{
    return *szText ? strlen(szText) : 0;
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
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Reset();                   // +0xB8
    virtual void Refresh();                 // +0xC0

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct EnumType_0000000140122310;
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
struct Text_140C69E70 : Widget
{
    char pad68[0x88 - 0x68];
    char tText[0x28];                       // 0x88

    void SetText(const char* szText)
    {
        reinterpret_cast<String_1400357E0*>(tText)->assign(szText, Length_140C69E70(szText));
        reinterpret_cast<Panel_140607800*>(this)->sub_0000000140607800();
    }
};
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
EnumType_0000000140122310* sub_0000000140657B40();   // 0x0000000140657B40
WidgetType* sub_0000000140619B60();   // 0x0000000140619B60
struct Name_140C69E70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x28 - 0x10];
};
inline const char* Localize_140C69E70(const StringView_1401A9400& tName)
{
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}
inline int Compare_140C69E70(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long n = nLeft;
    if (nRight < nLeft)
        n = nRight;
    const int nResult = n ? memcmp(pLeft, pRight, n) : 0;
    return nResult ? nResult : static_cast<int>(nLeft - nRight);
}
struct Options_140C69E70 : Widget
{
    char pad68[0x558 - 0x68];
    Name_140C69E70 aOptions[16];                    // 0x558
    char pad7D8[0x7EC - 0x7D8];
    int nSelected;                          // 0x7EC
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140C69E70(Widget* pPanel, const char* szName)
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

// 0x0000000140C69E70
void sub_0000000140C69E70(Widget* pPanel)
{
    Widget* pOpacity = FindTyped_140C69E70<EnumType_0000000140122310, sub_0000000140657B40>(pPanel, "AutomapFadeAllOpacity");
    if (!pOpacity)
        return;
    Options_140C69E70* pFade = static_cast<Options_140C69E70*>(FindTyped_140C69E70<WidgetType, sub_0000000140619B60>(pPanel, "AutomapFade"));
    if (!pFade)
        return;
    const Name_140C69E70& tSelected = pFade->aOptions[pFade->nSelected];
    if (Compare_140C69E70(tSelected.pData, tSelected.nSize, "Everything", 10) == 0)
    {
        Text_140C69E70* pText = static_cast<Text_140C69E70*>(FindTyped_140C69E70<WidgetType, sub_00000001406063D0>(pFade, "CarouselText"));
        pText->SetText(Localize_140C69E70({"Custom", 6}));
        pOpacity->Refresh();
    }
    else
        pOpacity->Reset();
}
