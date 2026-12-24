// Fresh-owner hypothesis: current reviewed stock standin pass supports the independently proven unread fourth1BB980 slot; literal0 preserves all8inputs and actualbody ignores this value. No made-up carrier or judge changes.
#include "D2Assert.h"

// After Iblis-Codex's NPCMENU_StateStartEffect (D2Client/UNIT/MonUnique.cpp).

typedef unsigned char uint8_t;

struct D2StatListStrc;
struct StatRecord_1400F94C0;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x0C - 0x04];
    int dwAnimMode;                         // 0x0C
    char _unk0x10[0x38 - 0x10];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x5C - 0x40];
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    char _unk0x64[0x88 - 0x64];
    D2StatListStrc* stats;                  // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct Settings_077F30
{
    char _unk0x00[0x68];
    int nSkillUseCounter;                   // 0x68
};

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};

struct Record1402E4EE0
{
    char _unk0x00[0xC0];
    unsigned char nBase;            // 0xC0
    unsigned char nPerLevel;        // 0xC1
    char _unk0xC2[0x1CC - 0xC2];
};

struct Tables1402E4EE0
{
    char _unk0x00[0x1158];
    Record1402E4EE0* pRecords;      // 0x1158
    unsigned long long nRecords;    // 0x1160
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
void sub_00000001401BB980(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissile, int nUnused, int nSkill, int nLevel, int nOwner, int nVelocity);   // 0x00000001401BB980
D2UnitStrc* sub_0000000140132810(D2UnitStrc* u, int missile, int x, int y, int skill, int level, int castId, int input8, int input9);   // 0x0000000140132810

// The link inlined these (bodies after the verified 0x1402E4EE0 and 0x1400E6540).
__forceinline int DATATBLS_GetMissileVelocity(unsigned char nSlot, int nIndex, int nLevel)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    if (nIndex < 0)
        return 0;
    Tables1402E4EE0* pTables = (Tables1402E4EE0*)g_aDataTables[nSlot].pDataTables;
    if ((unsigned long long)nIndex >= pTables->nRecords)
        return 0;
    Record1402E4EE0* pRecord = &pTables->pRecords[nIndex];
    return pRecord->nBase + pRecord->nPerLevel * nLevel / 8;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

__forceinline int CLIENT_GetNextCastId()
{
    Settings_077F30* pSettings = g_0000000141E11688;
    if (!pSettings)
    {
        return -1;
    }
    int nCastId = 1;
    if (pSettings->nSkillUseCounter != 0x7FFFFFFE)
    {
        nCastId = pSettings->nSkillUseCounter + 1;
    }
    pSettings->nSkillUseCounter = nCastId;
    return nCastId;
}

inline uint8_t UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->nDataSet : 0;
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int UNITS_HasPassedFrame(D2UnitStrc* pUnit, int nFrame)
{
    D2_ASSERT(pUnit);
    return (pUnit->nPreviousFramePrecise & ~0xFF) < (nFrame << 8) && (pUnit->nCurrentFramePrecise & ~0xFF) >= (nFrame << 8);
}

// A monster state's start effect: the nova at state 0x2A, and on frame 4 the 0x9B missile (state 0x0A) or the frost nova (state 0x12).
// 0x00000001401A94E0
void sub_00000001401A94E0(D2UnitStrc* pUnit, uint8_t nState, int bFlag)
{
    if (!bFlag && nState == 0x12)
    {
        return;
    }

    if (pUnit && pUnit->dwAnimMode)
    {
        return;
    }

    const uint8_t nVersion = UNITS_GetDataSet(pUnit);
    if (nState == 0x2A)
    {
        sub_00000001401BB980(pUnit, pUnit, 0x5A, 0, 0, STATLIST_UnitGetStatValue(pUnit, 12, 0), CLIENT_GetNextCastId(), DATATBLS_GetMissileVelocity(nVersion, 0x5A, 0));
    }

    if (!UNITS_HasPassedFrame(pUnit, 4))
    {
        return;
    }

    if (nState == 0x0A)
    {
        sub_0000000140132810(pUnit, 0x9B, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0, STATLIST_UnitGetStatValue(pUnit, 12, 0), CLIENT_GetNextCastId(), 0, 0);
        return;
    }
    if (nState == 0x12)
    {
        sub_00000001401BB980(pUnit, pUnit, 0xC2, 0, 0, STATLIST_UnitGetStatValue(pUnit, 12, 0), CLIENT_GetNextCastId(), DATATBLS_GetMissileVelocity(nVersion, 0x77, 0));
    }
}

