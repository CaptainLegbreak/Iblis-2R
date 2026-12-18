// Based on Iblis-Codex UNITS_GetShiftedFrameMetrics (Source/D2Common/UNITS/Units.cpp).
#include "D2Assert.h"

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct D2ObjectsTxt
{
    unsigned char pad0x00[0x98];
    int dwFrameCnt[8];                  // +0x98
};

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;           // +0x00
};

struct D2UnitStrc
{
    int dwUnitType;                     // +0x00
    unsigned char pad0x04[0x08];
    unsigned int dwAnimMode;                  // +0x0C
    D2ObjectDataStrc* pObjectData;      // +0x10
    unsigned char pad0x18[0x44];
    int nSeqCurrentFramePrecise;        // +0x5C
    unsigned char pad0x60[0x04];
    int dwFrameCountPrecise;            // +0x64
};

// 0x0000000140349E70
void UNITS_GetShiftedFrameMetrics(D2UnitStrc* ptUnit, int* pFrameNo, int* pFrameCount)
{
#line 4062 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(ptUnit);

    if (ptUnit->dwUnitType == UNIT_OBJECT)
    {
        *pFrameNo = ptUnit->nSeqCurrentFramePrecise >> 8;
        *pFrameCount = ptUnit->pObjectData->pObjectTxt->dwFrameCnt[ptUnit->dwAnimMode];
    }
    else
    {
        *pFrameNo = ptUnit->nSeqCurrentFramePrecise >> 8;
        *pFrameCount = ptUnit->dwFrameCountPrecise >> 8;
    }
}
