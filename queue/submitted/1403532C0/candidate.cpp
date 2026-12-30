// Based on Iblis-Codex MONSTERAI_SendMercStats (Source/D2Game/MONSTER/MonsterAI.cpp): sends the hireling's stats to
// its owner; the skill levels are an addition of D2R.

// The helpers defined inline have no call here: the link inlined them.

#include <cstring>
#include "D2Assert.h"

struct Game;
struct StatList;
struct StatRecord;

struct Packet
{
    Packet* pNext;                          // 0x00
    unsigned char nHeader;                  // 0x08
    char unk0x09[7];
    unsigned short nSkillId;                // 0x10
    unsigned char nSkillLevel;              // 0x12
    char unk0x13[0x1D];
};

struct SkillsTxt
{
    unsigned short nSkillId;                // 0x00
};

struct Skill
{
    SkillsTxt* pSkillsTxt;                  // 0x00
    Skill* pNextSkill;                      // 0x08
    char unk0x10[0x30];
    int nSkillLevel;                        // 0x38
};

struct SkillList
{
    Skill* first;                     // 0x00
};

struct Unit
{
    char unk0x00[0x88];
    StatList* stats;                    // 0x088
    char unk0x90[0x70];
    SkillList* pPath;                       // 0x100, the skill list on a monster or player
    char unk0x108[0x60];
    Packet* pHead;                          // 0x168
    Packet* pTail;                          // 0x170
    char unk0x178[0x45];
    unsigned char nDataSet;                 // 0x1BD
};
using D2UnitStrc = Unit;

struct D2DataTablesStrc
{
    char unk0x00[0x14e0];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26430;   // 0x0000000141D26430
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern _RTL_SRWLOCK g_0000000141D264C8;   // 0x0000000141D264C8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

void* sub_0000000140B4DC60(sub_0000000140B4D810_Object*);   // 0x0000000140B4DC60
void sub_0000000140262540(Unit*);   // 0x0000000140262540
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*);   // 0x000000014020BB70
int sub_000000014020BB00(StatList*, int, StatRecord*);   // 0x000000014020BB00
Unit* sub_000000014031A090(Game*, Unit*, int, int);   // 0x000000014031A090
void sub_000000014036ED90(Unit*, unsigned short, int);   // 0x000000014036ED90

inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pList = pUnit->stats;
    if (!pList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pList, (nStat << 16) + nLayer, pRecord);
}

inline int STATLIST_GetUnitBaseStat(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_000000014020BB00(pUnit->stats, (nStat << 16) + nLayer, pRecord);
}

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}

struct ExperienceRow
{
    int aMaxLevels[9];                      // 0x00
};
struct ExperienceTable
{
    ExperienceRow* pRows;                   // 0x00
    unsigned long long nRows;               // 0x08
    __forceinline ExperienceRow& operator[](unsigned long long n) { return pRows[n]; }
};
__forceinline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    if (nClass < 0 || nClass >= 8)
        nClass = 0;
    ExperienceTable* pTable = reinterpret_cast<ExperienceTable*>(&DATATBLS_GetDataTables(nVersion)->pLimit_1500);
    return (*pTable)[0].aMaxLevels[nClass];
}
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

inline int GetSkillLevel(Unit* pUnit, Skill* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(!pUnit ? (unsigned char)0 : pUnit->nDataSet, 0));
}

inline void SendSkill(Unit* pUnit, unsigned short nSkillId, unsigned char nSkillLevel)
{
    AcquireSRWLockExclusive(&g_0000000141D264C8);
    Packet* pPacket = (Packet*)sub_0000000140B4DC60(&g_0000000141D26430);
    ReleaseSRWLockExclusive(&g_0000000141D264C8);
    memset(pPacket, 0, sizeof(*pPacket));
    pPacket->nHeader = 0x21;
    pPacket->nSkillId = nSkillId;
    pPacket->nSkillLevel = nSkillLevel;
    if (!pUnit->pHead)
        pUnit->pHead = pPacket;
    if (pUnit->pTail)
        pUnit->pTail->pNext = pPacket;
    pUnit->pTail = pPacket;
    sub_0000000140262540(pUnit);
}

// 0x00000001403532C0
void sub_00000001403532C0(Game* pGame, Unit* pPlayer)
{
    Unit* pMerc = sub_000000014031A090(pGame, pPlayer, 7, 0);
    if (!pMerc)
        return;

    sub_000000014036ED90(pMerc, 0x0C, STATLIST_UnitGetStatValue(pMerc, 0x0C, 0));
    sub_000000014036ED90(pMerc, 0x00, STATLIST_GetUnitBaseStat(pMerc, 0x00, 0));
    sub_000000014036ED90(pMerc, 0x02, STATLIST_GetUnitBaseStat(pMerc, 0x02, 0));
    sub_000000014036ED90(pMerc, 0x07, STATLIST_GetUnitBaseStat(pMerc, 0x07, 0));
    sub_000000014036ED90(pMerc, 0x06, STATLIST_UnitGetStatValue(pMerc, 0x06, 0));
    sub_000000014036ED90(pMerc, 0x1F, STATLIST_GetUnitBaseStat(pMerc, 0x1F, 0));
    sub_000000014036ED90(pMerc, 0x0D, STATLIST_UnitGetStatValue(pMerc, 0x0D, 0));
    sub_000000014036ED90(pMerc, 0x1E, STATLIST_UnitGetStatValue(pMerc, 0x1E, 0));
    sub_000000014036ED90(pMerc, 0x17, STATLIST_GetUnitBaseStat(pMerc, 0x17, 0));
    sub_000000014036ED90(pMerc, 0x15, STATLIST_GetUnitBaseStat(pMerc, 0x15, 0));
    sub_000000014036ED90(pMerc, 0xB9, STATLIST_GetUnitBaseStat(pMerc, 0xB9, 0));
    sub_000000014036ED90(pMerc, 0x18, STATLIST_GetUnitBaseStat(pMerc, 0x18, 0));
    sub_000000014036ED90(pMerc, 0x16, STATLIST_GetUnitBaseStat(pMerc, 0x16, 0));
    sub_000000014036ED90(pMerc, 0xBA, STATLIST_GetUnitBaseStat(pMerc, 0xBA, 0));
    sub_000000014036ED90(pMerc, 0x27, STATLIST_GetUnitBaseStat(pMerc, 0x27, 0));
    sub_000000014036ED90(pMerc, 0x29, STATLIST_GetUnitBaseStat(pMerc, 0x29, 0));
    sub_000000014036ED90(pMerc, 0x2B, STATLIST_GetUnitBaseStat(pMerc, 0x2B, 0));
    sub_000000014036ED90(pMerc, 0x2D, STATLIST_GetUnitBaseStat(pMerc, 0x2D, 0));

    if (!pMerc->pPath)
        return;
    for (Skill* pSkill = pMerc->pPath->first; pSkill; pSkill = pSkill->pNextSkill)
    {
        const unsigned short nSkillId = pSkill->pSkillsTxt->nSkillId;
        SendSkill(pMerc, nSkillId, (unsigned char)GetSkillLevel(pMerc, pSkill));
    }
}
