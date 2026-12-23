// iblis: std:c++17
#include <string.h>
// The option for scaling the difficulty offline: can only be used in the menus that allow it, and says so in its tooltip.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_00000001404C3C50(&tKey);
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001406C74A0();   // 0x00000001406C74A0
struct UI
{
    char pad00[0xD9];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern int g_0000000141D68240;   // 0x0000000141D68240
struct Box_140D11D40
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
    virtual void SetEnabled(bool bEnabled);   // +0x50
};
struct Option_140D11D40 : Widget
{
    char pad68[0x88 - 0x68];
    String_140035890 tText;                 // 0x88
    char padB0[0x1D90 - 0xB0];
    Box_140D11D40 tBox;                             // 0x1D90

    void SetText(const String_140035890& t) { tText.assign(t.pData, t.nSize); }
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140D11D40(Widget* pPanel, const char* szName)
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

inline bool CanScale_140D11D40()
{
    if (!g_0000000141EF6910 || !g_0000000141EF6910->bD9)
        return false;
    switch (g_0000000141D68240)
    {
    case 0:
    case 5:
    case 7:
        return true;
    }
    return false;
}

// 0x0000000140D11D40
void sub_0000000140D11D40(void*, Widget* pPanel)
{
    Option_140D11D40* pOption = static_cast<Option_140D11D40*>(FindTyped_140D11D40<EnumType_000000014014D5A0, sub_00000001406C74A0>(pPanel, "OfflineDifficultyScaling"));
    if (!pOption)
        return;
    if (CanScale_140D11D40())
    {
        pOption->Refresh();
        pOption->SetText(String_140035890(Localize({ "OptionsMenuOfflineDifficultyScalingTooltip", 42 })));
        pOption->tBox.SetEnabled(true);
    }
    else
    {
        pOption->Reset();
        pOption->SetText(String_140035890(Localize({ "OptionsMenuOfflineDifficultyScalingDisabledTooltip", 50 })));
        pOption->tBox.SetEnabled(false);
    }
}
