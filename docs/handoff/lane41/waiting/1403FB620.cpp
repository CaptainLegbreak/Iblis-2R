#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int frame;                     // 0x170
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
struct D2DynamicPathStrc_1403FB620
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct AiControl_1403FB620
{
    char p00[0x44];
    int nFrame;                             // 0x44
    char p48[0x18];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
    char p70[0x10];
    int nMinion;                            // 0x80
};
struct D2MonsterDataStrc
{
    char p00[0x30];
    AiControl_1403FB620* pAiControl;     // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc_1403FB620* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x30
    char p040[0xEC];
    int dwOwnerGUID;                        // 0x12C
    char p130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    char p026[0xEA];
    short n110;                          // 0x110
    signed char nPetType;                   // 0x112
    signed char n113;                // 0x113
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_1403FB620
{
    char p0000[0xF60];
    int nMonsterCount;                      // 0x0F60
    char p0F64[0x37C];
    int nPetTypeCount;                      // 0x12E0
};
struct DataTablesSlot_1403FB620
{
    DataTables_1403FB620* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_1403FB620 g_aDataTables[];   // 0x0000000141D259C0
// iblis: differs the same records under the type names this unit uses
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
struct Record_1400670E0
{
    char p00[0x54];
    short n54;                           // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
struct Record_14026DE80
{
    char p00[0xC];
    int enabled;                                // 0x0C
};
Record_14026DE80* sub_000000014026DE80(unsigned char nVersion, int bHigh, int nId);   // 0x000000014026DE80
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void D2GAME_SetSkills(D2UnitStrc* pUnit, int nSkill, int nLevel, int nArg4);   // 0x0000000140369A60
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
void SUNIT_SetAlignment(D2UnitStrc* pUnit, int n2, int n3);   // 0x000000014032E850
// iblis: differs the types this unit names for the same objects
extern const int g_0000000141647480[3];   // 0x0000000141647480
extern const int g_0000000141647470[3];   // 0x0000000141647470
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
D2UnitStrc* sub_00000001403690A0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403690A0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void D2GAME_SetSummonPassiveStats(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x0000000140411140
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
static __declspec(noinline) int sub_0000000140368A20(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_00000001402502E0(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_000000014036AB50(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);

__forceinline DataTables_1403FB620* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2DynamicPathStrc_1403FB620* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc_1403FB620* pPath, D2UnitStrc* pUnit)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// The verified bodies of the callees that get the address of a local, kept here so the compiler sees that they do not
// keep it, as the original's whole-program build did.
inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int GetMonsterCount(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit && pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    return g_aDataTables[pUnit->tableIndex].pTables->nMonsterCount;
}

inline D2DynamicPathStrc_1403FB620* GetUnitPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
inline D2UnitStrc* GetPathTarget2(D2DynamicPathStrc_1403FB620* pPath, D2UnitStrc* pSelf)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pSelf ? pTarget : nullptr;
}

// 0x0000000140368A20
static int sub_0000000140368A20(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    sub_000000014032D070(pGame, pUnit);
    D2DynamicPathStrc_1403FB620* pPath = GetUnitPath(pUnit);
    D2UnitStrc* pTarget = GetPathTarget2(pPath, pUnit);
    int nY = 0;
    if (pTarget)
    {
        *pX = GetX(pTarget);
        nY = GetY(pTarget);
    }
    else
    {
        *pX = pPath->nTargetX;
        nY = pPath->nTargetY;
    }
    *pY = nY;
    if (*pX && nY)
        return 1;
    return 0;
}

// 0x00000001402502E0
static int sub_00000001402502E0(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    if (bMonster && pUnit && pUnit->dwUnitType == 1)
    {
        Record_1400670E0* pMonStats = sub_00000001400670E0(pUnit->tableIndex, pUnit->dwClassId);
        if (pMonStats)
        {
            const int nSpawn = pMonStats->n54;
            if (pX)
                *pX = GetX(pUnit) + pMonStats->nSpawnX;
            if (pY)
                *pY = GetY(pUnit) + pMonStats->nSpawnY;
            if (pMode)
            {
                *pMode = pMonStats->nSpawnMode;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return nSpawn;
        }
    }
    else
    {
        Record_1401B7560* pSkillsTxt = sub_0000000140067390(GetVersion(pUnit), nSkill);
        if (pSkillsTxt && pSkillsTxt->n110 >= 0 && pSkillsTxt->n110 < GetMonsterCount(pUnit))
        {
            if (pX)
                *pX = GetX(pUnit);
            if (pY)
                *pY = GetY(pUnit);
            if (pMode)
            {
                *pMode = pSkillsTxt->n113;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return pSkillsTxt->n110;
        }
    }
    return -1;
}

inline AiControl_1403FB620* GetControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
            return pMonsterData->pAiControl;
    }
    return nullptr;
}

// 0x000000014036AB50
static int sub_000000014036AB50(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_00000001402502E0(pUnit, bMonster, nSkill, nUnused, pMode, pX, pY);
    if (!(nMonster >= 0 && nMonster < GetTables(nVersion)->nMonsterCount))
    {
        nMonster = GetControl(pUnit)->nMinion;
        if (nMonster <= 0 || nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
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

inline AiControl_1403FB620* GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return nullptr;
    return pMonsterData->pAiControl;
}

inline D2UnitStrc* GetAiOwner(D2UnitStrc* pUnit)
{
    AiControl_1403FB620* pAiControl = GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerId);
}

inline unsigned int GetOwnerId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline int IsHireling(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_14026DE80* pRecord = sub_000000014026DE80(pUnit->tableIndex, pUnit->tableIndex != 1, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->enabled;
}
inline D2UnitStrc* GetSummoner(D2UnitStrc* pUnit)
{
    if (IsHireling(pUnit))
    {
        D2UnitStrc* pOwner = GetAiOwner(pUnit);
        if (pOwner)
            return pOwner;
    }
    return pUnit;
}
inline D2UnitStrc* GetHirelingOwner(D2UnitStrc* pUnit)
{
    if (!IsHireling(pUnit))
        return nullptr;
    return GetAiOwner(pUnit);
}

inline int GetDX(int i) { return g_0000000141647480[i]; }
inline int GetDY(int i) { return g_0000000141647470[i]; }
inline int GetPlaceX(int nX, int i) { return nX + g_0000000141647480[i]; }
inline int GetPlaceY(int nY, int i) { return nY + g_0000000141647470[i]; }
// Makes three different pets around the place the unit aims at, which die when the skill's time is over.
// 0x00000001403FB620
int sub_00000001403FB620(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    const unsigned char nVersion = pGame->nItemsTxtVersion;
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkill);
    if (pSkillsTxt) {
    int nMode;
    // the fourth argument is never read; the Debug build shows the level is what is passed
    const int nMonster = sub_000000014036AB50(pUnit, 0, nSkill, nLevel, &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    const int nPetType = pSkillsTxt->nPetType;
    if (nPetType < 0 || nPetType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    int nX;
    int nY;
    if (!sub_0000000140368A20(pGame, pUnit, &nX, &nY))
        return 0;
    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pRoom || IsTown(GetLevelId(pRoom)))
        return 0;
    
    
    pUnit = GetSummoner(pUnit);
    int nFrame = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[0], nSkill, nLevel);
    nFrame += pGame->frame;
    D2SummonArgStrc tArg;
    tArg.dwFlags = 1;
    tArg.n12 = 0;
    tArg.n2C = 0;
    tArg.pOwner = pUnit;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    tArg.nPetType = nPetType;
    tArg.nPetMax = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    int bResult = 0;
    for (int i = 0; i < 3; i++)
    {
        tArg.nX = nX + g_0000000141647480[i];
        tArg.nY = nY + g_0000000141647470[i];
        tArg.nMonster = nMonster + i;
        D2UnitStrc* pPet = sub_00000001403690A0(pGame, &tArg);
        if (pPet)
        {
            D2GAME_SetSkills(pPet, nSkill, nLevel, 1);
            D2GAME_SetSummonPassiveStats(pGame, pUnit, pPet, nSkill, nLevel, GetOwnerId(pUnit), 0);
            bResult = 1;
            AiControl_1403FB620* pAiControl = GetAiControl(pPet);
            if (pAiControl && nFrame != -666)
                pAiControl->nFrame = nFrame;
            if (pUnit && pUnit->dwUnitType == 1)
                SUNIT_SetAlignment(pPet, STATLIST_GetUnitAlignment(pUnit), 1);
        }
    }
    return bResult;
    } return 0;
}
