#include "D2Assert.h"

struct D2SkillsTxtRow_14018F500
{
    short nSkillId;                             // 0x00
};

struct Skill
{
    D2SkillsTxtRow_14018F500* pSkillsTxt;       // 0x00
    Skill* pNextSkill;                          // 0x08
    char unk0x10[4];
    unsigned int flags;                       // 0x14
    char unk0x18[0xC];
    int nParam1;                                // 0x24
    int nParam2;                                // 0x28
    char unk0x2C[0x14];
    int nSkillLevel;                            // 0x40
    char unk0x3C[8];
    int nOwnerGUID;                             // 0x4C
    char unk0x48[4];
    int bExcluded;                              // 0x54
};

struct SkillList_14018F500
{
    Skill* pFirstSkill;                         // 0x00
};

struct Vector3_14018F500
{
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
};

struct Motion_14018F500
{
    int unk0x00;                                // 0x00
    Vector3_14018F500 tVelocity;                // 0x04
};

struct Gfx_14018F500
{
    char unk0x00[0x448];
    Motion_14018F500* pMotion;                  // 0x448
};

struct D2UnitStrc
{
    int dwUnitType;                                   // 0x000
    int dwClassId;                                // 0x004
    char unk0x08[0x4C];
    int dwSeqSpeed;                              // 0x054
    char unk0x58[0x20];
    Gfx_14018F500* p78Holder;                        // 0x078
    char unk0x80[0x80];
    SkillList_14018F500* pHolder;               // 0x100
    char unk0x108[0xB5];
    unsigned char tableIndex;                      // 0x1BD
};

struct Unit_14018E4A0;
struct Record_1400670E0;
struct Registry_140244490;

struct MonStatsRow_14018F500
{
    char unk0x00[0x32];
    short nBaseId;                              // 0x32
};

struct DataTables_14018F500
{
    char unk0x00[0xF60];
    int nMonStatsTxtRecordCount;                // 0xF60
};

struct D2DataTablesSlotStrc
{
    DataTables_14018F500* pDataTables;          // 0x00
    void* pUnused;                              // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct LeapEvent_14018F500
{
    D2UnitStrc* pUnit;                                // 0x00
    int nSkillId;                               // 0x08
    int nPhase;                                 // 0x0C
    int unk0x10 = -1;                           // 0x10
    bool unk0x14 = false;                       // 0x14
};

int sub_000000014018E4A0(Unit_14018E4A0* pUnit, Skill* pSkill);   // 0x000000014018E4A0
// iblis: differs the call here also passes the skill in rdx, which the definition never reads
void sub_000000014018E520(D2UnitStrc* pUnit, Skill* pSkill);   // 0x000000014018E520
void SKILLSBAR_EndLeapPath(D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014018EA50
int SKILLSBAR_UpdateLeap(D2UnitStrc* pUnit, Skill* pSkill);   // 0x000000014018EC60
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nClassId);   // 0x00000001400670E0
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pEvent, const void* pArgs);   // 0x000000014006E4A0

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
    LeapEvent_14018F500 tEvent;
    tEvent.pUnit = pUnit;
    tEvent.nSkillId = pSkill->pSkillsTxt->nSkillId;
    tEvent.nPhase = nPhase;
    sub_000000014006E4A0(reinterpret_cast<char*>(sub_0000000140244490()) + 0x288, &tEvent);
}

__forceinline void StopLeap(D2UnitStrc* pUnit)
{
    pUnit->dwSeqSpeed = 0x100;
    Gfx_14018F500* p78Holder = pUnit->p78Holder;
    if (p78Holder && p78Holder->pMotion)
    {
        Motion_14018F500* pMotion = p78Holder->pMotion;
        pMotion->tVelocity.x = 0;
        pMotion->tVelocity.y = 0;
        pMotion->tVelocity.z = 0;
    }
}

// The client's leap: moves the unit along while flag 0x100 is on, lands it when flag 2 is on, starts the jump on flag 0x80.
// 0x000000014018F500
int sub_000000014018F500(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Skill* pSkill = GetHighestLevelSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;

    const unsigned int flags = pSkill->flags;
    bool bUpdated = false;
    if (flags & 0x100)
    {
        bUpdated = SKILLSBAR_UpdateLeap(pUnit, pSkill) != 0;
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
            MonStatsRow_14018F500* pMonStats = reinterpret_cast<MonStatsRow_14018F500*>(sub_00000001400670E0(nVersion, nBaseId));
            if (pMonStats)
                nBaseId = pMonStats->nBaseId;
            if (nBaseId >= 0 && nBaseId < GetMonStatsTxtRecordCount(nVersion) && static_cast<short>(nBaseId) == 78 && bUpdated)
                return 1;
        }
        SKILLSBAR_EndLeapPath(pUnit, pSkill->nParam1, pSkill->nParam2);
        pSkill->flags = 0;
        return 1;
    }

    if (flags & 0x80)
    {
        sub_000000014018E4A0(reinterpret_cast<Unit_14018E4A0*>(pUnit), pSkill);
        sub_000000014018E520(pUnit, pSkill);
        NotifyLeap(pUnit, pSkill, 1);
        return 1;
    }

    if (pUnit->dwUnitType != 1)
        pSkill->flags = 0x1000;
    return 1;
}
