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
    __forceinline String_140035890(const String_140035890& tOther);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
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
__forceinline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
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
EnumType_000000014014D5A0* sub_000000014066FAD0();   // 0x000000014066FAD0
struct Object_140671560;
void sub_0000000140671560(Object_140671560* pLegend);   // 0x0000000140671560
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80
// iblis: differs the text is handed over as the string this caller builds
struct UI
{
    char pad00[0xB9];
    bool bEnabled;                             // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned long long g_0000000141D23C28;   // 0x0000000141D23C28
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
inline const char* Localize_140D48070(const StringView_1401EB9D0& tKey) { return static_cast<const char*>(sub_00000001404C3C50(&tKey)); }
struct Panel_140D48070 : Widget
{
    char pad68[0x194 - 0x68];
    int nState;                             // 0x194
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140D48070(Widget* pPanel, const char* szName)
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

inline bool IsTextView_140D48070()
{
    if (UI* pUI = g_0000000141EF6910)
        return pUI->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}
__forceinline void Add_140D48070(Widget* pLegend, int nButton, const StringView_1401EB9D0& tKey)
{
    const char* szText = Localize_140D48070(tKey);
    sub_0000000140670C80(pLegend, nButton, String_140035890(szText, *szText ? strlen(szText) : 0));
}

// 0x0000000140D48070
void sub_0000000140D48070(Panel_140D48070* pPanel)
{
    if (!IsTextView_140D48070() || !g_0000000141EBE4B7)
        return;
    Widget* pLegend = FindTyped_140D48070<EnumType_000000014014D5A0, sub_000000014066FAD0>(pPanel, "CharacterCreateLegend");
    if (!pLegend)
        return;
    sub_0000000140671560(reinterpret_cast<Object_140671560*>(pLegend));
    if (pPanel->nState != 0)
        return;
    if (!g_0000000141D23C28)
    {
        Add_140D48070(pLegend, 0, { "ControllerPromptCharacterCreateViewClass", 0x28 });
        Add_140D48070(pLegend, 0x17, { "ControllerPromptCharacterCreateReturnToMainMenu", 0x2F });
    }
    else
    {
        Add_140D48070(pLegend, 0x17, { "ControllerPromptCharacterCreateChangeClass", 0x2A });
        Add_140D48070(pLegend, 2, { "ControllerPromptCharacterCreateGenerateName", 0x2B });
    }
}
