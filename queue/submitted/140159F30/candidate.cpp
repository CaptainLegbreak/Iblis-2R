// iblis: std:c++17
#include <cstring>
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_0000000140477D70(&tKey); }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// A string made from a text.
struct NewString
{
    char aData[0x28];                       // 0x00

    __forceinline NewString(const char* szText) { sub_000000014005CDB0((String_1400357E0*)this, szText, *szText ? strlen(szText) : 0); }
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
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned short g_0000000141C7874C;   // 0x0000000141C7874C
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_000000014014EF40(char* szBuffer, const char* szFormat, ...);   // 0x000000014014EF40
extern unsigned char g_0000000141C79044;   // 0x0000000141C79044
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
__forceinline int STATLIST_UnitGetStatValue(const Unit* pUnit, int nStat, unsigned short nLayer)
{
    StatList* const pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* const pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}
template <unsigned long long N> __forceinline void SStrCopy(char (&szDest)[N], const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    nLength = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}
__forceinline int IsHardcore() { return g_0000000141C7874C & 4; }
struct YouDiedModal
{
    NewString GetMessage();
};

// What the modal says when the player died: that it is for good, or what it cost.
// 0x0000000140159F30
NewString YouDiedModal::GetMessage()
{
    Unit* const player = sub_000000014006B290(g_PlayerIndex);
    char szText[0x200] = {};
    if (IsHardcore())
        SStrCopy(szText, Localize({ "Harddeathmessage", 16 }));
    else if (player && STATLIST_UnitGetStatValue(player, 0xAF, 0))
    {
        int nLost = STATLIST_UnitGetStatValue(player, 0xAF, 0);
        const char* const szFormat = Localize({ "Deathmessage", 12 });
        sub_000000014014EF40(szText, szFormat, nLost);
    }
    if (g_0000000141C79044 > 0 && !IsHardcore())
    {
        sub_0000000140B4BB80(szText, sizeof(szText), Localize({ "newline", 7 }));
        sub_0000000140B4BB80(szText, sizeof(szText), Localize({ "Deathmessnight", 14 }));
    }
    return NewString(szText);
}
