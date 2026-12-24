// iblis: std:c++17
#include <cstring>
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_00000001404C3C50(&tKey); }
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// A string made from a text.
struct NewString
{
    char aData[0x28];                       // 0x00

    __forceinline NewString(const char* szText) { sub_000000014005CDA0((String_140035890*)this, szText, *szText ? strlen(szText) : 0); }
    ~NewString();
};
struct StatList;
struct StatRecord;
struct Unit
{
    char pad00[0x88];
    StatList* stats;                       // 0x088
    char pad90[0x12D];
    unsigned char nVersion;                 // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned short g_0000000141D6795D;   // 0x0000000141D6795D
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_00000001401838A0(char* szBuffer, const char* szFormat, ...);   // 0x00000001401838A0
bool sub_0000000140082F30();   // 0x0000000140082F30
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
__forceinline int STATLIST_UnitGetStatValue(const Unit* pUnit, int nStat, unsigned short nLayer)
{
    StatList* const pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* const pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}
template <unsigned long long N> __forceinline void SStrCopy(char (&szDest)[N], const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    nLength = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}
__forceinline int IsHardcore() { return g_0000000141D6795D & 4; }
struct YouDiedModal
{
    NewString GetMessage();
};

// What the modal says when the player died: that it is for good, or what it cost.
// 0x0000000140190CB0
NewString YouDiedModal::GetMessage()
{
    Unit* const player = sub_0000000140073B10(g_PlayerIndex);
    char szText[0x200] = {};
    if (IsHardcore())
        SStrCopy(szText, Localize({ "Harddeathmessage", 16 }));
    else if (player && STATLIST_UnitGetStatValue(player, 0xAF, 0))
    {
        int nLost = STATLIST_UnitGetStatValue(player, 0xAF, 0);
        const char* const szFormat = Localize({ "Deathmessage", 12 });
        sub_00000001401838A0(szText, szFormat, nLost);
    }
    if (sub_0000000140082F30() && !IsHardcore())
    {
        sub_0000000140BC5F20(szText, sizeof(szText), Localize({ "newline", 7 }));
        sub_0000000140BC5F20(szText, sizeof(szText), Localize({ "Deathmessnight", 14 }));
    }
    return NewString(szText);
}
