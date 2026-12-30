#include "D2Assert.h"
struct Record_1400C5F30 { char aData[0x1CC]; };
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct RangeList_140281F10; int sub_0000000140281F10(RangeList_140281F10*,unsigned int,int,int,int,int); // 0x0000000140281F10
// iblis: differs the same object under the type this unit uses
struct Game404CE0
{
    char p000[0x106];
    unsigned char version;                  // 0x106
    char p107[0x69];
    int frame;                              // 0x170
    char p174[0x17AE8 - 0x174];
    char tDamageLog[8];                     // 0x17AE8
};
struct Unit404CE0
{
    int type;                               // 0x000
    int classId;                            // 0x004
    int id;                                 // 0x008
    char p00C[0x120];
    int owner;                              // 0x12C
};
inline int UNITS_GetUnitType(Unit404CE0* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}
inline unsigned int UNITS_GetClassId(Unit404CE0* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->classId;
}
inline int UNITS_GetUnitId(Unit404CE0* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
inline unsigned int UNITS_GetSkillContext(Unit404CE0* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->owner;
}

// Notes a missile's hit on a target for the missiles that may hit the same one again only after a while.
// 0x00000001403AC460
void sub_00000001403AC460(Game404CE0* pGame, Unit404CE0* pMissile, Unit404CE0* pTarget)
{
    Record_1400C5F30* pStats = sub_00000001400C5F30(pGame->version, UNITS_GetClassId(pMissile));
    D2_ASSERT(pStats);
    if (!pStats->aData[0x1B0] || !pTarget)
        return;
    const int nDelay = (unsigned char)pStats->aData[0x1B1];
    const int nFrame = pGame->frame;
    const int nTargetType = UNITS_GetUnitType(pTarget);
    const int nTargetId = UNITS_GetUnitId(pTarget);
    const int nContext = UNITS_GetSkillContext(pMissile);
    sub_0000000140281F10((RangeList_140281F10*)&pGame->tDamageLog, nContext, nTargetId, nTargetType, nFrame, nDelay);
}
