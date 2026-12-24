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
    char unk0x10[0x28];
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
    char unk0x00[0x1500];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0;   // 0x0000000141E156B0
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern _RTL_SRWLOCK g_0000000141E15748;   // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*);   // 0x0000000140BC8000
void sub_00000001402AA2B0(Unit*);   // 0x00000001402AA2B0
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*);   // 0x0000000140250F10
int sub_0000000140250EA0(StatList*, int, StatRecord*);   // 0x0000000140250EA0
Unit* sub_0000000140365500(Game*, Unit*, int, int);   // 0x0000000140365500
void sub_00000001403BAAC0(Unit*, unsigned short, int);   // 0x00000001403BAAC0

inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pList = pUnit->stats;
    if (!pList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pList, (nStat << 16) + nLayer, pRecord);
}

inline int STATLIST_GetUnitBaseStat(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_0000000140250EA0(pUnit->stats, (nStat << 16) + nLayer, pRecord);
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}

inline const int& DATATBLS_GetMaxLevel(unsigned char nDataSet)
{
    return DATATBLS_GetDataTables(nDataSet)->pLimit_1500[0];
}

// The skill's level, held between 0 and the data's highest level. Both are read again from memory where they are used.
inline int GetSkillLevel(Unit* pUnit, Skill* pSkill)
{
    unsigned char nDataSet = pUnit->nDataSet;
    const volatile int* pLevel = &pSkill->nSkillLevel;
    int nLevel = *pLevel;
    const int* pMax = &DATATBLS_GetMaxLevel(nDataSet);
    int nClamped = nLevel > 0 ? nLevel : 0;
    if (nClamped >= *pMax)
    {
        D2_ASSERT((unsigned char)(nDataSet - 1) <= 2);
        nClamped = *(const volatile int*)pMax;
    }
    return nClamped;
}

inline void SendSkill(Unit* pUnit, unsigned short nSkillId, unsigned char nSkillLevel)
{
    AcquireSRWLockExclusive(&g_0000000141E15748);
    Packet* pPacket = (Packet*)sub_0000000140BC8000(&g_0000000141E156B0);
    ReleaseSRWLockExclusive(&g_0000000141E15748);
    memset(pPacket, 0, sizeof(*pPacket));
    pPacket->nHeader = 0x21;
    pPacket->nSkillId = nSkillId;
    pPacket->nSkillLevel = nSkillLevel;
    if (!pUnit->pHead)
        pUnit->pHead = pPacket;
    if (pUnit->pTail)
        pUnit->pTail->pNext = pPacket;
    pUnit->pTail = pPacket;
    sub_00000001402AA2B0(pUnit);
}

// 0x000000014039E800
void sub_000000014039E800(Game* pGame, Unit* pPlayer)
{
    Unit* pMerc = sub_0000000140365500(pGame, pPlayer, 7, 0);
    if (!pMerc)
        return;

    sub_00000001403BAAC0(pMerc, 0x0C, STATLIST_UnitGetStatValue(pMerc, 0x0C, 0));
    sub_00000001403BAAC0(pMerc, 0x00, STATLIST_GetUnitBaseStat(pMerc, 0x00, 0));
    sub_00000001403BAAC0(pMerc, 0x02, STATLIST_GetUnitBaseStat(pMerc, 0x02, 0));
    sub_00000001403BAAC0(pMerc, 0x07, STATLIST_GetUnitBaseStat(pMerc, 0x07, 0));
    sub_00000001403BAAC0(pMerc, 0x06, STATLIST_UnitGetStatValue(pMerc, 0x06, 0));
    sub_00000001403BAAC0(pMerc, 0x1F, STATLIST_GetUnitBaseStat(pMerc, 0x1F, 0));
    sub_00000001403BAAC0(pMerc, 0x0D, STATLIST_UnitGetStatValue(pMerc, 0x0D, 0));
    sub_00000001403BAAC0(pMerc, 0x1E, STATLIST_UnitGetStatValue(pMerc, 0x1E, 0));
    sub_00000001403BAAC0(pMerc, 0x17, STATLIST_GetUnitBaseStat(pMerc, 0x17, 0));
    sub_00000001403BAAC0(pMerc, 0x15, STATLIST_GetUnitBaseStat(pMerc, 0x15, 0));
    sub_00000001403BAAC0(pMerc, 0xB9, STATLIST_GetUnitBaseStat(pMerc, 0xB9, 0));
    sub_00000001403BAAC0(pMerc, 0x18, STATLIST_GetUnitBaseStat(pMerc, 0x18, 0));
    sub_00000001403BAAC0(pMerc, 0x16, STATLIST_GetUnitBaseStat(pMerc, 0x16, 0));
    sub_00000001403BAAC0(pMerc, 0xBA, STATLIST_GetUnitBaseStat(pMerc, 0xBA, 0));
    sub_00000001403BAAC0(pMerc, 0x27, STATLIST_GetUnitBaseStat(pMerc, 0x27, 0));
    sub_00000001403BAAC0(pMerc, 0x29, STATLIST_GetUnitBaseStat(pMerc, 0x29, 0));
    sub_00000001403BAAC0(pMerc, 0x2B, STATLIST_GetUnitBaseStat(pMerc, 0x2B, 0));
    sub_00000001403BAAC0(pMerc, 0x2D, STATLIST_GetUnitBaseStat(pMerc, 0x2D, 0));

    if (!pMerc->pPath)
        return;
    for (Skill* pSkill = pMerc->pPath->first; pSkill; pSkill = pSkill->pNextSkill)
    {
        const unsigned short nSkillId = pSkill->pSkillsTxt->nSkillId;
        SendSkill(pMerc, nSkillId, (unsigned char)GetSkillLevel(pMerc, pSkill));
    }
}
