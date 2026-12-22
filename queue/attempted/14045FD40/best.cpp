// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};
struct D2SkillsTxt
{
    char unk0x00[0x112];
    unsigned char nPetType;                 // 0x112
    char unk0x113[0x1];
    int dwPetMax;                           // 0x114
};
struct D2MonsterDataStrc
{
    char unk0x00[0x20];
    unsigned char aUMods[9];                // 0x20
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0x1300];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2SummonArgStrc
{
    D2SummonArgStrc()
    {
        dwFlags = 0;
        pOwner = nullptr;
        nHcIdx = 0;
        unk0x12 = 0;
        nX = 0;
        nY = 0;
        unk0x2C = 0;
        nAiSpecialState = 0;
        nMonMode = 0;
        nPetType = 0;
        nPetMax = 0;
    }

    unsigned long long dwFlags;             // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nHcIdx;                           // 0x10
    short unk0x12;                          // 0x12
    int nAiSpecialState;                    // 0x14
    int nMonMode;                           // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int unk0x2C;                            // 0x2C
};
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
int sub_00000001403B6880(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pMode, int* pArg6, int* pArg7);   // 0x00000001403B6880
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pSummonArg);   // 0x00000001403B4DD0
void sub_000000014045C8F0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x0000000140436870
extern void (*g_00000001419F2AC8)(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);   // 0x00000001419F2AC8

inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}

inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData ? pUnit->pMonsterData->aUMods : nullptr;
}

inline void MONSTERUNIQUE_AddUMod(D2UnitStrc* pUnit, unsigned char nUMod)
{
    unsigned char* pUMods = MONSTERUNIQUE_GetUMods(pUnit);
    if (!pUMods)
        return;
    for (int i = 0; i < 9; ++i)
    {
        if (!pUMods[i])
        {
            pUMods[i] = nUMod;
            if (g_00000001419F2AC8)
                g_00000001419F2AC8(pUnit, nUMod, 0);
            return;
        }
    }
}

// Summons the skill's pet at a point outside town and gives it its stats.
// 0x000000014045FD40
D2UnitStrc* sub_000000014045FD40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nSkillId, int nSkillLevel, int nArg7)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!nSkillId)
        return nullptr;
    int nMode;
    const int nSummonId = sub_00000001403B6880(pUnit, 0, nSkillId, nSkillLevel, &nMode, nullptr, nullptr);
    if (nSummonId < 0)
        return nullptr;
    int nPetType = pSkillsTxtRecord->nPetType;
    if (nPetType >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        nPetType = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    pRoom = sub_000000014029DA80(pRoom, nX, nY);
    if (pRoom && DUNGEON_IsTownLevelId(pRoom->pDrlgRoom->pLevel->nLevelId))
        return nullptr;
    D2SummonArgStrc tArg;
    tArg.dwFlags = 9;
    tArg.pOwner = pUnit;
    tArg.nHcIdx = static_cast<short>(nSummonId);
    tArg.nMonMode = nMode;
    tArg.nX = nX;
    tArg.nY = nY;
    tArg.nPetType = static_cast<unsigned char>(nPetType);
    tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);
    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return nullptr;
    sub_000000014045C8F0(pGame, pUnit, pPet, nSkillId, nSkillLevel, nArg7, 0);
    MONSTERUNIQUE_AddUMod(pPet, 15);
    sub_0000000140436870(pGame, pPet, nullptr, 9);
    return pPet;
}
