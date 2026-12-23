#include "D2Assert.h"

struct D2UnitStrc;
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
struct AiControl_14046E600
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
    AiControl_14046E600* pAiControl;     // 0x38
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
    D2MonsterDataStrc* pMonsterData;        // 0x010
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
    char p026[0xEA];
    short nSummon;                          // 0x110
    unsigned char nPetType;                 // 0x112
    signed char nSummonMode;                // 0x113
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_14046E600
{
    char p0000[0x2D0];
    int nStates;                            // 0x02D0
    char p02D4[0xCC4];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct DataTablesSlot_14046E600
{
    DataTables_14046E600* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_14046E600 g_aDataTables[];   // 0x0000000141E14C40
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
    short nSpawn;                           // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140281150
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
int sub_000000014045D090(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nLevel, int nBonus);   // 0x000000014045D090
// iblis: differs the game and unit types go by the names of this unit
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY);

__forceinline DataTables_14046E600* GetTables(unsigned char nVersion)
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
            const int nSpawn = pMonStats->nSpawn;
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
        if (pSkillsTxt && pSkillsTxt->nSummon >= 0 && pSkillsTxt->nSummon < GetMonsterCount(pUnit))
        {
            if (pX)
                *pX = GetX(pUnit);
            if (pY)
                *pY = GetY(pUnit);
            if (pMode)
            {
                *pMode = pSkillsTxt->nSummonMode;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return pSkillsTxt->nSummon;
        }
    }
    return -1;
}

inline AiControl_14046E600* GetControl(D2UnitStrc* pUnit)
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
        if (nMonster <= 0 |\
| nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < GetTables(pUnit->tableIndex)->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_00000001402AA2B0(pUnit);
    }
}

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
        if (pEvent->nType == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline void Passive(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkill, int nLevel, int nArg7)
{
    sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, pUnit->dwOwnerGUID, nArg7);
}

inline int GetOwnerId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwOwnerGUID : -1; }
inline unsigned char Clamp(int nType, int nCount)
{
    return nType >= nCount ? 0 : nType;
}
inline unsigned char ClampT(DataTables_14046E600* pTables, int nType)
{
    return nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampU(DataTables_14046E600* pTables, unsigned char nType)
{
    return nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampPetType(unsigned char nVersion, int nType)
{
    return nType >= GetTables(nVersion)->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampPetTypeU(unsigned char nVersion, unsigned char nType)
{
    return nType >= GetTables(nVersion)->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampA(DataTables_14046E600* pTables, int nType)
{
    return nType < 0 || nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampB(DataTables_14046E600* pTables, int nType)
{
    if (nType < 0)
        return 0;
    if (nType >= pTables->nPetTypeCount)
        return 0;
    return nType;
}
inline unsigned char ClampC(DataTables_14046E600* pTables, int nType)
{
    if (nType >= 0 && nType < pTables->nPetTypeCount)
        return nType;
    return 0;
}
inline unsigned char ClampD(DataTables_14046E600* pTables, int nType)
{
    if (!pTables)
        return 0;
    return nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampE(D2GameStrc* pGame, int nType)
{
    return nType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampF(DataTables_14046E600* pTables, int nType)
{
    unsigned char n = nType;
    if (nType >= pTables->nPetTypeCount)
        n = 0;
    return n;
}
inline unsigned char ClampG(DataTables_14046E600* pTables, int nType)
{
    int n = nType;
    if (n < 0 || n >= pTables->nPetTypeCount)
        n = 0;
    return n;
}
inline int ClampH(DataTables_14046E600* pTables, int nType)
{
    unsigned char n = nType;
    if (nType < 0 || nType >= pTables->nPetTypeCount)
        n = 0;
    return n;
}
inline unsigned int GetOwnerIdU(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}
// Makes the skill's pet beside a player, lets it act 20 frames later and marks it with state 93.
// 0x000000014046E600
int sub_000000014046E600(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (pSkillsTxt && pUnit && pUnit->dwUnitType == 0) {
    int nMode;
    // the fourth argument is never read, and the link removed it
    const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, reinterpret_cast<void*>(-1), &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    D2SummonArgStrc tArg;
    const unsigned char nType = pSkillsTxt->nPetType;
    DataTables_14046E600* pTables = GetTables(pGame->nItemsTxtVersion);
    if (pUnit)
        tArg.dwFlags = 0;
    tArg.n12 = 0;
    tArg.nX = 0;
    tArg.nY = 0;
    tArg.n2C = 0;
    tArg.pOwner = pUnit;
    tArg.nMonster = nMonster;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    tArg.nPetType = ClampT(pTables, nType);
    pUnit->dwFlagEx |= 0x40;
    tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return 0;
    sub_000000014045D090(pGame, pUnit, pPet, 0, nLevel);
    const int nCalc = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[1], nSkill, nLevel);
    sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, GetOwnerIdU(pUnit), nCalc);
    RemoveEvents(pGame, pPet, 2);
    Event(pGame, pPet, 2, pGame->frame + 20, nullptr, 0, 0, 0);
    EnableState(pPet, 93);
    sub_0000000140281150(pPet, pUnit);
    sub_00000001404367B0(pGame, pPet, nullptr, pUnit->nNode);
    return 1;
    } return 0;
}
