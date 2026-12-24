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
struct Widget
{
    char pad00[0x440];
    Widget* pTarget0x440;                   // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Owner_1406B2F30;
void sub_00000001406B2F30(Owner_1406B2F30* pOwner);   // 0x00000001406B2F30
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80
// iblis: differs the text is handed over as the string this caller builds
void sub_0000000140670D80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670D80
// iblis: differs the text is handed over as the string this caller builds
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
inline const char* Localize_140CC42C0(const StringView_1401EB9D0& tKey) { return static_cast<const char*>(sub_00000001404C3C50(&tKey)); }
struct Rule_140CC42C0
{
    char pad000[0xA88];
    bool bEnabled;                          // 0xA88
};
struct Panel_140CC42C0
{
    char pad000[0x830];
    Rule_140CC42C0* pRule;                  // 0x830
};

__forceinline const char* GetText_140CC42C0(StringView_1401EB9D0 tKey)
{
    return Localize_140CC42C0(tKey);
}
__forceinline void AddText_140CC42C0(Widget* pLegend, int nButton, const char* szText)
{
    sub_0000000140670C80(pLegend, nButton, String_140035890(szText, *szText ? strlen(szText) : 0));
}
__forceinline void Add_140CC42C0(Widget* pLegend, int nButton, const StringView_1401EB9D0& tKey)
{
    const char* szText = Localize_140CC42C0(tKey);
    sub_0000000140670C80(pLegend, nButton, String_140035890(szText, *szText ? strlen(szText) : 0));
}
__forceinline void AddSecond_140CC42C0(Widget* pLegend, int nButton, const StringView_1401EB9D0& tKey)
{
    const char* szText = Localize_140CC42C0(tKey);
    sub_0000000140670D80(pLegend, nButton, String_140035890(szText, *szText ? strlen(szText) : 0));
}

// Shows what each button does while a rule of the loot filter has the controller's focus.
// 0x0000000140CC42C0
void sub_0000000140CC42C0(Panel_140CC42C0* pPanel)
{
    sub_00000001406B2F30(reinterpret_cast<Owner_1406B2F30*>(pPanel));
    if (!g_0000000141EBE4B7)
        return;
    Widget* pMain = sub_000000014018B0C0();
    if (!pMain)
        return;
    Widget* pLegend = pMain->pTarget0x440;
    if (!pLegend)
        return;
    AddText_140CC42C0(pLegend, 0, pPanel->pRule->bEnabled ? GetText_140CC42C0({ "LootFilterDisableRule", 0x15 })
                                                            : GetText_140CC42C0({ "LootFilterEnableRule", 0x14 }));
    Add_140CC42C0(pLegend, 2, { "LootFilterMoreOptions", 0x15 });
    Add_140CC42C0(pLegend, 1, { "EditRule", 8 });
    AddSecond_140CC42C0(pLegend, 0xC, { "LootFilterMoveRuleUp", 0x14 });
    AddSecond_140CC42C0(pLegend, 0xD, { "LootFilterMoveRuleDown", 0x16 });
}
