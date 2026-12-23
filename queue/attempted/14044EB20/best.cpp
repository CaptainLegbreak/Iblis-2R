#include "D2Assert.h"
#include <algorithm>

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
struct AiControl_14044EB20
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
    char p00[0x20];
    unsigned char nUMods[9];                // 0x20
    char p29[0xF];
    AiControl_14044EB20* pAiControl;        // 0x38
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
    char p000[0x80];
    unsigned int dwAuraLenCalc;             // 0x080
    char p084[0x1C];
    short nAuraState;                       // 0x0A0
    char p0A2[0x6E];
    short n110;                             // 0x110
    unsigned char nPetType;                 // 0x112
    signed char n113;                       // 0x113
    int nPetMax;                            // 0x114
    char p118[0xB0];
    int nSumLevel;                          // 0x1C8
    int nSumLevelPerLevel;                  // 0x1CC
};
struct DataTables_14044EB20
{
    char p0000[0x2D0];
    int nStates;                            // 0x02D0
    char p02D4[0xCC4];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
    char p1304[0x1FC];
    int* pLimit_1500;                       // 0x1500
};
struct DataTablesSlot_14044EB20
{
    DataTables_14044EB20* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_14044EB20 g_aDataTables[];   // 0x0000000141E14C40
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
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects under the type names this unit uses
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
typedef void (*UModFunction)(D2UnitStrc* pUnit, unsigned char nUMod, int nArg);
extern UModFunction const g_pfn_1419F2AF8;   // 0x00000001419F2AF8
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void sub_000000014044E7B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, Record_1401B7560* pSkillsTxt, int nSkill, int nLevel);   // 0x000000014044E7B0
void sub_000000014044E510(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkill, int nLevel, int nMonLevel, int nUnused);   // 0x000000014044E510
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, void* pUnused, int* pMode, int* pX, int* pY);

__forceinline DataTables_14044EB20* GetTables(unsigned char nVersion)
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

inline AiControl_14044EB20* GetControl(D2UnitStrc* pUnit)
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
            if (g_pfn_1419F2AF8)
                g_pfn_1419F2AF8(pUnit, nUMod, 0);
            return;
        }
    }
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

inline unsigned char ClampPetType(unsigned char nVersion, unsigned char nType)
{
    if (nType >= GetTables(nVersion)->nPetTypeCount)
        nType = 0;
    return nType;
}

