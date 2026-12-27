// The Debug build's source for this function (Iblis-2R-Debug 0x140489C20) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include <cstdlib>
#include "D2Assert.h"
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
namespace dbg_1409F7650 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F7650;
struct Object_1409F7650_1;
struct Object_1409F7650_2;
struct Object_1409F7650_2
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
};
struct Object_1409F7650_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct Object_1409F7650
{
    int n00;                                // 0x00
    char _unk0x04[0x34];
    Object_1409F7650_2* p38;                // 0x38
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }
static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline void UNITS_GetCoords(Object_1409F7650* pArg1, Object_1409F7650_1* pctGamePoint)
{
    Object_1409F7650* ptUnit = pArg1;
    D2_ASSERT(ptUnit);
    D2_ASSERT(pctGamePoint);
    Object_1409F7650_2* pLocal1;
    switch (ptUnit->n00)
    {
    case 2:
    case 4:
    case 5:
        pLocal1 = ptUnit->p38;
        memcpy(pctGamePoint, (const void*)(&pLocal1->n10), 8);
        return;
    }
    if (ptUnit->p38)
    {
        pctGamePoint->n00 = sub_00000001409E8C20(ptUnit->p38);
        pctGamePoint->n04 = sub_00000001409E8C70(ptUnit->p38);
        return;
    }
    pctGamePoint->n00 = 0;
    pctGamePoint->n04 = 0;
}
#undef BC_ASSERT
}
namespace dbg_1409FF8A0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409FF8A0;
struct Object_1409FF8A0
{
    int n00;                                // 0x00
    char _unk0x04[0xC];
    void** p10;                             // 0x10
};

static __forceinline void* sub_00000001409FF8A0(Object_1409FF8A0* pArg1)
{
    Object_1409FF8A0* ptUnit = pArg1;
    D2_ASSERT(ptUnit);
    if (ptUnit->n00 == 2)
        return *ptUnit->p10;
    else
    {
        D2_ASSERT(0);
        exit(-1);
        return nullptr;
    }
}
#undef BC_ASSERT
}
struct UNIT;
struct D2CoordStrc
{
    int nX;
    int nY;
};
struct Object_1409FF8A0;

static __forceinline unsigned int UnitGetMode(const UNIT* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
static __forceinline int UnitGetControlIndex() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline void UNITS_GetCoords(UNIT* a0, D2CoordStrc* a1) { dbg_1409F7650::UNITS_GetCoords((dbg_1409F7650::Object_1409F7650*)a0, (dbg_1409F7650::Object_1409F7650_1*)a1); }
static __forceinline void* UNITS_GetObjectTxtRecordFromObject(UNIT* a0) { return (void*)dbg_1409FF8A0::sub_00000001409FF8A0((dbg_1409FF8A0::Object_1409FF8A0*)a0); }

// 0x00000001400EA1E0
int sub_00000001400EA1E0(UNIT* pOther, UNIT* pUnit)
{
    unsigned int nMode = UnitGetMode(pUnit);
    if (nMode != 0)
        return 0;
    UNIT* pPlayer = Call_sub_000000014006B290(UnitGetControlIndex());
    D2CoordStrc tPlayer;
    if (pPlayer)
        UNITS_GetCoords(pPlayer, &tPlayer);
    else
    {
        tPlayer.nX = 0;
        tPlayer.nY = 0;
    }
    D2CoordStrc tOther;
    UNITS_GetCoords(pOther, &tOther);
    D2CoordStrc tUnit;
    UNITS_GetCoords(pUnit, &tUnit);
    void* pRecord = UNITS_GetObjectTxtRecordFromObject(pUnit);
    if (*(unsigned char*)((char*)pRecord + 0xfc) == 1)
    {
        if (((unsigned int)tUnit.nY > tOther.nY && (unsigned int)tUnit.nY < tPlayer.nY) ||
            ((unsigned int)tUnit.nY < tOther.nY && (unsigned int)tUnit.nY > (unsigned int)tPlayer.nY))
        {
        }
        else
            return 1;
    }
    else
    {
        if (((unsigned int)tUnit.nX < tOther.nX && (unsigned int)tUnit.nX > tPlayer.nX) ||
            ((unsigned int)tUnit.nX > tOther.nX && (unsigned int)tUnit.nX < (unsigned int)tPlayer.nX))
        {
        }
        else
            return 1;
    }
    return 0;
}
