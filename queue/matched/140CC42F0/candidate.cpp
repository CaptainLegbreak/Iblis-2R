// Shows the controller's prompts on the character creation screen.
#include <string.h>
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
    __forceinline String_1400357E0(const String_1400357E0& tOther);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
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
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)
{
    sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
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
EnumType_0000000140122310* sub_0000000140600220();   // 0x0000000140600220
struct Object_140601CB0;
void sub_0000000140601CB0(Object_140601CB0* pLegend);   // 0x0000000140601CB0
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0
// iblis: differs the text is handed over as the string this caller builds
struct UI
{
    char pad00[0xB9];
    bool bEnabled;                             // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned long long g_0000000141C34A08;   // 0x0000000141C34A08
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
inline const char* Localize_140CC42F0(const StringView_1401A9400& tKey) { return static_cast<const char*>(sub_0000000140477D70(&tKey)); }
struct Panel_140CC42F0 : Widget
{
    char pad68[0x194 - 0x68];
    int nState;                             // 0x194
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140CC42F0(Widget* pPanel, const char* szName)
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

inline bool IsTextView_140CC42F0()
{
    if (UI* pUI = g_0000000141E076A8)
        return pUI->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}
__forceinline void Add_140CC42F0(Widget* pLegend, int nButton, const StringView_1401A9400& tKey)
{
    const char* szText = Localize_140CC42F0(tKey);
    sub_00000001406013D0(pLegend, nButton, String_1400357E0(szText, *szText ? strlen(szText) : 0));
}

// 0x0000000140CC42F0
void sub_0000000140CC42F0(Panel_140CC42F0* pPanel)
{
    if (!IsTextView_140CC42F0() || !g_0000000141DCF25F)
        return;
    Widget* pLegend = FindTyped_140CC42F0<EnumType_0000000140122310, sub_0000000140600220>(pPanel, "CharacterCreateLegend");
    if (!pLegend)
        return;
    sub_0000000140601CB0(reinterpret_cast<Object_140601CB0*>(pLegend));
    if (pPanel->nState != 0)
        return;
    if (!g_0000000141C34A08)
    {
        Add_140CC42F0(pLegend, 0, { "ControllerPromptCharacterCreateViewClass", 0x28 });
        Add_140CC42F0(pLegend, 0x17, { "ControllerPromptCharacterCreateReturnToMainMenu", 0x2F });
    }
    else
    {
        Add_140CC42F0(pLegend, 0x17, { "ControllerPromptCharacterCreateChangeClass", 0x2A });
        Add_140CC42F0(pLegend, 2, { "ControllerPromptCharacterCreateGenerateName", 0x2B });
    }
}
