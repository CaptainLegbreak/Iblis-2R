// The Debug build's source for this function (Iblis-2R-Debug 0x140E902B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)0)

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
namespace dbg_140391D20 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                  // +0x10
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }

static __forceinline int UnitGetGameX(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nX;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C20(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)0)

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
namespace dbg_140391DF0 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x14];
    int nY;                                  // +0x14
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline int UnitGetGameY(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nY;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C70(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
struct UNIT;

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct D2UnitStrc;
int sub_000000014023BDE0(D2UnitStrc*, int, int, int);   // 0x000000014023BDE0
static __forceinline int Call_sub_000000014023BDE0(UNIT* a0, int a1, int a2, int a3) { return (int)sub_000000014023BDE0((D2UnitStrc*)a0, a1, a2, a3); }
struct Unit;
int sub_00000001403BACE0(Unit*, Unit*);   // 0x00000001403BACE0
static __forceinline int Call_sub_00000001403BACE0(UNIT* a0, UNIT* a1) { return (int)sub_00000001403BACE0((Unit*)a0, (Unit*)a1); }

// 0x00000001403BB0D0
int AIUTIL_HasClearApproachToTarget(void* pArg1, void* pArg2)
{
    if (!pArg1 || !pArg2)
    {
        return 0;
    }
    unsigned char aLocal2[] = { 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };
    int nLocal1 = Call_sub_00000001403BACE0((UNIT*)pArg1, (UNIT*)pArg2);
    if (nLocal1 >= 25)
    {
        nLocal1 = 3;
    }
    else
    {
        nLocal1 = aLocal2[nLocal1];
    }
    int nLocal3 = UnitGetGameX((UNIT*)pArg2);
    int nLocal4 = UnitGetGameY((UNIT*)pArg2);
    int nLocal5 = UnitGetGameX((UNIT*)pArg1) - nLocal3;
    int nLocal6 = UnitGetGameY((UNIT*)pArg1) - nLocal4;
    if (nLocal5 < 0)
    {
        nLocal5 = -nLocal1;
    }
    else
    {
        if (nLocal5 > 0)
        {
            nLocal5 = nLocal1;
        }
    }
    if (nLocal6 < 0)
    {
        nLocal6 = -nLocal1;
    }
    else
    {
        if (nLocal6 > 0)
        {
            nLocal6 = nLocal1;
        }
    }
    if (!Call_sub_000000014023BDE0((UNIT*)pArg1, nLocal3, nLocal4, 0x805))
    {
        return 1;
    }
    if (!Call_sub_000000014023BDE0((UNIT*)pArg1, nLocal3 - nLocal6, nLocal4 + nLocal5, 0x805))
    {
        return 1;
    }
    if (!Call_sub_000000014023BDE0((UNIT*)pArg1, nLocal3 + nLocal6, nLocal4 - nLocal5, 0x805))
    {
        return 1;
    }
    return 0;
}
