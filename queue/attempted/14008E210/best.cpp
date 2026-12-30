#include <string.h>
struct D2UnitStrc;
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    int nMode;                              // 0x00C
};
char* sub_00000001400D2000(D2UnitStrc* pUnit);   // 0x00000001400D2000
int sub_0000000140477F20();   // 0x0000000140477F20
struct StringView_1401A9400
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct StringView_0000000140077380;
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70
void sub_0000000140478A70(char* pOut, const char* szName, const char* szFormat, int nLanguage, int nFlags);   // 0x0000000140478A70
int sub_00000001400D2550(int nUnitId);   // 0x00000001400D2550
int sub_00000001400D1F30(int nPlayerId, int nOtherId);   // 0x00000001400D1F30
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290

inline int GetUnitId(Unit* pUnit) { return pUnit ? pUnit->id : 0xFFFFFFFF; }
inline int GetUnitMode(Unit* pUnit) { return pUnit ? pUnit->nMode : 0; }
inline void CopyText(char* pOut, const char* pText, unsigned long long nSize)
{
    unsigned long long nLength = strlen(pText);
    unsigned long long nCopy = nSize - 1;
    if (nLength < nCopy)
        nCopy = nLength;
    memcpy(pOut, pText, nCopy);
    pOut[nCopy] = 0;
}

// The name over a player's head, how much life the bar under it shows and whether it is drawn as an enemy's.
// 0x000000014008E210
void sub_000000014008E210(Unit* pUnit, int* pLife, int* pHostile, char* szOut)
{
    const char* szName = sub_00000001400D2000(reinterpret_cast<D2UnitStrc*>(pUnit));
    if (GetUnitMode(pUnit) == 17)
    {
        *pLife = 0;
        *pHostile = 1;
        char szCopy[0x80];
        CopyText(szCopy, szName, sizeof(szCopy));
        const int nLanguage = sub_0000000140477F20();
        const StringView_1401A9400 tKey = { "DeadPlayerCorpseName", 20 };
        sub_0000000140478A70(szOut, szCopy, StrGetStringByKey(reinterpret_cast<const StringView_0000000140077380&>(tKey)), nLanguage, 0);
        return;
    }
    *pLife = sub_00000001400D2550(GetUnitId(pUnit)) * 128 / 100;
    *pHostile = 0;
    const unsigned int nUnitId = GetUnitId(pUnit);
    const unsigned int nPlayerId = GetUnitId(sub_000000014006B290(g_PlayerIndex));
    if (sub_00000001400D1F30(nPlayerId, nUnitId))
        *pHostile = 1;
    CopyText(szOut, szName, 0x400);
}