inline unsigned char ClampT(DataTables_14044EB20* pTables, int nType)
{
    return nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampU(DataTables_14044EB20* pTables, unsigned char nType)
{
    return nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampV(DataTables_14044EB20* pTables, unsigned char nType)
{
    if (nType >= pTables->nPetTypeCount)
        nType = 0;
    return nType;
}
inline unsigned char ClampW(DataTables_14044EB20* pTables, int nType)
{
    if (nType >= pTables->nPetTypeCount)
        nType = 0;
    return nType;
}
inline int ClampI1(DataTables_14044EB20* pTables, int nType)
{
    return static_cast<unsigned char>(nType >= pTables->nPetTypeCount ? 0 : nType);
}
inline int ClampI2(DataTables_14044EB20* pTables, int nType)
{
    if (nType >= pTables->nPetTypeCount)
        nType = 0;
    return static_cast<unsigned char>(nType);
}
inline unsigned char ClampI3(DataTables_14044EB20* pTables, unsigned char nType)
{
    return nType >= pTables->nPetTypeCount ? 0 : nType;
}
inline unsigned char ClampI4(DataTables_14044EB20* pTables, int nType)
{
    if (nType >= pTables->nPetTypeCount)
        return 0;
    return nType;
}
inline unsigned char ClampI5(DataTables_14044EB20* pTables, int nType)
{
    if (nType < pTables->nPetTypeCount)
        return nType;
    return 0;
}
template <class T> inline void ClampRef(DataTables_14044EB20* pTables, T& nType) { if (nType >= (int)pTables->nPetTypeCount) nType = 0; }
typedef DataTables_14044EB20 DTT;
inline void ClampRefB(DTT* p, unsigned char& n) { if (n >= p->nPetTypeCount) n = 0; }
inline unsigned char PA(DTT* p, unsigned char n) { if (n >= p->nPetTypeCount) n = 0; return n; }
inline unsigned char PB(DTT* p, unsigned char n) { if (n >= p->nPetTypeCount) return 0; return n; }
inline unsigned char PC(DTT* p, unsigned char n) { return n < p->nPetTypeCount ? n : 0; }
inline unsigned char PD(DTT* p, int n) { if (n >= p->nPetTypeCount) n = 0; return n; }
inline unsigned char PE(DTT* p, int n) { if (n >= p->nPetTypeCount) n = 0; unsigned char c = n; return c; }
inline unsigned char PF(DTT* p, unsigned int n) { return (int)n >= p->nPetTypeCount ? 0u : n; }
inline bool IsPet(DTT* p, int n) { return n >= 0 && n < p->nPetTypeCount; }
#define PB1 if ((int)n >= p->nPetTypeCount) return 0u; return n;
typedef int PT;
inline unsigned char PG(DTT* p, PT n) { PB1 }
inline PT PH(DTT* p, PT n) { PB1 }
inline int GetPetCount(unsigned char nVersion) { return GetTables(nVersion)->nPetTypeCount; }
inline unsigned char ClampP1(unsigned char nVersion, int nType) { return nType >= GetPetCount(nVersion) ? 0 : nType; }
inline unsigned char ClampP2(unsigned char nVersion, unsigned char nType) { if (nType >= GetPetCount(nVersion)) nType = 0; return nType; }
inline unsigned char ClampP3(unsigned char nVersion, int nType) { if (nType >= GetPetCount(nVersion)) nType = 0; return nType; }
inline int ClampP4(unsigned char nVersion, int nType) { return nType < 0 || nType >= GetPetCount(nVersion) ? 0 : nType; }
inline int ClampP5(unsigned char nVersion, int nType) { return nType < GetPetCount(nVersion) ? nType : 0; }
inline int GetSummonLevel(unsigned char nVersion, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    if (nLevel <= 0)
        return 0;
    return pSkillsTxt->nSumLevel + (nLevel - 1) * pSkillsTxt->nSumLevelPerLevel;
}

inline int GetMaxLevel(unsigned char nVersion)
{
    return GetTables(nVersion)->pLimit_1500[0];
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

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
inline int Max(int a, int b) { return a > b ? a : b; }
inline int Min(int a, int b) { return a < b ? a : b; }
inline int Clamp(int n, int a, int b) { if (n < a) n = a; if (n > b) n = b; return n; }
inline int Clamp2(int n, int a, int b) { const int m = n > a ? n : a; return m < b ? m : b; }
inline int Clamp3(int n, int a, int b) { if (n <= a) n = a; if (n >= b) n = b; return n; }
inline int Max2(int a, int b) { return a < b ? b : a; }
inline int Min2(int a, int b) { return b < a ? b : a; }
inline int Max3(int a, int b) { if (a > b) return a; return b; }
inline int Min3(int a, int b) { if (a < b) return a; return b; }
inline int CapLevel(unsigned char nVersion, int nLevel)
{
    const int nMax = GetMaxLevel(nVersion);
    return Min(Max(nLevel, 1), nMax);
}
inline int CapLevel2(unsigned char nVersion, int nLevel)
{
    const int nMax = GetMaxLevel(nVersion);
    int n = 1;
    if (nLevel > 1)
        n = nLevel;
    return n < nMax ? n : nMax;
}
inline int CapLevel3(unsigned char nVersion, int nLevel)
{
    const int nMax = GetMaxLevel(nVersion);
    if (nLevel <= 1)
        nLevel = 1;
    if (nLevel >= nMax)
        nLevel = nMax;
    return nLevel;
}
inline int CapLevel4(unsigned char nVersion, int nLevel)
{
    return D2_MAX(nLevel, 1) < GetMaxLevel(nVersion) ? D2_MAX(nLevel, 1) : GetMaxLevel(nVersion);
}
inline int GetSummonLevel2(unsigned char nVersion, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, nSkill);
    if (pSkillsTxt)
    {
        if (nLevel <= 0)
            return 0;
        return (nLevel - 1) * pSkillsTxt->nSumLevelPerLevel + pSkillsTxt->nSumLevel;
    }
    return 0;
}
// SKILLS_SrvDo049_ShadowWarrior_Master (1.14d 0x005D6E70, body from Iblis-Codex): makes the assassin's shadow beside the unit, equips
// it for its level and ends it when the skill's time is over.
// 0x000000014044EB20
int sub_000000014044EB20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    SetFlagEx(pUnit);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    int nMode;
    // the fourth argument is never read, and the link removed it
    const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, reinterpret_cast<void*>(-1), &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    unsigned int nType = pSkillsTxt->nPetType;
    DataTables_14044EB20* pTables = GetTables(pGame->nItemsTxtVersion);
    D2SummonArgStrc tArg;
    if (pSkillsTxt)
        tArg.dwFlags = 0;
    tArg.n12 = 0;
    tArg.nX = 0;
    tArg.nY = 0;
    tArg.n2C = 0;
    tArg.pOwner = pUnit;
    tArg.nMonster = nMonster;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    nType = PH(pTables, nType);
    tArg.nPetType = static_cast<unsigned char>(nType);
    tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return 0;
    sub_0000000140254410(pPet, 12, GetStat(pUnit, 12, 0), 0);
    sub_000000014044E7B0(pGame, pUnit, pPet, pSkillsTxt, nSkill, nLevel);
    const int nMonLevel = CapLevel4(pGame->nItemsTxtVersion, GetSummonLevel(pGame->nItemsTxtVersion, nSkill, nLevel));
    sub_000000014044E510(pGame, pUnit, pPet, nSkill, nLevel, nMonLevel, 0);
    RemoveEvents(pGame, pPet, 2);
    Event(pGame, pPet, 2, pGame->frame + 20, nullptr, 0, 0, 0);
    const short nState = pSkillsTxt->nAuraState;
    if (nState > 0 && nState < GetTables(pGame->nItemsTxtVersion)->nStates)
        sub_000000014029D1C0(pPet, nState, 1);
    sub_0000000140281150(pPet, pUnit);
    const int nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraLenCalc, nSkill, nLevel);
    if (nDuration > 0)
    {
        Event(pGame, pPet, 7, pGame->frame + nDuration, nullptr, 21, 0, 0);
        AddUMod(pPet, 21);
    }
    sub_00000001404367B0(pGame, pPet, nullptr, GetNode(pUnit));
    return 1;
}
