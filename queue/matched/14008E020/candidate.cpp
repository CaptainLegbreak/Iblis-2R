#include <string.h>

struct StatList;
struct StatRecord;
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    char pad08[0x80];
    StatList* stats;                        // 0x88
    char pad90[0x12D];
    unsigned char version;                  // 0x1BD
};
int sub_000000014008DE00(Unit* pItem);   // 0x000000014008DE00
struct D2UnitStrc;
void* CUNIT_GetUnitName(D2UnitStrc* pItem);   // 0x000000014006C9C0
int ITEMS_GetItemType(Unit* pItem);   // 0x0000000140227820
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_0000000140093170(char* szDest, const char* szFormat, ...);   // 0x0000000140093170
struct StringView_0000000140077380
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
char* sub_000000014008C9F0(char* text, int color);   // 0x000000014008C9F0
void sub_0000000140157740(Unit* pItem, char* szOut);   // 0x0000000140157740

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->version, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, pRecord);
}
inline unsigned long long Min(unsigned long long a, unsigned long long b) { return a < b ? a : b; }
inline void CopyText(char* szDest, unsigned long long nSize, const char* szSource)
{
    const unsigned long long nLength = Min(strlen(szSource), nSize - 1);
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}
template<int N> inline void Append(char (&szDest)[N], const char* szText) { sub_0000000140B4BB80(szDest, N, szText); }

// non-original: the same copy through a reference to the pointer, which keeps the two copies of the end apart
inline void CopyText2(char* szDest, unsigned long long nSize, const char* szSource)
{
    const unsigned long long nLength = Min(strlen(szSource), nSize - 1);
    char* const p = static_cast<char*>(memcpy(szDest, szSource, nLength));
    p[nLength] = 0;
}
// Writes an item's name for its tooltip in its colour, a heap of gold with its amount before it.
// 0x000000014008E020
void sub_000000014008E020(Unit* pItem, char* szOut, int nSize, int* pColor)
{
    if (!pItem)
        return;
    *pColor = sub_000000014008DE00(pItem);
    const char* szName = static_cast<const char*>(CUNIT_GetUnitName(reinterpret_cast<D2UnitStrc*>(pItem)));
    if (ITEMS_GetItemType(pItem) == 4)
    {
        char szAmount[10];
        sub_0000000140093170(szAmount, "%i", GetStat(pItem, 14));
        char szText[1024];
        CopyText(szText, 1024, szAmount);
        Append(szText, StrGetStringByKey(StringView_0000000140077380{ "space", 5 }));
        Append(szText, szName);
        sub_000000014008C9F0(szText, *pColor);
        CopyText2(szOut, 128, szText);
    }
    else
    {
        char szText[1024];
        sub_0000000140157740(pItem, szText);
        sub_000000014008C9F0(szText, *pColor);
        CopyText(szOut, 128, szText);
    }
}
