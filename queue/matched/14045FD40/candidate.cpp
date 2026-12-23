// argument 4 of sub_00000001403B6880 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2MonsterDataStrc
{
    char p00[0x20];
    unsigned char nUMods[9];                // 0x20
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    char p026[0xEC];
    unsigned char nPetType;                     // 0x112
    char p113;
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_14045FD40
{
    char p0000[0xF98];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    DataTables_14045FD40* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SummonArgStrc
{
    unsigned long long dwFlags;             // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C

    D2SummonArgStrc() {}
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001403B6880(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x00000001403B6880
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x0000000140436870
typedef void (*UModFunction)(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);
extern UModFunction const g_pfn_1419F2AC8;   // 0x00000001419F2AC8

inline DataTables_14045FD40* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

inline bool IsTown(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

inline unsigned char* GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return nullptr;
    return pMonsterData->nUMods;
}

inline void AddUMod(D2UnitStrc* pUnit, unsigned char nUMod)
{
    if (pUnit->dwUnitType != 1)
        return;
    unsigned char* pUMods = GetUMods(pUnit);
    if (!pUMods)
        return;
    int i = 0;
    for (unsigned char* pUMod = pUMods; i < 9; pUMod++, i++)
    {
        if (!*pUMod)
        {
            pUMods[i] = nUMod;
            if (g_pfn_1419F2AC8)
                g_pfn_1419F2AC8(pUnit, nUMod, 0);
            return;
        }
    }
}

// Makes a pet of the skill at a place outside the towns, with the unit as its owner.
// 0x000000014045FD40
D2UnitStrc* sub_000000014045FD40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nSkill, int nLevel, int nArg7)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (nSkill)
    {
        int nMode;
        // the fourth argument is never read, and the link removed it
        const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, nullptr, &nMode, nullptr, nullptr);
        if (nMonster < 0)
            return nullptr;
        const int nType = pSkillsTxt->nPetType;
        const unsigned char nPetType = nType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount ? 0 : nType;
        D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
        if (pRoom && IsTown(GetLevelId(pRoom)))
            return nullptr;
        D2SummonArgStrc tArg;
        tArg.dwFlags = 9;
        tArg.n12 = 0;
        tArg.n2C = 0;
        tArg.pOwner = pUnit;
        tArg.nMonster = nMonster;
        tArg.nAiState = 0;
        tArg.nMode = nMode;
        tArg.nX = nX;
        tArg.nY = nY;
        tArg.nPetType = nPetType;
        tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
        D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
        if (!pPet)
            return nullptr;
        sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, nArg7, 0);
        AddUMod(pPet, 15);
        sub_0000000140436870(pGame, pPet, nullptr, 9);
        return pPet;
    }
    return nullptr;
}
