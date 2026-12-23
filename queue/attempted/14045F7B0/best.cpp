#include "D2Assert.h"

struct D2UnitStrc;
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
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int frame;                     // 0x170
};
struct D2DynamicPathStrc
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
struct AiControl_14045F7B0
{
    char p00[0x38];
    unsigned short nFlags;                  // 0x38
    char p3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
    char p70[0x10];
    int nMinion;                            // 0x80
};
struct D2MonsterDataStrc
{
    char p00[0x20];
    unsigned char nUMods[9];                // 0x20
    char p29[0xF];
    AiControl_14045F7B0* pAiControl;        // 0x38
};
struct D2MissileDataStrc
{
    char p00[0x30];
    int nTargetX;                           // 0x30
    int nTargetY;                           // 0x34
};
struct UnitEvent
{
    unsigned char nType;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
};
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; }; // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    char p026[0x42];
    short nSrvMissileA;                     // 0x068
    char p06A[0xA6];
    short n110;                          // 0x110
    unsigned char nPetType;                 // 0x112
    signed char n113;                // 0x113
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_14045F7B0
{
    char p0000[0x2D0];
    int nStates;                            // 0x02D0
    char p02D4[0xCC4];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x1C4];
    int nMissileCount;                      // 0x1160
    char p1164[0x19C];
    int nPetTypeCount;                      // 0x1300
};
struct DataTablesSlot_14045F7B0
{
    DataTables_14045F7B0* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_14045F7B0 g_aDataTables[];   // 0x0000000141E14C40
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
    short n54;                           // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140281150
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140256210(D2UnitStrc* pUnit);   // 0x0000000140256210
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects under the type names this unit uses
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
typedef void (*UModFunction)(D2UnitStrc* pUnit, unsigned char nUMod, int nArg);
extern UModFunction const g_pfn_1419F2AC8;   // 0x00000001419F2AC8
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
int sub_000000014045D090(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nLevel, int nBonus);   // 0x000000014045D090
// iblis: differs the game and unit types go by the names of this unit
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char p48[0x20];
    int nCastId;                            // 0x68
    char p6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char p78[0x20];
};
D2UnitStrc* sub_0000000140407790(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x0000000140436870
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY);

__forceinline DataTables_14045F7B0* GetTables(unsigned char nVersion)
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

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760

inline D2DynamicPathStrc* GetUnitPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
inline D2UnitStrc* GetPathTarget2(D2DynamicPathStrc* pPath, D2UnitStrc* pSelf)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pSelf ? pTarget : nullptr;
}

// 0x00000001403B4750
static int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    sub_0000000140378760(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetUnitPath(pUnit);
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
static int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY)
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

inline AiControl_14045F7B0* GetControl(D2UnitStrc* pUnit)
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
static int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_0000000140297F40(pUnit, bMonster, nSkill, pUnused, pMode, pX, pY);
    if (!(nMonster >= 0 && nMonster < GetTables(nVersion)->nMonsterCount))
    {
        nMonster = GetControl(pUnit)->nMinion;
        if (nMonster <= 0 || nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
}

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

inline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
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

inline unsigned int GetOwnerId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline int GetPetMax(Record_1401B7560* pRec)
{
    return pRec->nPetMax;
}
inline void SetFlagEx(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}
inline int GetNode(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nNode;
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

inline int GetId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->id : -1;
}

inline int GetType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

inline void SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pPet, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2)
{
    if (pPet && pPet->dwUnitType == 1)
    {
        AiControl_14045F7B0* pControl = pPet->pMonsterData ? pPet->pMonsterData->pAiControl : nullptr;
        pControl->nFlags = (pControl->nFlags & ~1) | (bFlag1 ? 1 : 0) | (bFlag2 ? 2 : 0);
        pControl->nOwnerId = nOwnerId;
        pControl->nOwnerType = nOwnerType;
        pControl->pGame = pGame;
    }
}

inline D2MissileDataStrc* GetMissileData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    return pUnit->pMissileData;
}

inline int* TargetField(D2UnitStrc* pUnit, unsigned int nOffset)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(pData) + nOffset);
}

inline void SetTargetX(D2UnitStrc* pUnit, int nX)
{
    int* pX = TargetField(pUnit, 0x30);
    if (pX)
        *pX = nX;
}

inline void SetTargetY(D2UnitStrc* pUnit, int nY)
{
    int* pY = TargetField(pUnit, 0x34);
    if (pY)
        *pY = nY;
}

// SKILLS_SrvDo060_BoneWall (1.14d 0x005C58B0, body from Iblis-Codex): makes the first piece of the wall as a pet, then sends a missile to
// each side that makes the rest.
// 0x000000014045F7B0
int sub_000000014045F7B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    int nX;
    int nY;
    if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
        return 0;
    D2ActiveRoomStrc* pRoom = sub_000000014029DA80(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom || IsTown(GetLevelId(pRoom)))
        return 0;
    SetFlagEx(pUnit);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (!nSkill)
        return 0;
    int nMode;
    // the fourth argument is never read, and the link removed it
    const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, reinterpret_cast<void*>(1), &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    const int nType = pSkillsTxt->nPetType;
    const unsigned char nPetType = nType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount ? 0 : nType;
    const int nPetMax = pSkillsTxt->nPetMax;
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
    tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, nPetMax, nSkill, nLevel);
    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return 0;
    SetOwnerData(pGame, pPet, GetId(pUnit), GetType(pUnit), 0, 1);
    AddUMod(pPet, 15);
    sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, GetOwnerId(pUnit), 0);
    sub_0000000140436870(pGame, pPet, nullptr, 9);
    const int nPetX = GetX(pPet);
    const int nPetY = GetY(pPet);
    if (IsTown(GetLevelId(pRoom)))
        return 0;
    const int nLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[1], nSkill, nLevel) / 2;
    if (nLength > 1 && pSkillsTxt->nSrvMissileA >= 0 && pSkillsTxt->nSrvMissileA < GetTables(pGame->nItemsTxtVersion)->nMissileCount)
    {
        D2MissileStrc tMissile = {};
        tMissile.dwFlags = 0x21;
        tMissile.pOwner = pUnit;
        tMissile.nX = nPetX;
        tMissile.nY = nPetY;
        tMissile.nSkill = nSkill;
        tMissile.nSkillLevel = nLevel;
        tMissile.nMissile = pSkillsTxt->nSrvMissileA;
        int nDeltaX = GetX(pUnit) - nPetX;
        const int nDeltaY = GetY(pUnit) - nPetY;
        if (!nDeltaX && !nDeltaY)
            nDeltaX = 1;
        tMissile.nTargetX = nPetX - nDeltaY;
        tMissile.nTargetY = nPetY + nDeltaX;
        D2UnitStrc* pMissile = sub_0000000140407790(pGame, &tMissile);
        if (pMissile)
        {
            SetTargetX(pMissile, GetId(pPet));
            SetTargetY(pMissile, nLength);
        }
        tMissile.nTargetX = nPetX + nDeltaY;
        tMissile.nTargetY = nPetY - nDeltaX;
        pMissile = sub_0000000140407790(pGame, &tMissile);
        if (pMissile)
        {
            SetTargetX(pMissile, GetId(pPet));
            SetTargetY(pMissile, nLength);
        }
    }
    return 1;
}
