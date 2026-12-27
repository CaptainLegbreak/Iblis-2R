// The Debug build's source for this function (Iblis-2R-Debug 0x1406284E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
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
namespace dbg_1403A13D0 {
extern char g_0000000141DCF310[];   // 0x0000000141DCF310
// iblis: differs the parameters the caller really passes, and types of this unit

static __forceinline void* sub_00000001403A13D0(int nArg1)
{
    return (void*)((long long)g_0000000141DCF310 + (long long)nArg1 * 0x400);
}

}
namespace dbg_14039C750 {
static __forceinline void* sub_00000001403A13D0(int a0) { return (void*)dbg_1403A13D0::sub_00000001403A13D0(a0); }
void* sub_0000000140067470(void*, int, int, int);   // 0x0000000140067470
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_000000014039C750(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 0x7F;
    void* pLocal2 = sub_00000001403A13D0(nArg2);
    void* pLocal3 = sub_0000000140067470(pLocal2, nLocal1, nArg1, nArg2);
    return pLocal3;
}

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

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_140AF7D60 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF7D60;
struct UNIT;
struct Object_140AF7D60
{
    char _unk0x00[0x30];
    unsigned char n30;                      // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF7D60* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void* sub_0000000140AF7D60(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return nullptr;
    UNIT* pLocal1 = hMissile;
    Object_140AF7D60* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return nullptr;
    return &ptMissileData->n30;
}
#undef BC_ASSERT
}
namespace dbg_140AF1CE0 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline int sub_0000000140AF1CE0(void* pArg1)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return 6;
    return *pLocal1;
}

}
namespace dbg_140AF7F00 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF7F00;
struct UNIT;
struct Object_140AF7F00
{
    char _unk0x00[0x34];
    unsigned char n34;                      // 0x34
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF7F00* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void* sub_0000000140AF7F00(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return nullptr;
    UNIT* pLocal1 = hMissile;
    Object_140AF7F00* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return nullptr;
    return &ptMissileData->n34;
}
#undef BC_ASSERT
}
namespace dbg_140AF2360 {
static __forceinline void* sub_0000000140AF7F00(void* a0) { return (void*)dbg_140AF7F00::sub_0000000140AF7F00((dbg_140AF7F00::UNIT*)a0); }

static __forceinline int sub_0000000140AF2360(void* pArg1)
{
    int* pLocal1 = (int*)sub_0000000140AF7F00(pArg1);
    if (!pLocal1)
        return 0;
    return *pLocal1;
}

}
struct D2SkillsTxt;
struct Object_1401B5340;
struct Object_140628350_1;
struct Object_1406284E0;
struct Record_1400C5F30;
struct UNIT;
struct Object_1406284E0
{
    Object_1401B5340* p00;                  // 0x00
    UNIT* p08;                              // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int _unk0x2C;
    void* _unk0x30[1];
};
struct Record_1400C5F30
{
    char _unk0x00[0x46];
    short an46[1];                          // 0x46
    char _unk0x48[0x6];
    short an4E[1];                          // 0x4E
    char _unk0x50[0x40];
    int an90[1];                            // 0x90
};
struct D2SkillsTxt
{
    char _unk0x00[0x70];
    int n70;                                // 0x70
    char _unk0x74[0x10];
    int dwAuraRangeCalc;                    // 0x84
    char _unk0x88[0x108];
    int an190[1];                           // 0x190
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
static __forceinline void* sub_000000014039C750(int a0, int a1) { return (void*)dbg_14039C750::sub_000000014039C750(a0, a1); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
void sub_0000000140181660(void*, int, int, int, int, void*, void*, int);   // 0x0000000140181660
// iblis: differs the debug build's source gives it this prototype
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }
static __forceinline int sub_0000000140AF1CE0(void* a0) { return dbg_140AF1CE0::sub_0000000140AF1CE0((void*)a0); }
static __forceinline int sub_0000000140AF2360(void* a0) { return dbg_140AF2360::sub_0000000140AF2360((void*)a0); }

int sub_0000000140103E80(Object_1406284E0*, void*);   // 0x0000000140103E80
// iblis: differs the parameters the caller really passes, and types of this unit

// 0x0000000140104030
int MISSILE_CltHitScanArea(UNIT* pArg1, void* pArg2)
{
    unsigned char nLocal1; nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Record_1400C5F30* pLocal2 = sub_00000001400C5F30(nLocal1, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x1020));
    if (!pLocal2 || pLocal2->an46[0] < 0)
        return 1;
    Object_1401B5340* pLocal3 = (Object_1401B5340*)Call_sub_0000000140067500(pArg1);
    if (!pLocal3)
        return 1;
    int nLocal4 = sub_0000000140AF0260(pArg1);
    int nLocal5 = sub_0000000140AF0030(pArg1);
    D2SkillsTxt* pLocal6 = (D2SkillsTxt*)Call_sub_0000000140067390(nLocal1, nLocal4);
    if (!pLocal6)
        return 1;
    int nLocal7 = sub_0000000140AF1CE0(pArg1);
    int nLocal8 = sub_0000000140AF2360(pArg1);
    pArg2 = sub_000000014039C750(nLocal8, nLocal7);
    if (!pArg2)
        return 0;
    int nLocal9 = UnitGetGameX(pArg1);
    int nLocal10 = UnitGetGameY(pArg1);
    int nLocal11 = pLocal2->an90[0];
    if (nLocal11 <= 0)
    {
        nLocal11 = sub_000000014028D240(nLocal1, pLocal3, pLocal6->dwAuraRangeCalc, nLocal4, nLocal5);
        nLocal11 = nLocal11 < 1 ? 1 : nLocal11;
    }
    int nLocal12 = pLocal2->an90[1];
    if (nLocal12 <= 0)
    {
        nLocal12 = sub_000000014028D240(nLocal1, pLocal3, pLocal6->an190[3], nLocal4, nLocal5);
        nLocal12 = nLocal12 < 1 ? 1 : nLocal12;
    }
    int nLocal13 = pLocal6->n70;
    if (nLocal13 != 0)
        nLocal13 = 0xA683;
    Object_1406284E0 tLocal14;
    tLocal14.p00 = pLocal3;
    tLocal14.p08 = pArg1;
    tLocal14.p10 = pArg2;
    tLocal14.n18 = nLocal4;
    tLocal14.n1C = nLocal5;
    tLocal14.n28 = GetUnitCastId(pArg1);
    tLocal14.n24 = pLocal2->an4E[0];
    tLocal14.n20 = nLocal12;
    sub_0000000140181660(pLocal3, nLocal9, nLocal10, nLocal11, nLocal13, (void*)sub_0000000140103E80, &tLocal14, 0);
    return 1;
}
