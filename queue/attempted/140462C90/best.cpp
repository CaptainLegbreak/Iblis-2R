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

struct D2SkillsTxt
{
    char unk0x00[0x6E];
    short nSrvOverlay;                      // 0x06E
    char unk0x70[0x120];
    int dwCalc190;                          // 0x190
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};

struct D2DataTablesStrc
{
    char unk0x00[0x1268];
    int nOverlayCount;                      // 0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int nTargetGUID;                        // 0x18
    int nExpireFrame;                       // 0x1C
    void* unk0x20;
    void* unk0x28;
};
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
void sub_00000001403399D0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiCommand* pCommand);   // 0x00000001403399D0
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

// Gives the monster an order about its target for the length of the skill, and shows the skill's overlay on the target.
// 0x0000000140462C90
int sub_0000000140462C90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    if (pUnit->dwUnitType != 1)
        return 0;
    AiCommand tCommand;
    const int nCalc = pSkillsTxtRecord->dwCalc190;
    tCommand.nTargetType = pTarget->dwUnitType;
    tCommand.nCommand = 1;
    tCommand.nTargetGUID = pTarget->id;
    const int nLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, nCalc, nSkillId, nSkillLevel);
    tCommand.nExpireFrame = (nLength < 1 ? 1 : nLength) + pGame->frame;
    sub_00000001403399D0(pGame, pUnit, &tCommand);
    if (pSkillsTxtRecord->nSrvOverlay > 0 && pSkillsTxtRecord->nSrvOverlay < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nOverlayCount)
        UNITS_SetOverlay(pTarget, pSkillsTxtRecord->nSrvOverlay);
    return 1;
}
