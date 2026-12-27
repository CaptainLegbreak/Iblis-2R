// The Debug build's source for this function (Iblis-2R-Debug 0x1409FF940) with the calls the Release build inlines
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
namespace dbg_1409F6FB0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct UNIT
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x170];
    int cachedType;                         // 0x178
    int cachedKind;                         // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
};

struct D2UnitStrc;
int sub_0000000140237600(D2UnitStrc*);   // 0x0000000140237600
static __forceinline int Call_sub_0000000140237600(UNIT* a0) { return (int)sub_0000000140237600((D2UnitStrc*)a0); }
struct D2UnitStrc;
int sub_00000001402376B0(D2UnitStrc*);   // 0x00000001402376B0
static __forceinline int Call_sub_00000001402376B0(UNIT* a0) { return (int)sub_00000001402376B0((D2UnitStrc*)a0); }

static __forceinline int GetCachedSizeX(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (hUnit->cachedType != hUnit->dwUnitType || hUnit->cachedKind != hUnit->dwClassId)
    {
        hUnit->cachedType = hUnit->dwUnitType;
        hUnit->cachedKind = hUnit->dwClassId;
        hUnit->width = Call_sub_0000000140237600(hUnit);
        hUnit->height = Call_sub_00000001402376B0(hUnit);
    }
    else
    {
        BC_ASSERT_TEXT(hUnit->width == Call_sub_0000000140237600(hUnit), "hUnit->tCachedSizeInfo.nSizeX == UnitCalculateSizeX(hUnit)");
    }
    return hUnit->width;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409F7240 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct UNIT
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x170];
    int cachedType;                         // 0x178
    int cachedKind;                         // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
};

struct D2UnitStrc;
int sub_0000000140237600(D2UnitStrc*);   // 0x0000000140237600
static __forceinline int Call_sub_0000000140237600(UNIT* a0) { return (int)sub_0000000140237600((D2UnitStrc*)a0); }
struct D2UnitStrc;
int sub_00000001402376B0(D2UnitStrc*);   // 0x00000001402376B0
static __forceinline int Call_sub_00000001402376B0(UNIT* a0) { return (int)sub_00000001402376B0((D2UnitStrc*)a0); }

static __forceinline int sub_00000001409F7240(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (hUnit->cachedType != hUnit->dwUnitType || hUnit->cachedKind != hUnit->dwClassId)
    {
        hUnit->cachedType = hUnit->dwUnitType;
        hUnit->cachedKind = hUnit->dwClassId;
        hUnit->width = Call_sub_0000000140237600(hUnit);
        hUnit->height = Call_sub_00000001402376B0(hUnit);
    }
    else
    {
        BC_ASSERT_TEXT(hUnit->height == Call_sub_00000001402376B0(hUnit), "hUnit->tCachedSizeInfo.nSizeY == UnitCalculateSizeY(hUnit)");
    }
    return hUnit->height;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_OBJECT = 2,
};
struct UNIT;

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct D2UnitStrc;
int sub_00000001402817F0(D2UnitStrc*, D2UnitStrc*);   // 0x00000001402817F0
static __forceinline int Call_sub_00000001402817F0(UNIT* a0, UNIT* a1) { return (int)sub_00000001402817F0((D2UnitStrc*)a0, (D2UnitStrc*)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int GetCachedSizeX(UNIT* a0) { return dbg_1409F6FB0::GetCachedSizeX((dbg_1409F6FB0::UNIT*)a0); }
static __forceinline int sub_00000001409F7240(UNIT* a0) { return dbg_1409F7240::sub_00000001409F7240((dbg_1409F7240::UNIT*)a0); }
struct D2UnitStrc;
int sub_000000014023D770(D2UnitStrc*, int, int, int, int);   // 0x000000014023D770
static __forceinline int Call_sub_000000014023D770(void* a0, int a1, int a2, int a3, int a4) { return (int)sub_000000014023D770((D2UnitStrc*)a0, a1, a2, a3, a4); }

// 0x000000014023D600
int sub_000000014023D600(UNIT* pArg1, UNIT* hObject)
{
    BC_ASSERT(UnitGetType(hObject) == UNIT_OBJECT);
    if (UnitGetType(hObject) != 2)
        return 0;
    if ((unsigned int)Call_sub_00000001402817F0(pArg1, hObject) <= 0)
        return 1;
    int nLocal1 = sub_00000001409F7240(hObject);
    int nLocal2 = GetCachedSizeX(hObject);
    int nLocal3 = UnitGetGameY(hObject);
    int nLocal4 = UnitGetGameX(hObject);
    return Call_sub_000000014023D770(pArg1, nLocal4, nLocal3, nLocal2, nLocal1);
}
