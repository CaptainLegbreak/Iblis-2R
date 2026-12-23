// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2SkillStrc
{
    char unk0x00[0x24];
    int nParam1;                            // 0x24
    char unk0x28[0x4];
    int nTargetType;                            // 0x2C
    int nTargetGUID;                            // 0x30
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int dwUnitId;                           // 0x008
    char unk0x0C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xC0];
    D2SkillListStrc* pSkills;               // 0x100
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2ActiveRoomStrc;
struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x070
    char unk0x74[0xC];
    int dwAuraLenCalc;                      // 0x080
    int dwAuraRangeCalc;                    // 0x084
    char unk0x88[0x1A];
    short wAuraTargetState;                 // 0x0A2
    char unk0xA4[0xEC];
    int nCalc0x190;                         // 0x190
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
// keeps the nearest id above the last one, and the smallest one for when there is none above
struct NextTarget
{
    D2UnitStrc* pNext;                      // 0x00
    unsigned int nNextId;                   // 0x08
    D2UnitStrc* pFirst;                     // 0x10
    unsigned int nFirstId;                  // 0x18
    unsigned int nLastId;                   // 0x1C
    unsigned int nSeen;                     // 0x20

    NextTarget(unsigned int nLast) : pNext(nullptr), nNextId(0xFFFFFFFF), pFirst(nullptr), nFirstId(0xFFFFFFFF), nLastId(nLast), nSeen(0) {}
};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140282B00(D2UnitStrc* pUnit);   // 0x0000000140282B00
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
struct Context_1403AE280;
struct Item_1403AE280;
int sub_00000001403AE280(Context_1403AE280* pContext, Item_1403AE280* pUnit);   // 0x00000001403AE280

int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pGame || !pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known, 0 and 1 are what the solved callers of the same helper use
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, 0, 1);
}

// Finds the next target around the unit after the last one.
inline D2UnitStrc* SKILLS_FindNextTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, unsigned int dwFilter, unsigned int nLast)
{
    NextTarget tNext(nLast);
    SKILLS_FindTargetsAtPosition(pGame, pUnit, 0, 0, nRange, dwFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*, D2UnitStrc*)>(sub_00000001403AE280), &tNext, 0);
    if (!tNext.pNext)
        tNext.pNext = tNext.pFirst;
    return tNext.pNext;
}

// Gives the skill's target: the unit's own when it is in reach, the one kept in the skill, or the next one around.
// Keeps the choice in the skill.
// 0x0000000140474290
D2UnitStrc* sub_0000000140474290(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pSkill)
        return nullptr;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (pTarget && !sub_0000000140283680(pUnit, pTarget, pUnit->dwUnitType == 1 ? 3 : 1, nullptr))
        pTarget = nullptr;
    if (!pTarget && pSkill->nTargetType != 6)
        pTarget = sub_00000001403772D0(pGame, pSkill->nTargetType, pSkill->nTargetGUID);
    if (!pTarget)
    {
        const int nReach = sub_0000000140282B00(pUnit) + 4;
        pTarget = SKILLS_FindNextTarget(pGame, pUnit, nReach, 0x10A783, 0xFFFFFFFF);
    }
    if (pTarget)
    {
        pSkill->nTargetType = pTarget->dwUnitType;
        pSkill->nTargetGUID = pTarget->dwUnitId;
    }
    else
    {
        pSkill->nTargetType = 6;
    }
    return pTarget;
}
