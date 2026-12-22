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

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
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
    short nAuraTargetState;                 // 0x0A2
    char unk0xA4[0xF4];
    int dwCalc198;                          // 0x198
};

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStateCount;                      // 0x2D0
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
struct WarSkillUse
{
    int nCharges;                           // 0x00
    int nSkillId;                           // 0x04
    int nSkillLevel;                        // 0x08
    int nLength;                            // 0x0C
    const D2SkillsTxt* pSkillsTxtRecord;    // 0x10
};
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
void sub_0000000140456710(D2GameStrc* pGame, D2UnitStrc* pCaster, D2UnitStrc* pTarget, WarSkillUse* pUse);   // 0x0000000140456710
bool sub_00000001403ACF10(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
int sub_0000000140456A10(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x0000000140456A10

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
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, 0, 1);
}

// Uses one charge of a warlock skill on the target, then on every aura target around it.
// 0x0000000140456AB0
int sub_0000000140456AB0(D2GameStrc* pGame, D2UnitStrc* pCaster, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pCaster);
    if (!pTarget)
        return 0;
    const D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt || pSkillsTxt->nAuraTargetState < 0 || pSkillsTxt->nAuraTargetState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStateCount)
        return 0;
    WarSkillUse use = {
        sub_00000001402C1610(pGame->nItemsTxtVersion, pCaster, pSkillsTxt->dwCalc198, nSkillId, nSkillLevel),
        nSkillId,
        nSkillLevel,
        sub_00000001402C1610(pGame->nItemsTxtVersion, pCaster, pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel),
        pSkillsTxt,
    };
    sub_0000000140456710(pGame, pCaster, pTarget, &use);
    --use.nCharges;
    if (!sub_00000001403ACF10(pGame, pCaster, pSkillsTxt, nSkillId, nSkillLevel))
    {
        int nX;
        int nY;
        if (!sub_00000001403B4750(pGame, pCaster, &nX, &nY))
            return 0;
        const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, pCaster, pSkillsTxt->dwAuraRangeCalc, nSkillId, nSkillLevel);
        SKILLS_FindTargetsAtPosition(pGame, pCaster, nX, nY, nRange, pSkillsTxt->dwAuraFilter, sub_0000000140456A10, &use, 0);
    }
    return 1;
}
