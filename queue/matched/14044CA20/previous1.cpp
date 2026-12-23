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
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nAimX;                   // 0x10
    unsigned short nAimY;                   // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct AiControl_14044CA20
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
    char p00[0x38];
    AiControl_14044CA20* pAiControl;     // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x038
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
    short n110;                             // 0x110
    signed char nPetType;                   // 0x112
    signed char n113;                       // 0x113
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_14044CA20
{
    char p0000[0xF98];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct DataTablesSlot_14044CA20
{
    DataTables_14044CA20* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_14044CA20 g_aDataTables[];   // 0x0000000141E14C40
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
struct Record_14006CAE0
{
    char p00[0x54];
    short n54;                              // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg);   // 0x00000001403E4A40
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char n2, int n3);   // 0x0000000140379F40
// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
int sub_000000014045D090(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nLevel, int nBonus);   // 0x000000014045D090
// iblis: differs the game and unit types go by the names of this unit
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);

__forceinline DataTables_14044CA20* GetTables(unsigned char nVersion)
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

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// The verified bodies of the callees that get the address of a local, kept here so the compiler sees that they do not
// keep it, as the original's whole-program build did.
// 0x00000001403B4750
static int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    sub_0000000140378760(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    D2UnitStrc* pTarget = GetPathTarget(pPath, pUnit);
    int nY = 0;
    if (pTarget)
    {
        *pX = GetX(pTarget);
        nY = GetY(pTarget);
    }
    else
    {
        *pX = pPath->nAimX;
        nY = pPath->nAimY;
    }
    *pY = nY;
    if (*pX && nY)
        return 1;
    return 0;
}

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

// 0x0000000140297F40
static int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    if (bMonster && pUnit && pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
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
        Record_1401B7560* pSkillsTxt = sub_000000014006CD90(GetVersion(pUnit), nSkill);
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

inline AiControl_14044CA20* GetControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
            return pMonsterData->pAiControl;
    }
    return nullptr;
}

// 0x00000001403B6880
static int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_0000000140297F40(pUnit, bMonster, nSkill, nUnused, pMode, pX, pY);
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

inline AiControl_14044CA20* GetAiControl(D2UnitStrc* pUnit)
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
    AiControl_14044CA20* pAiControl = GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerId);
}

inline unsigned int GetOwnerId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

__forceinline int GetPetType(unsigned char nVersion, int nType)
{
    if (nType < 0 || nType >= GetTables(nVersion)->nPetTypeCount)
        return 0;
    return nType;
}

__forceinline int GetPetType2(unsigned char nVersion, int nType)
{
    if (nType >= 0 && nType < GetTables(nVersion)->nPetTypeCount)
        return nType;
    return 0;
}

inline bool IsMonster(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 1;
}

// Makes the skill's pet at the given place, or where the unit stands or aims when there is none.
// 0x000000014044CA20
D2UnitStrc* sub_000000014044CA20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, Record_1401B7560* pSkillsTxt, int nSkill, int nLevel, int nMode)
{
    // the fourth argument is never read, and the link removed it
    const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, nY, &nMode, nullptr, nullptr);
    if (nMonster < 0 || nMonster >= GetTables(pGame->nItemsTxtVersion)->nMonsterCount)
        return nullptr;
    int nPetType = pSkillsTxt->nPetType;
    if (nPetType < 0 || nPetType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        nPetType = 0;
    const int nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    if (!nX || !nY)
    {
        nX = GetX(pUnit);
        nY = GetY(pUnit);
    }
    while (IsMonster(pUnit))
    {
        pUnit = GetAiOwner(pUnit);
        if (!pUnit)
            return nullptr;
    }
    if (!nX || !nY)
    {
        if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
            return nullptr;
    }
    D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
    D2ActiveRoomStrc* pRoom = sub_000000014029DA80(pUnitRoom, nX, nY);
    if (!pRoom)
        return nullptr;
    if (!(pSkillsTxt->nFlags25 & 1) && IsTown(GetLevelId(pRoom)))
        return nullptr;
    D2SummonArgStrc tArg;
    tArg.dwFlags = 1;
    tArg.n12 = 0;
    tArg.n2C = 0;
    tArg.pOwner = pUnit;
    tArg.nMonster = nMonster;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    tArg.nPetType = nPetType;
    tArg.nPetMax = nPetMax;
    tArg.nX = nX;
    tArg.nY = nY;
    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return nullptr;
    sub_0000000140379F40(pPet, 2, 1);
    sub_000000014045D090(pGame, pUnit, pPet, 0, nLevel);
    sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, GetOwnerId(pUnit), 0);
    ModeChange tChange;
    sub_00000001403E5120(pPet, nMode, &tChange);
    sub_00000001403E4A40(pGame, &tChange, 1);
    return pPet;
}
