// The Debug build's source for this function (Iblis-2R-Debug 0x140629DC0) with the calls the Release build inlines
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
struct D2SkillsTxt;
struct Record_1400C5F30;
struct UNIT;
struct Object_140629DC0;
struct Object_140629DC0_1;
struct Object_140629DC0
{
    char _unk0x00[0x4E];
    unsigned short a4E[33];
    int a90[1];
};
struct Object_140629DC0_1
{
    char _unk0x00[0x190];
    int a190[1];
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(void* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
struct D2UnitStrc;
D2UnitStrc* sub_0000000140111270(D2UnitStrc*, int, int, int, int, int, int, int, int);   // 0x0000000140111270
static __forceinline void* Call_sub_0000000140111270(UNIT* a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { return (void*)sub_0000000140111270((D2UnitStrc*)a0, a1, a2, a3, a4, a5, a6, a7, a8); }
struct D2UnitStrc;
int SKILLS_ScatterRequestsAroundTarget(D2UnitStrc*, int, int, int, int, int, int);   // 0x0000000140184EA0
static __forceinline int Call_SKILLS_ScatterRequestsAroundTarget(UNIT* a0, int a1, int a2, int a3, int a4, int a5, int a6) { return (int)SKILLS_ScatterRequestsAroundTarget((D2UnitStrc*)a0, a1, a2, a3, a4, a5, a6); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
struct Object_1401B5340;
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240
static __forceinline int Call_sub_000000014028D240(unsigned char a0, void* a1, unsigned int a2, int a3, int a4) { return (int)sub_000000014028D240((unsigned char)a0, (Object_1401B5340*)a1, (int)a2, a3, a4); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }

// 0x0000000140105800
int MISSILE_CltHitBurst(void* pArg1, void* pArg2)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Object_140629DC0* pLocal2 = (Object_140629DC0*)sub_00000001400C5F30(nLocal1, UnitGetClassEx((UNIT*)pArg1, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x1231));
    if (!pLocal2 || (short)pLocal2->a4E[0] < 0)
    {
        return 1;
    }
    void* pLocal3 = Call_sub_0000000140067500(pArg1);
    if (!pLocal3)
    {
        return 1;
    }
    int nLocal4 = sub_0000000140AF0030((UNIT*)pArg1);
    int nLocal5 = pLocal2->a90[0] + pLocal2->a90[1] * (nLocal4 - 1);
    if (nLocal5 <= 0)
    {
        int nLocal6 = sub_0000000140AF0260((UNIT*)pArg1);
        Object_140629DC0_1* pLocal7 = (Object_140629DC0_1*)Call_sub_0000000140067390(nLocal1, nLocal6);
        if (!pLocal7)
        {
            return 1;
        }
        nLocal5 = Call_sub_000000014028D240(nLocal1, pLocal3, pLocal7->a190[3], nLocal6, nLocal4);
        nLocal5 = nLocal5 < 1 ? 1 : nLocal5;
    }
    int nLocal8 = nLocal5 / 4;
    int nLocal9 = GetUnitCastId((UNIT*)pArg1);
    int nLocal10 = sub_0000000140AF0260((UNIT*)pArg1);
    int nLocal11 = (short)pLocal2->a4E[0];
    Call_SKILLS_ScatterRequestsAroundTarget((UNIT*)pArg1, nLocal11, nLocal5, nLocal8, nLocal10, nLocal4, nLocal9);
    if ((short)pLocal2->a4E[1] >= 0)
    {
        int nLocal12 = GetUnitCastId((UNIT*)pArg1);
        int nLocal13 = sub_0000000140AF0030((UNIT*)pArg1);
        int nLocal14 = sub_0000000140AF0260((UNIT*)pArg1);
        int nLocal15 = UnitGetGameY((UNIT*)pArg1);
        int nLocal16 = UnitGetGameX((UNIT*)pArg1);
        int nLocal17 = (short)pLocal2->a4E[1];
        Call_sub_0000000140111270((UNIT*)pArg1, nLocal17, nLocal16, nLocal15, nLocal14, nLocal13, nLocal12, 0, 0);
    }
    return 1;
}
