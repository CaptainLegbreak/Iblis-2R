#include "D2Assert.h"

struct D2GameStrc;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char unk0x02[0x32];
    signed char nAuraTargetState;                     // 0x34
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    int nMode;                              // 0x10
    char unk0x14[0x38];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xFC];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_000000014028F730(D2UnitStrc* pUnit);   // 0x000000014028F730
struct Unit_140255BE0;
int sub_0000000140255BE0(Unit_140255BE0* pUnit, unsigned int nItemType);   // 0x0000000140255BE0
// iblis: differs the image tests only the low 32 bits of the result here; the definition returns the pointer whole
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nVelocity, int nArg5, int nArg6, unsigned char bArg7, unsigned short nArg8);   // 0x00000001403D4A30
// iblis: differs the image moves the third argument as a 64-bit pointer here; the three units that declare it int pass a constant 0

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}

inline bool DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    return DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId);
}

inline int UNITS_GetWeaponRange(D2UnitStrc* pUnit)
{
    int nRange = (sub_000000014028F730(pUnit) != 0) + 1;
    if (pUnit->dwUnitType == 0 && (nRange == 1 || sub_0000000140255BE0(reinterpret_cast<Unit_140255BE0*>(pUnit), 39)))
        return 1;
    return nRange;
}

inline int SKILLS_GetRange(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pSkill->pSkillsTxt)
        return 0;
    int nRange = pSkill->pSkillsTxt->nAuraTargetState;
    if (nRange == 3)
        nRange = UNITS_GetWeaponRange(pUnit);
    return nRange;
}

// Has a hireling use a skill on a target, or walk to the target first when the skill is a melee one out of reach.
// 0x000000014043FB40
int sub_000000014043FB40(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId, int bInRange, D2UnitStrc* pTarget, int nX, int nY)
{
    if (pTarget && (pTarget == pOwner || pTarget == pUnit))
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    if (!pSkill)
        return 0;
    if (pTarget)
    {
        if (!(pTarget->dwFlags & 4))
            return 0;
        if (DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
            return 0;
    }
    if (SKILLS_GetRange(pUnit, pSkill) == 1)
    {
        if (bInRange)
            return AITACTICS_UseSkill(pGame, pUnit, pSkill->nMode, nSkillId, pTarget, nX, nY, 0);
        return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 1, 4);
    }
    return AITACTICS_UseSkill(pGame, pUnit, pSkill->nMode, nSkillId, pTarget, nX, nY, 0);
}
