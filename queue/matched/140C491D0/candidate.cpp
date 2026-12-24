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
struct Widget
{
    char pad00[0x440];
    Widget* pTarget0x440;                   // 0x440
};
Widget* sub_0000000140156960();   // 0x0000000140156960
struct Owner_140643740;
void sub_0000000140643740(Owner_140643740* pOwner);   // 0x0000000140643740
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0
// iblis: differs the text is handed over as the string this caller builds
void sub_00000001406014D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406014D0
// iblis: differs the text is handed over as the string this caller builds
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
inline const char* Localize_140C491D0(const StringView_1401A9400& tKey) { return static_cast<const char*>(sub_0000000140477D70(&tKey)); }
struct Rule_140C491D0
{
    char pad000[0xA88];
    bool bEnabled;                          // 0xA88
};
struct Panel_140C491D0
{
    char pad000[0x830];
    Rule_140C491D0* pRule;                  // 0x830
};

__forceinline const char* GetText_140C491D0(StringView_1401A9400 tKey)
{
    return Localize_140C491D0(tKey);
}
__forceinline void AddText_140C491D0(Widget* pLegend, int nButton, const char* szText)
{
    sub_00000001406013D0(pLegend, nButton, String_1400357E0(szText, *szText ? strlen(szText) : 0));
}
__forceinline void Add_140C491D0(Widget* pLegend, int nButton, const StringView_1401A9400& tKey)
{
    const char* szText = Localize_140C491D0(tKey);
    sub_00000001406013D0(pLegend, nButton, String_1400357E0(szText, *szText ? strlen(szText) : 0));
}
__forceinline void AddSecond_140C491D0(Widget* pLegend, int nButton, const StringView_1401A9400& tKey)
{
    const char* szText = Localize_140C491D0(tKey);
    sub_00000001406014D0(pLegend, nButton, String_1400357E0(szText, *szText ? strlen(szText) : 0));
}

// Shows what each button does while a rule of the loot filter has the controller's focus.
// 0x0000000140C491D0
void sub_0000000140C491D0(Panel_140C491D0* pPanel)
{
    sub_0000000140643740(reinterpret_cast<Owner_140643740*>(pPanel));
    if (!g_0000000141DCF25F)
        return;
    Widget* pMain = sub_0000000140156960();
    if (!pMain)
        return;
    Widget* pLegend = pMain->pTarget0x440;
    if (!pLegend)
        return;
    AddText_140C491D0(pLegend, 0, pPanel->pRule->bEnabled ? GetText_140C491D0({ "LootFilterDisableRule", 0x15 })
                                                            : GetText_140C491D0({ "LootFilterEnableRule", 0x14 }));
    Add_140C491D0(pLegend, 2, { "LootFilterMoreOptions", 0x15 });
    Add_140C491D0(pLegend, 1, { "EditRule", 8 });
    AddSecond_140C491D0(pLegend, 0xC, { "LootFilterMoveRuleUp", 0x14 });
    AddSecond_140C491D0(pLegend, 0xD, { "LootFilterMoveRuleDown", 0x16 });
}
