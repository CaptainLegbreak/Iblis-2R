#include "D2Assert.h"

struct D2SkillsTxtRow
{
    short nSkillId;                             // 0x00
};

struct Skill
{
    D2SkillsTxtRow* pSkillsTxt;                 // 0x00
    Skill* pNextSkill;                          // 0x08
    char unk0x10[4];
    unsigned int flags;                         // 0x14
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

struct SkillList
{
    Skill* pFirstSkill;                         // 0x00
};

struct Vector3_1401D2120
{
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
};

struct Motion_1401D2120
{
    int unk0x00;
    Vector3_1401D2120 tVelocity;                // 0x04
};

struct Gfx_1401D2120
{
    char unk0x00[0x448];
    Motion_1401D2120* pMotion;                  // 0x448
};

struct Unit_1401D08F0;
struct Registry_14028B4C0;

struct D2UnitStrc
{
    int dwUnitType;                             // 0x000
    int dwClassId;                              // 0x004
    char unk0x08[0x4C];
    int dwSeqSpeed;                             // 0x054
    char unk0x58[0x20];
    Gfx_1401D2120* p78Holder;                   // 0x078
    char unk0x80[0x80];
    SkillList* pHolder;                         // 0x100
    char unk0x108[0x24];
    int nOwnerGUID;                             // 0x12C
    char unk0x130[0x8D];
    unsigned char tableIndex;                   // 0x1BD
};

struct Tables_1401D2120
{
    char unk0x0000[0x1160];
    int missileCount;                           // 0x1160
};
struct D2DataTablesSlotStrc
{
    Tables_1401D2120* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[];    // 0x0000000141E14C40

struct LeapEvent_1401D2120
{
    D2UnitStrc* pUnit;                          // 0x00
    int nSkillId;                               // 0x08
    int nPhase;                                 // 0x0C
    int unk0x10 = -1;                           // 0x10
    bool unk0x14 = false;                       // 0x14
};

int sub_00000001401D10B0(D2UnitStrc* pUnit, Skill* pSkill);   // 0x00000001401D10B0
void sub_00000001401D1F70(D2UnitStrc* pUnit, Skill* pSkill, int nUnused, int* pState);   // 0x00000001401D1F70
void sub_00000001401BB980(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissile, int nVersion, int nSkill, int nLevel, int nOwner, int nVelocity);   // 0x00000001401BB980
int sub_0000000140200DF0(D2UnitStrc* pUnit, int nSkill);   // 0x0000000140200DF0
void sub_00000001401D08F0(Unit_1401D08F0* pUnit, Skill* pSkill);   // 0x00000001401D08F0
void sub_00000001401D0970(D2UnitStrc* pUnit, Skill* pSkill);   // 0x00000001401D0970
void sub_00000001401D0EA0(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001401D0EA0
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pEvent, const void* pArgs);   // 0x00000001400780C0

__forceinline Tables_1401D2120* DATATBLS_Get(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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

__forceinline void StopLeap(D2UnitStrc* pUnit)
{
    pUnit->dwSeqSpeed = 0x100;
    Gfx_1401D2120* p78Holder = pUnit->p78Holder;
    if (p78Holder && p78Holder->pMotion)
    {
        Motion_1401D2120* pMotion = p78Holder->pMotion;
        pMotion->tVelocity.x = 0;
        pMotion->tVelocity.y = 0;
        pMotion->tVelocity.z = 0;
    }
}

// 0x00000001401D2120
int sub_00000001401D2120(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Skill* pSkill = GetHighestLevelSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;

    const unsigned int flags = pSkill->flags;
    bool bUpdated = false;
    int nState = 0;
    const unsigned char nVersion = pUnit->tableIndex;
    if (flags & 0x100)
    {
        bUpdated = sub_00000001401D10B0(pUnit, pSkill) != 0;
        if (bUpdated)
        {
            if (pUnit->dwUnitType == 0)
            {
                const int nMissile = sub_0000000140200DF0(pUnit, nSkillId);
                if (nMissile >= 0 && nMissile < DATATBLS_Get(nVersion)->missileCount)
                    sub_00000001401BB980(pUnit, pUnit, nMissile, nVersion, nSkillId, nSkillLevel, pUnit->nOwnerGUID, 0);
            }
            sub_00000001401D1F70(pUnit, pSkill, 0, &nState);
        }
        else if (!(flags & 2))
            return 0;
    }

    if (flags & 2)
    {
        if (!bUpdated)
        {
            StopLeap(pUnit);
            sub_00000001401D1F70(pUnit, pSkill, 0, &nState);
        }

        sub_00000001401D0EA0(pUnit, pSkill->nParam1, pSkill->nParam2);
        pSkill->flags = 0;
        return 1;
    }

    if (flags & 0x80)
    {
        sub_00000001401D08F0(reinterpret_cast<Unit_1401D08F0*>(pUnit), pSkill);
        sub_00000001401D0970(pUnit, pSkill);
        LeapEvent_1401D2120 tEvent;
        tEvent.pUnit = pUnit;
        tEvent.nSkillId = pSkill->pSkillsTxt->nSkillId;
        tEvent.nPhase = 1;
        sub_00000001400780C0(reinterpret_cast<char*>(sub_000000014028B4C0()) + 0x288, &tEvent);
        return 1;
    }

    pSkill->flags = 0x1000;
    return nState;
}
