// Clears a state on the unit and, when the unit is dead, plays its overlay: the one the skill record names (when the
// overlay table holds it) or 0x227, with the record's flag.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                         // 0x0C
    char p10[0xC8];
    D2GameStrc* pUnkD8;                     // 0xD8
    char pE0[0x44];
    unsigned int dwFlagEx;                   // 0x124
    unsigned int secondaryFlags;                  // 0x128
};
struct D2StatListStrc
{
    char p00[0x28];
    int nId;                                // 0x28
};
struct Record_1401B7560
{
    char p000[0x110];
    short n110;                         // 0x110
    char p112[1];
    signed char n113;               // 0x113
    char p114[0x1D8];
};
struct D2DataTablesStrc
{
    char p000[0xF98];
    int nOverlays;                          // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
void* sub_0000000140430830(D2GameStrc* pGame, D2UnitStrc* pUnit, int nId, int nFlag, int nValue);   // 0x0000000140430830

inline D2DataTablesStrc* Tables_1404643A0(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline bool UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0x0C;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}
inline D2GameStrc* UNITS_GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}

// 0x00000001404643A0
void sub_00000001404643A0(uint8_t nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pSource)
{
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nState, 0);
    int nFlag = 1;
    int nOverlay = 0x227;
    if (pSource)
    {
        Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, pSource->nId);
        if (pRecord)
        {
            if (pRecord->n110 > 0 && pRecord->n110 < Tables_1404643A0(nVersion)->nOverlays)
                nOverlay = pRecord->n110;
            if (pRecord->n113 >= 0 && pRecord->n113 <= 15)
                nFlag = pRecord->n113;
        }
    }
    if (UNITS_IsDead(pUnit))
        sub_0000000140430830(UNITS_GetGame(pUnit), pUnit, nOverlay, nFlag, 1);
}
