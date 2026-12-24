#include "D2Assert.h"
#include <cstring>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};

struct D2ItemTypeNameStrc
{
    int nItemType;                          // 0x00
    unsigned short nString;                 // 0x04
};

struct D2SpeedNameStrc
{
    int nSpeed;                             // 0x00
    unsigned short nString;                 // 0x04
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern void* g_00000001419018F8;   // 0x00000001419018F8
struct SpeedOffsets_14156DBD0
{
    int aOffsets[2];                        // 0x00
};

struct SpeedRow_14156DC10
{
    int aSpeeds[5];                         // 0x00
};

extern const SpeedOffsets_14156DBD0 g_000000014156DBD0[8];   // 0x000000014156DBD0
extern const SpeedRow_14156DC10 g_000000014156DC10[18];   // 0x000000014156DC10
extern D2ItemTypeNameStrc g_00000001418FE0E0[15];   // 0x00000001418FE0E0
extern D2SpeedNameStrc g_00000001418FE158[6];   // 0x00000001418FE158
D2UnitStrc* sub_000000014006B290(int nPlayer);   // 0x000000014006B290
int sub_000000014022F0B0(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x000000014022F0B0
int sub_000000014020E850(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x000000014020E850
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
char* sub_000000014008C9F0(char* szText, int nColor);   // 0x000000014008C9F0
int sub_000000014016A0F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014016A0F0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

// The helper defined inline has no call here: the link inlined it.
inline const char* D2LANG_GetStringFromTblIndex(unsigned short nIndex, void* pDefault)
{
    return static_cast<const char*>(sub_0000000140477C70(nIndex, pDefault));
}

inline void INV_CopyText(char* szDest, const char* szSource, size_t nSize)
{
    const size_t nSource = strlen(szSource);
    const size_t nLength = nSource < nSize - 1 ? nSource : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

// Adds the attack speed of a weapon to its description: the weapon type's line with the speed's name in it.
// After Iblis-Codex's INV_AppendAttackSpeed.
// 0x00000001401D28B0
void INV_AppendAttackSpeed(D2UnitStrc* pItem, char* szText)
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    const int nAttackSpeed = sub_000000014022F0B0(pPlayer, pItem);
    const bool bBonus = sub_000000014020E850(pItem, 0x5D, 0) != 0;
    int nSpeed;
    if (nAttackSpeed >= 0x1C)
    {
        nSpeed = 5;
    }
    else if (nAttackSpeed < 10)
    {
        nSpeed = 1;
    }
    else
    {
        const SpeedOffsets_14156DBD0* pOffsets = IsA(pItem, 0x23) || IsA(pItem, 0x1B) ? reinterpret_cast<const SpeedOffsets_14156DBD0*>(&g_000000014156DBD0[0].aOffsets[1]) : &g_000000014156DBD0[0];
        const unsigned int nClass = !pPlayer ? 0xFFFFFFFF : pPlayer->dwClassId;
        nSpeed = g_000000014156DC10[nAttackSpeed - 10].aSpeeds[pOffsets[nClass].aOffsets[0]];
    }

    int nFound = -1;
    for (int i = 0; i < 15; ++i)
    {
        if (IsA(pItem, g_00000001418FE0E0[i].nItemType))
        {
            nFound = i;
            break;
        }
    }

    // non-original: the link saw that a lookup leaves the default text alone, so it is read again only after the colour
    void* pDefaultText = g_00000001419018F8;
    char szSpeed[0x400];
    INV_CopyText(szSpeed, D2LANG_GetStringFromTblIndex(g_00000001418FE158[nSpeed].nString, pDefaultText), sizeof(szSpeed));
    if (bBonus)
    {
        sub_000000014008C9F0(szSpeed, 3);
        pDefaultText = g_00000001419018F8;
    }

    if (nFound >= 0)
    {
        char szLine[0x100];
        sub_000000014016A0F0(szLine, D2LANG_GetStringFromTblIndex(g_00000001418FE0E0[nFound].nString, pDefaultText), szSpeed);
        sub_0000000140B4BB80(szText, 0x400, szLine);
    }
    else
    {
        sub_0000000140B4BB80(szText, 0x400, szSpeed);
    }

    const StringView_1401A9400 tKey("newline", 7);
    sub_0000000140B4BB80(szText, 0x400, static_cast<const char*>(sub_0000000140477D70(&tKey)));
}
