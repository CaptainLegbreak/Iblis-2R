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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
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
EnumType_0000000140122310* sub_0000000140657B40();   // 0x0000000140657B40
struct UI
{
    char pad00[0xD9];
    bool bD9;                               // 0xD9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern int g_0000000141C7909C;   // 0x0000000141C7909C
struct Box_140C8F2F0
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
struct Option_140C8F2F0 : Widget
{
    char pad68[0x88 - 0x68];
    String_1400357E0 tText;                 // 0x88
    char padB0[0x1D90 - 0xB0];
    Box_140C8F2F0 tBox;                             // 0x1D90

    void SetText(const String_1400357E0& t) { tText.assign(t.pData, t.nSize); }
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140C8F2F0(Widget* pPanel, const char* szName)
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

inline bool CanScale_140C8F2F0()
{
    if (!g_0000000141E076A8 || !g_0000000141E076A8->bD9)
        return false;
    switch (g_0000000141C7909C)
    {
    case 0:
    case 5:
    case 7:
        return true;
    }
    return false;
}

// 0x0000000140C8F2F0
void sub_0000000140C8F2F0(void*, Widget* pPanel)
{
    Option_140C8F2F0* pOption = static_cast<Option_140C8F2F0*>(FindTyped_140C8F2F0<EnumType_0000000140122310, sub_0000000140657B40>(pPanel, "OfflineDifficultyScaling"));
    if (!pOption)
        return;
    if (CanScale_140C8F2F0())
    {
        pOption->Refresh();
        pOption->SetText(String_1400357E0(Localize({ "OptionsMenuOfflineDifficultyScalingTooltip", 42 })));
        pOption->tBox.SetEnabled(true);
    }
    else
    {
        pOption->Reset();
        pOption->SetText(String_1400357E0(Localize({ "OptionsMenuOfflineDifficultyScalingDisabledTooltip", 50 })));
        pOption->tBox.SetEnabled(false);
    }
}
