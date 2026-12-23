// MONSTERSPAWN_SetupNormalMods: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterSpawn.cpp), with D2R's
// extra monsters and the inlined D2GAME_BOSSES_AssignUMod (and MONSTERUNIQUE_MarkUnique in it).
#include "D2Assert.h"

struct D2MonStatsTxt
{
    char _unk0x00[0x32];
    short nBaseId;                          // 0x32
};

struct D2MonsterRegionStrc
{
    char _unk0x00[0x2D4];
    int dwUniqueCount;                      // 0x2D4
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x1D0 - 0x107];
    D2MonsterRegionStrc* pMonReg[1024];     // 0x1D0
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x1A];
    unsigned short nTypeFlag;               // 0x1A
    char _unk0x1C[0x20 - 0x1C];
    unsigned char nMonUmod[10];             // 0x20
    char _unk0x2A[0x30 - 0x2A];
    unsigned char nFlags30;                 // 0x30
    char _unk0x31[0x74 - 0x31];
    int nLevelId;                           // 0x74
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    char _unk0x08[0x18 - 0x08];
    int nMonsterId;                         // 0x18
};

struct D2DataTablesStrc
{
    char _unk0x00[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
typedef void (*UMODINITFUNCTION)(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);
extern UMODINITFUNCTION g_00000001419F2A50[];   // 0x00000001419F2A50
// iblis: differs the same object, seen through the types this unit names
D2MonStatsTxt* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs the same object, seen through the types this unit names
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char* UModsOf(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        return pUnit->pMonsterData->nMonUmod;
    }
    return nullptr;
}

inline int TestMonTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag))
    {
        return 1;
    }
    return 0;
}

inline void SetMonTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (!pUnit || pUnit->dwUnitType != 1)
    {
        return;
    }

    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
    {
        return;
    }

    pMonsterData->nTypeFlag |= nFlag;
}

inline int MONSTER_GetLevelId(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
    {
        return 0;
    }
    return pMonsterData->nLevelId;
}

__forceinline void MONSTERUNIQUE_MarkUnique(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : 6;
    if (nUnitType == 1)
    {
        if (!pUnit->pMonsterData || !(pUnit->pMonsterData->nFlags30 & 2))
        {
            D2MonsterRegionStrc* pMonsterRegion = pGame->pMonReg[MONSTER_GetLevelId(pUnit)];
            if (pMonsterRegion && !TestMonTypeFlag(pUnit, 8) && STATLIST_GetUnitAlignment(pUnit) != 2)
            {
                ++pMonsterRegion->dwUniqueCount;
            }
        }

        SetMonTypeFlag(pUnit, 8);
    }
}

inline int CountUMods(unsigned char* pUMods)
{
    int nIndex = 0;
    while (nIndex < 9 && pUMods[nIndex])
    {
        ++nIndex;
    }
    return nIndex;
}

inline void InitUMod(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique)
{
    UMODINITFUNCTION pfnInit = g_00000001419F2A50[nUMod];
    if (pfnInit)
    {
        pfnInit(pUnit, nUMod, bUnique);
    }
}

inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
    {
        return nullptr;
    }
    return pMonsterData->nMonUmod;
}

__forceinline void D2GAME_BOSSES_AssignUMod(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nUMod, int bUnique)
{
    if (!pUnit || pUnit->dwUnitType != 1)
    {
        return;
    }

    unsigned char* pUMods = MONSTERUNIQUE_GetUMods(pUnit);
    if (!pUMods)
    {
        return;
    }

    if (bUnique)
    {
        MONSTERUNIQUE_MarkUnique(pGame, pUnit);
    }

    unsigned char* pUMod = pUMods;
    for (int i = 0; i < 9; ++pUMod, ++i)
    {
        if (!*pUMod)
        {
            pUMods[i] = nUMod;
            if (g_00000001419F2A50[nUMod])
            {
                g_00000001419F2A50[nUMod](pUnit, nUMod, bUnique);
            }
            return;
        }
    }
}

inline short MONSTERREGION_SanitizeMonsterId(D2GameStrc* pGame, int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < DATATBLS_GetDataTables(pGame->nDataSet)->nMonStatsTxtRecordCount)
    {
        return nMonsterId;
    }
    return -1;
}

// 0x000000014042F710
void MONSTERSPAWN_SetupNormalMods(D2UnkMonCreateStrc* pMonCreate, D2UnitStrc* pUnit)
{
    const int nMonsterId = pMonCreate->nMonsterId;
    D2GameStrc* pGame = pMonCreate->pGame;
    D2MonStatsTxt* pMonStatsTxtRecord = sub_000000014006CAE0(pGame->nDataSet, nMonsterId);
    const int nBaseId = !pMonStatsTxtRecord ? nMonsterId : pMonStatsTxtRecord->nBaseId;

    switch (MONSTERREGION_SanitizeMonsterId(pGame, nBaseId))
    {
    case 0x5B:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x14, 0);
        break;
    case 0x18:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0xD, 0);
        break;
    case 0x60:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0xA, 0);
        break;
    case 0x146:
    case 0x147:
    case 0x148:
    case 0x149:
    case 0x14A:
    case 0x162:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0xE, 0);
        break;
    case 0x154:
    case 0x155:
    case 0x156:
    case 0x157:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0xF, 0);
        break;
    case 0x1CD:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x21, 0);
        break;
    case 0x1B4:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x22, 0);
        break;
    case 0x1F5:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x23, 0);
        break;
    case 0x232:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x2B, 0);
        break;
    case 0x2E9:
    case 0x2EA:
    case 0x2EB:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x16, 0);
        break;
    case 0xD3:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0xB, 0);
    case 0x21C:
    case 0x21D:
    case 0x21E:
        D2GAME_BOSSES_AssignUMod(pGame, pUnit, 0x16, 1);
        break;
    }
}
