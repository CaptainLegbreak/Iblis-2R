// Iblis-Codex PLRSAVE2_ReadPetSection (1.14d 0x0056AC10, Source/D2Game/PLAYER/PlrSave2.cpp), made x64.
// D2R inlines the item-section reader (the save-version switch of 0x1403A6650's LoadItems).
#include "D2Assert.h"

struct D2GameStrc
{
    char p00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    int mode;                         // 0x0C
    char p10[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};

void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
int sub_0000000140314400(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nSaveVersion, int nBytes, int nArg6, int* pUsed);   // 0x0000000140314400
int sub_0000000140314860(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nSaveVersion, int nBytes, int nArg6, int* pUsed);   // 0x0000000140314860
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3);   // 0x000000014031BC80
// iblis: differs the same record under the type names this unit uses
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// PlrSave2.cpp, inlined by LTCG
inline int PLRSAVE2_ReadItemSection(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nSaveVersion, int nBytes, int* pUsed)
{
    if (nSaveVersion == 71)
        return sub_0000000140314400(pGame, pUnit, pData, nSaveVersion, nBytes, 0, pUsed);
    if (nSaveVersion >= 72 && nSaveVersion <= 105)
        return sub_0000000140314860(pGame, pUnit, pData, nSaveVersion, nBytes, 0, pUsed);
    sub_0000000140BD1C10("SaveError", 4, "<>", 0, "Unsupported save version in inventory stream: %d (current=%d)", nSaveVersion, 105);
    return 1;
}

// SUnit.cpp, inlined by LTCG
inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

// The second argument (the player, unused here) is an 8-byte value whose home slot holds the used-byte count.
struct D2PlayerArgStrc
{
    int nUsed;
    int nUnused;
};

// 0x00000001403A6D40
int PLRSAVE2_ReadPetSection(D2GameStrc* pGame, D2PlayerArgStrc tPlayer, D2UnitStrc* pMerc, unsigned char** ppSection, unsigned char* pEnd, int dwVersion, int* pDetailError)
{
    unsigned char* pSection = *ppSection;
    if (pGame->nVersion == 1)
        return 0;

    if (pSection + 2 > pEnd)
        return 0;

    if (*(unsigned short*)pSection != 0x666A)
    {
        if (pDetailError)
            *pDetailError = 101;
        return 22;
    }

    unsigned char* pData = pSection + 2;
    if (pMerc)
    {
        tPlayer.nUsed = 0;
        const int nError = PLRSAVE2_ReadItemSection(pGame, pMerc, pData, dwVersion, (int)(pEnd - pData), &tPlayer.nUsed);
        if (nError)
        {
            if (pDetailError)
                *pDetailError = nError;
            return 22;
        }
        pData += tPlayer.nUsed;

        sub_000000014031BC80(pGame, pMerc, 0);
        if (!SUNIT_IsDead(pMerc))
            STATLIST_SetUnitStat(pMerc, 6, STATLIST_GetMaxLifeFromUnit(pMerc), 0);
    }

    *ppSection = pData;
    return 0;
}
