#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x20 - 0x08];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char _unk0x28[0x40 - 0x28];
    D2UnitStrc* pUnit;                      // 0x40
    char _unk0x48[0x58 - 0x48];
    int dwUnitSize;                         // 0x58
    int dwCollisionPattern;                 // 0x5C
    int nFootprintCollisionMask;            // 0x60
    int nMoveTestCollisionMask;             // 0x64
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x38 - 0x04];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char _unk0x40[0x1BD - 0x40];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SkillStrc
{
    char _unk0x00[0x14];
    int nFlags;                             // 0x14
};

struct Record_1401B7560
{
    char _unk0x00[0xA0];
    short nAuraState;                       // 0xA0
};

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014032EBF0
void sub_000000014036F100(D2UnitStrc* pUnit, int nSkillId);   // 0x000000014036F100
int sub_0000000140226030(D2UnitStrc* pUnit);   // 0x0000000140226030
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402649E0
void sub_0000000140264910(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x0000000140264910
void sub_0000000140264680(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, unsigned int nMask);   // 0x0000000140264680
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x0000000140264740
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x000000014020D610

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void SKILLS_SetFlags(D2SkillStrc* pSkill, int nFlags)
{
    D2_ASSERT(pSkill);
    pSkill->nFlags = nFlags;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetFootprintCollisionMask(D2DynamicPathStrc* pPath, int nMask)
{
    D2ActiveRoomStrc* pRoom = pPath->pRoom;
    const int nX = pPath->wPosX;
    const int nY = pPath->wPosY;
    if (pRoom)
    {
        const int nOldMask = pPath->nFootprintCollisionMask;
        if (pPath->pUnit && pPath->pUnit->dwUnitType == 3)
        {
            sub_0000000140264910(pRoom, nX, nY, pPath->dwUnitSize, nOldMask);
        }
        else
        {
            COLLISION_ResetMaskWithPattern(pRoom, nX, nY, pPath->dwCollisionPattern, nOldMask);
        }
    }
    pPath->nFootprintCollisionMask = nMask;
    if (pPath->pRoom)
    {
        if (pPath->pUnit && pPath->pUnit->dwUnitType == 3)
        {
            sub_0000000140264680(pPath->pRoom, nX, nY, pPath->dwUnitSize, nMask);
        }
        else
        {
            COLLISION_SetMaskWithPattern(pPath->pRoom, nX, nY, pPath->dwCollisionPattern, nMask);
        }
    }
}

// Ends a whirlwind: the unit can be interrupted again, collides as before, and loses the skill's state.
// After Iblis-Codex's SKILLS_RemoveWhirlwindStats.
// 0x00000001404264F0
int SKILLS_RemoveWhirlwindStats(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nSkillId, int nX, int nY)
{
    SKILLS_SetFlags(pSkill, 0);
    SUNIT_SetUninterruptable(pUnit, 0);
    sub_000000014036F100(pUnit, nSkillId);

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    if (!pPath)
    {
        return 0;
    }

    const bool bPlayer = pUnit && pUnit->dwUnitType == 0;
    const int nFootprintMask = bPlayer ? 0x80 : 0x100;
    const int nMoveMask = bPlayer ? 0x1C09 : 0x3C01;
    if (nX && nY)
    {
        const int nPattern = sub_0000000140226030(pUnit);
        COLLISION_ResetMaskWithPattern(UNITS_GetRoom(pUnit), nX, nY, nPattern, nFootprintMask);
    }

    PATH_SetFootprintCollisionMask(pPath, nFootprintMask);
    pPath->nMoveTestCollisionMask = nMoveMask;

    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nDataSet, nSkillId);
    if (pSkillsTxtRecord && pSkillsTxtRecord->nAuraState >= 0 && pSkillsTxtRecord->nAuraState < DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount)
    {
        sub_00000001402554A0(pUnit, pSkillsTxtRecord->nAuraState, 0);
        D2StatListStrc* pStatList = sub_000000014020EC20(pUnit, pSkillsTxtRecord->nAuraState);
        if (pStatList)
        {
            sub_000000014020D2B0(pUnit->nDataSet, pStatList);
            if (pStatList->dwFlags >= 0)
            {
                STATLIST_FreeStatList(pGame->nDataSet, pStatList);
            }
        }
    }

    return 1;
}
