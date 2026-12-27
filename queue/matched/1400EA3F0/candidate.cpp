// The Debug build's source for this function (Iblis-2R-Debug 0x140489D40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include <cstdlib>
#include "D2Assert.h"
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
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
    }
}
#undef BC_ASSERT
}
struct Object_1409F7650;
struct Object_1409F7650_1;
struct Object_1409FF8A0;
struct UNIT;
struct Object_140489D40;
struct Object_140489D40
{
    char _unk0x00[0xFC];
    unsigned char nFC;                  // 0xFC
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
static __forceinline void UNITS_GetCoords(Object_1409F7650* a0, Object_1409F7650_1* a1) { dbg_1409F7650::UNITS_GetCoords((dbg_1409F7650::Object_1409F7650*)a0, (dbg_1409F7650::Object_1409F7650_1*)a1); }
static __forceinline void* sub_00000001409FF8A0(Object_1409FF8A0* a0) { return (void*)dbg_1409FF8A0::sub_00000001409FF8A0((dbg_1409FF8A0::Object_1409FF8A0*)a0); }

struct Group_140489D40_7
{
    unsigned int nLocal7;
    unsigned int nLocal8;
};

struct Group_140489D40_4
{
    unsigned int nLocal4;
    unsigned int nLocal5;
};

struct Group_140489D40_6
{
    unsigned int nLocal6;
    unsigned int nLocal9;
};

// 0x00000001400EA3F0
int sub_00000001400EA3F0(void* pArg1, void* pArg2)
{
    int nLocal1 = UnitGetMode((UNIT const*)pArg1);
    if (nLocal1)
    {
        return 0;
    }
    Object_140489D40* pLocal2 = (Object_140489D40*)sub_00000001409FF8A0((Object_1409FF8A0*)pArg1);
    void* pLocal3 = Call_sub_000000014006B290(sub_0000000140367E00());
    Group_140489D40_4 tGroup4;
    if (pLocal3)
    {
        UNITS_GetCoords((Object_1409F7650*)pLocal3, (Object_1409F7650_1*)(&tGroup4.nLocal4));
    }
    else
    {
        tGroup4.nLocal4 = 0;
        tGroup4.nLocal5 = 0;
    }
    Group_140489D40_6 tGroup6;

    UNITS_GetCoords((Object_1409F7650*)pArg1, (Object_1409F7650_1*)(&tGroup6.nLocal6));
    Group_140489D40_7 tGroup7;
    UNITS_GetCoords((Object_1409F7650*)pArg2, (Object_1409F7650_1*)(&tGroup7.nLocal7));
    if (pLocal2->nFC == 1)
    {
        if ((tGroup7.nLocal8 > tGroup6.nLocal9 && tGroup6.nLocal9 > tGroup4.nLocal5) || (tGroup7.nLocal8 < tGroup6.nLocal9 && tGroup6.nLocal9 < tGroup4.nLocal5))
        {
            return 1;
        }
    }
    else
    {
        if ((tGroup7.nLocal7 < tGroup6.nLocal6 && tGroup6.nLocal6 < tGroup4.nLocal4) || (tGroup7.nLocal7 > tGroup6.nLocal6 && tGroup6.nLocal6 > tGroup4.nLocal4))
        {
            return 1;
        }
    }
    return 0;
}
