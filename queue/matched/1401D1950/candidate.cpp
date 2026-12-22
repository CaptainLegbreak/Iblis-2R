#include "D2Assert.h"

struct D2SkillsTxtRow_1401D1950
{
    short nSkillId;                             // 0x00
};

struct Skill
{
    D2SkillsTxtRow_1401D1950* pSkillsTxt;       // 0x00
    Skill* pNextSkill;                          // 0x08
    char unk0x10[4];
    unsigned int flags;                       // 0x14
    char unk0x18[0xC];
    int nParam1;                                // 0x24
    int nParam2;                                // 0x28
    char unk0x2C[0xC];
    int nSkillLevel;                            // 0x38
    char unk0x3C[8];
    int nOwnerGUID;                             // 0x44
    char unk0x48[4];
    int bExcluded;                              // 0x4C
};

struct SkillList_1401D1950
{
    Skill* pFirstSkill;                         // 0x00
};

struct Vector3_1401D1950
{
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
};

struct Motion_1401D1950
{
    int unk0x00;                                // 0x00
    Vector3_1401D1950 tVelocity;                // 0x04
};

struct Gfx_1401D1950
{
    char unk0x00[0x448];
    Motion_1401D1950* pMotion;                  // 0x448
};

struct D2UnitStrc
{
    int dwUnitType;                                   // 0x000
    int dwClassId;                                // 0x004
    char unk0x08[0x4C];
    int dwSeqSpeed;                              // 0x054
    char unk0x58[0x20];
    Gfx_1401D1950* p78Holder;                        // 0x078
    char unk0x80[0x80];
    SkillList_1401D1950* pHolder;               // 0x100
    char unk0x108[0xB5];
    unsigned char tableIndex;                      // 0x1BD
};

struct Unit_1401D08F0;
struct Record_14006CAE0;
struct Registry_14028B4C0;

struct MonStatsRow_1401D1950
{
    char unk0x00[0x32];
    short nBaseId;                              // 0x32
};

struct DataTables_1401D1950
{
    char unk0x00[0xF98];
    int nMonStatsTxtRecordCount;                // 0xF98
};

struct D2DataTablesSlotStrc
{
    DataTables_1401D1950* pDataTables;          // 0x00
    void* pUnused;                              // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct LeapEvent_1401D1950
{
    D2UnitStrc* pUnit;                                // 0x00
    int nSkillId;                               // 0x08
    int nPhase;                                 // 0x0C
    int unk0x10 = -1;                           // 0x10
    bool unk0x14 = false;                       // 0x14
};

int sub_00000001401D08F0(Unit_1401D08F0* pUnit, Skill* pSkill);   // 0x00000001401D08F0
// iblis: differs the call here also passes the skill in rdx, which the definition never reads
void sub_00000001401D0970(D2UnitStrc* pUnit, Skill* pSkill);   // 0x00000001401D0970
void sub_00000001401D0EA0(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001401D0EA0
int sub_00000001401D10B0(D2UnitStrc* pUnit, Skill* pSkill);   // 0x00000001401D10B0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nClassId);   // 0x000000014006CAE0
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pEvent, const void* pArgs);   // 0x00000001400780C0

// The unit's best skill of this id: one of its own first, then the highest level.
__forceinline Skill* GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return nullptr;

    Skill* pSkill = pUnit->pHolder->pFirstSkill;
    if (!pSkill)
        return nullptr;

    Skill* pBest = nullptr;
    do
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && !pSkill->bExcluded)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
        pSkill = pSkill->pNextSkill;
    } while (pSkill);
    return pBest;
}

__forceinline int GetMonStatsTxtRecordCount(unsigned char nVersion)
{
    if (nVersion >= 1 && nVersion <= 3)
        return g_aDataTables[nVersion].pDataTables->nMonStatsTxtRecordCount;

    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return 0;
}

__forceinline void NotifyLeap(D2UnitStrc* pUnit, Skill* pSkill, int nPhase)
{
    LeapEvent_1401D1950 tEvent;
    tEvent.pUnit = pUnit;
    tEvent.nSkillId = pSkill->pSkillsTxt->nSkillId;
    tEvent.nPhase = nPhase;
    sub_00000001400780C0(reinterpret_cast<char*>(sub_000000014028B4C0()) + 0x288, &tEvent);
}

__forceinline void StopLeap(D2UnitStrc* pUnit)
{
    pUnit->dwSeqSpeed = 0x100;
    Gfx_1401D1950* p78Holder = pUnit->p78Holder;
    if (p78Holder && p78Holder->pMotion)
    {
        Motion_1401D1950* pMotion = p78Holder->pMotion;
        pMotion->tVelocity.x = 0;
        pMotion->tVelocity.y = 0;
        pMotion->tVelocity.z = 0;
    }
}

// The client's leap: moves the unit along while flag 0x100 is on, lands it when flag 2 is on, starts the jump on flag 0x80.
// 0x00000001401D1950
int sub_00000001401D1950(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Skill* pSkill = GetHighestLevelSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;

    const unsigned int flags = pSkill->flags;
    bool bUpdated = false;
    if (flags & 0x100)
    {
        bUpdated = sub_00000001401D10B0(pUnit, pSkill) != 0;
        if (bUpdated)
            NotifyLeap(pUnit, pSkill, 2);
        else if (!(flags & 2))
            return 0;
    }

    if (flags & 2)
    {
        if (!bUpdated && (flags & 0x100))
        {
            StopLeap(pUnit);
            NotifyLeap(pUnit, pSkill, 2);
        }

        const unsigned char nVersion = pUnit->tableIndex;
        if (pUnit->dwUnitType == 1)
        {
            int nBaseId = pUnit->dwClassId;
            MonStatsRow_1401D1950* pMonStats = reinterpret_cast<MonStatsRow_1401D1950*>(sub_000000014006CAE0(nVersion, nBaseId));
            if (pMonStats)
                nBaseId = pMonStats->nBaseId;
            if (nBaseId >= 0 && nBaseId < GetMonStatsTxtRecordCount(nVersion) && static_cast<short>(nBaseId) == 78 && bUpdated)
                return 1;
        }
        sub_00000001401D0EA0(pUnit, pSkill->nParam1, pSkill->nParam2);
        pSkill->flags = 0;
        return 1;
    }

    if (flags & 0x80)
    {
        sub_00000001401D08F0(reinterpret_cast<Unit_1401D08F0*>(pUnit), pSkill);
        sub_00000001401D0970(pUnit, pSkill);
        NotifyLeap(pUnit, pSkill, 1);
        return 1;
    }

    if (pUnit->dwUnitType != 1)
        pSkill->flags = 0x1000;
    return 1;
}
