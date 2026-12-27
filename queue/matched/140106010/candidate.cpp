// The Debug build's source for this function (Iblis-2R-Debug 0x14062A670) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include "D2Assert.h"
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
namespace dbg_1403A8D60 {
#define BC_ASSERT(...) ((void)0)
struct Object_1403A8D60;
struct Object_1403A8D60
{
    char _unk0x00[0x4];
    unsigned char an04[1];                  // 0x04
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
struct MonsterStats;
MonsterStats* sub_0000000140067150(unsigned char, int);   // 0x0000000140067150
static __forceinline void* Call_sub_0000000140067150(unsigned char a0, int a1) { return (void*)sub_0000000140067150((unsigned char)a0, a1); }

static __forceinline int sub_00000001403A8D60(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_1403A8D60* ptStats = (Object_1403A8D60*)Call_sub_0000000140067150(nArg1, nArg2);
    BC_ASSERT(ptStats);
    if (!ptStats)
        return 0;
    return ptStats->an04[nArg3 >> 3] & ((unsigned int*)g_dwBitMasks)[nArg3 & 7];
}
#undef BC_ASSERT
}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline int GetUnitCastId(UNIT* pArg1)
{
    if (!pArg1)
        return -1;
    return pArg1->n12C;
}

}
namespace dbg_140AF0030 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0030;
struct UNIT;
struct Object_140AF0030
{
    char _unk0x00[0xE];
    short n0E;                              // 0x0E
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0030* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0030(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0030* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0E;
}
#undef BC_ASSERT
}
namespace dbg_140AF0260 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0260;
struct UNIT;
struct Object_140AF0260
{
    char _unk0x00[0xC];
    short n0C;                              // 0x0C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0260* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0260(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0260* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0C;
}
#undef BC_ASSERT
}
struct Record_1400C5F30;
struct UNIT;
struct Record_1400C5F30
{
    char _unk0x00[0x4E];
    short an4E[1];                          // 0x4E
    char _unk0x50[0x40];
    int an90[1];                            // 0x90
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
static __forceinline int sub_00000001403A8D60(unsigned char a0, int a1, int a2) { return dbg_1403A8D60::sub_00000001403A8D60((unsigned char)a0, a1, a2); }
struct D2UnitStrc;
D2UnitStrc* sub_00000001401111A0(D2UnitStrc*, int, int, int, int, int, int, int, int);   // 0x00000001401111A0
static __forceinline void* Call_sub_00000001401111A0(void* a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { return (void*)sub_00000001401111A0((D2UnitStrc*)a0, a1, a2, a3, a4, a5, a6, a7, a8); }
void MISSILE_SpawnHitBurst(void*, int, int, int, int);   // 0x0000000140105A70
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }

// 0x0000000140106010
int MISSILE_CltHitBurstSub(UNIT* pArg1, UNIT* pArg2)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Record_1400C5F30* pLocal2 = sub_00000001400C5F30(nLocal1, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x12D2));
    if (!pLocal2)
        return 1;
    int nLocal3 = 0;
    if (!pArg2)
        nLocal3 = 1;
    else if (UnitGetType(pArg2) == 1 && sub_00000001403A8D60(nLocal1, UnitGetClassEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x12DF), 11))
        nLocal3 = 1;
    if (nLocal3 != 0)
    {
        if (pLocal2->an4E[0] >= 0)
        {
            int nLocal4 = GetUnitCastId(pArg1);
            int nLocal5 = sub_0000000140AF0030(pArg1);
            int nLocal6 = sub_0000000140AF0260(pArg1);
            int nLocal7 = UnitGetGameY(pArg1);
            int nLocal8 = UnitGetGameX(pArg1);
            int nLocal9 = pLocal2->an4E[0];
            void* pLocal10 = Call_sub_0000000140067500(pArg1);
            Call_sub_00000001401111A0(pLocal10, nLocal9, nLocal8, nLocal7, nLocal6, nLocal5, nLocal4, 0, 0);
        }
        MISSILE_SpawnHitBurst(pArg1, pLocal2->an90[0], pLocal2->an90[1], pLocal2->an4E[1], pLocal2->an4E[2]);
        return 1;
    }
    return 0;
}
