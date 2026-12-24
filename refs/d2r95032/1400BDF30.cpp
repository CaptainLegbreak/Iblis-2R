// iblis: std:c++17
#include "D2Assert.h"
#include <new>

// Hands a value on through a reference, as an optional's assignment does with the value it is given.
template<class T>
__forceinline T PassOn(T tValue)
{
    T tCopy = tValue;
    T& tSame = tCopy;
    return tSame;
}

struct StatList;
struct StatRecord;
struct SkillRecord
{
    short id;                               // 0x00
};
struct Skill
{
    SkillRecord* pRecord;                   // 0x00
    char pad08[0x3C];
    int nOwnerGUID;                         // 0x44
    char pad48[8];
};
struct SkillList
{
    Skill* pFirst;                          // 0x00
    Skill* pLeft;                           // 0x08
    Skill* pRight;                          // 0x10
    Skill* used;                            // 0x18
};
struct D2UnitStrc
{
    char pad00[0x88];
    StatList* stats;                        // 0x088
    char pad90[0x70];
    SkillList* pSkills;                     // 0x100
    char pad108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
// A skill that may be missing.
struct OptionalSkill
{
    Skill tValue;                           // 0x00
    bool bHasValue;                         // 0x50

    void reset() { bHasValue = false; }
    __forceinline void operator=(Skill&& tNew)
    {
        if (!bHasValue)
        {
            new (&tValue) Skill(static_cast<Skill&&>(tNew));
            bHasValue = true;
        }
        else
            tValue = static_cast<Skill&&>(tNew);
    }
};
struct UnitState
{
    int nLife;                              // 0x00
    int n04;                                // 0x04
    int nMana;                              // 0x08
    int n0C;                                // 0x0C
    int nStamina;                           // 0x10
    int n14;                                // 0x14
    int nRightSkill;                        // 0x18
    int nLeftSkill;                         // 0x1C
    int nRightOwner;                        // 0x20
    int nLeftOwner;                         // 0x24
    int nUsedSkill;                         // 0x28
    int nUsedOwner;                         // 0x2C
    OptionalSkill tUsed;                    // 0x30
};
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10

inline int UnitStat(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, pRecord);
}

// Notes a unit's life, mana and stamina, its two chosen skills and the one it is using.
// 0x00000001400BDF30
void sub_00000001400BDF30(const D2UnitStrc* pUnit, UnitState* pState)
{
    pState->nLife = UnitStat(pUnit, 6, 0);
    pState->nMana = UnitStat(pUnit, 8, 0);
    pState->nStamina = UnitStat(pUnit, 10, 0);
    D2_ASSERT(pUnit);
    if (const Skill* pSkill = pUnit->pSkills->pLeft)
    {
        pState->nLeftOwner = pSkill->nOwnerGUID;
        pState->nLeftSkill = pSkill->pRecord->id;
    }
    else
    {
        pState->nLeftOwner = -1;
        pState->nLeftSkill = 0;
    }
    if (const Skill* pSkill = pUnit->pSkills->pRight)
    {
        pState->nRightOwner = pSkill->nOwnerGUID;
        pState->nRightSkill = pSkill->pRecord->id;
    }
    else
    {
        pState->nRightOwner = -1;
        pState->nRightSkill = 0;
    }
    const Skill* pSkill = pUnit->pSkills ? pUnit->pSkills->used : nullptr;
    if (pSkill)
    {
        pState->nUsedOwner = pSkill->nOwnerGUID;
        pState->nUsedSkill = pSkill->pRecord->id;
        pState->tUsed = PassOn(*pSkill);
    }
    else
    {
        pState->nUsedOwner = -1;
        pState->nUsedSkill = 0;
        pState->tUsed.reset();
    }
}
