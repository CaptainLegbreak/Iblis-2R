// The Debug build's source for this function (Iblis-2R-Debug 0x140A81570) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
#include <assert.h>
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_14090D8B0 {
struct Object_14090D8B0;
struct Object_14090D8B0
{
    char _unk0x00[0xA8];
    unsigned char nA8;                  // 0xA8
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014090D8B0(void* pArg1)
{
    Object_14090D8B0* pLocal1 = (Object_14090D8B0*)pArg1;
    pLocal1 || (_wassert(L"ptRoom", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 662), 0);
    return &pLocal1->nA8;
}
#undef _wassert
}
namespace dbg_14090DB00 {
struct Object_14090DB00;
struct Object_14090DB00
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
};

static __forceinline void sub_000000014090DB00(Object_14090DB00* pArg1)
{
    Object_14090DB00* pLocal1 = pArg1;
    if (!pArg1)
        return;
    ++pLocal1->n44;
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
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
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
    D2_ASSERT(hUnit);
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
    D2_ASSERT(hUnit);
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
namespace dbg_14090B9F0 {
struct Object_14090B9F0;
struct Object_14090B9F0
{
    char _unk0x00[0x80];
    unsigned char n80;                      // 0x80
};

#define DebugTrace(...) ((void)0)
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014090B9F0(Object_14090B9F0* pArg1, void* pArg2)
{
    (void)(pArg2 || (_wassert((wchar_t const*)L"ptCoords", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 237), 0));
    Object_14090B9F0* pLocal1 = pArg1;
    if (!pLocal1)
    {
        DebugTrace((char const*)" ----- DungeonGetRoomCoords Would have crashed, see code");
        return memset(pArg2, 0, 32);
    }
    return memcpy(pArg2, (const void*)(&pLocal1->n80), 32);
}
#undef DebugTrace
#undef _wassert
}
namespace dbg_14090DEA0 {
struct Object_14090DEA0;
struct ROOM;
struct Object_14090DEA0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct ROOM
{
    char _unk0x00[0x80];
    unsigned char n80;                      // 0x80
};

static __forceinline int sub_000000014090DEA0(ROOM* pArg1, int nArg2, int nArg3)
{
    if (!pArg1)
        return 0;
    Object_14090DEA0* pLocal1 = (Object_14090DEA0*)(&pArg1->n80);
    return nArg2 >= pLocal1->n00 && nArg2 < pLocal1->n00 + pLocal1->n08 && nArg3 >= pLocal1->n04 && nArg3 < pLocal1->n04 + pLocal1->n0C ? 1 : 0;
}

}
namespace dbg_14090E170 {
struct Object_14090E170;
struct Object_14090E170
{
    char _unk0x00[0xA8];
    void* pA8;                              // 0xA8
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014090E170(void* pArg1)
{
    Object_14090E170* pLocal1 = (Object_14090E170*)pArg1;
    pLocal1 || (_wassert(L"ptRoom", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 0x267), 0);
    return pLocal1->pA8;
}
#undef _wassert
}
namespace dbg_1409F4150 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Object_1409F4150;
struct Object_1409F4150
{
    char _unk0x00[0x160];
    void* p160;                         // 0x160
};

static __forceinline UNIT* sub_00000001409F4150(Object_1409F4150* hUnit)
{
    D2_ASSERT(hUnit);
    return (UNIT*)hUnit->p160;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A81EF0 {
#define BC_ASSERT_MESSAGE(expr, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_00000001405581D0(D2AssertSite*, const char*, ...);

struct Object_140A81EF0;
struct ROOM;
struct UNIT;
struct Object_140A81EF0
{
    char _unk0x00[0x20];
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline void* sub_000000014090B9F0(void* a0, void* a1) { return (void*)dbg_14090B9F0::sub_000000014090B9F0((dbg_14090B9F0::Object_14090B9F0*)a0, (void*)a1); }
static __forceinline int DungeonTestRoomGame(ROOM* a0, int a1, int a2) { return dbg_14090DEA0::sub_000000014090DEA0((dbg_14090DEA0::ROOM*)a0, a1, a2); }
static __forceinline void* sub_000000014090E170(void* a0) { return (void*)dbg_14090E170::sub_000000014090E170((void*)a0); }
static __forceinline UNIT* sub_00000001409F4150(UNIT* a0) { return (UNIT*)dbg_1409F4150::sub_00000001409F4150((dbg_1409F4150::Object_1409F4150*)a0); }

static __forceinline int sTestUnitInRoom(UNIT* hUnit, ROOM* hRoom, int nArg3)
{
    Object_140A81EF0 tLocal1;
    sub_000000014090B9F0(hRoom, &tLocal1);
    int nX = UnitGetGameX(hUnit);
    int nY = UnitGetGameY(hUnit);
    D2_ASSERT(DungeonTestRoomGame(hRoom, nX, nY));
    UNIT* hUnitCurr = (UNIT*)sub_000000014090E170(hRoom);
    while (hUnitCurr)
    {
        if (hUnit == hUnitCurr && nArg3 == 0)
            return 0;
        D2_ASSERT(hUnit != hUnitCurr);
        hUnitCurr = sub_00000001409F4150(hUnitCurr);
    }
    return 1;
}
#undef BC_ASSERT_MESSAGE
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
struct Object_14090DB00;
struct ROOM;
struct UNIT;
struct UNIT
{
    char _unk0x00[0x160];
    UNIT* p160;                             // 0x160
};

static __forceinline void* sub_000000014090D8B0(void* a0) { return (void*)dbg_14090D8B0::sub_000000014090D8B0((void*)a0); }
static __forceinline void sub_000000014090DB00(Object_14090DB00* a0) { dbg_14090DB00::sub_000000014090DB00((dbg_14090DB00::Object_14090DB00*)a0); }
struct D2UnitStrc;
int STATLIST_GetUnitAlignment(D2UnitStrc*);   // 0x000000014020F240
static __forceinline int Call_STATLIST_GetUnitAlignment(UNIT* a0) { return (int)STATLIST_GetUnitAlignment((D2UnitStrc*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct D2UnitStrc;
void sub_0000000140262540(D2UnitStrc*);   // 0x0000000140262540
static __forceinline void Call_sub_0000000140262540(UNIT* a0) { sub_0000000140262540((D2UnitStrc*)a0); }
static __forceinline int sTestUnitInRoom(UNIT* a0, ROOM* a1, int a2) { return dbg_140A81EF0::sTestUnitInRoom((dbg_140A81EF0::UNIT*)a0, (dbg_140A81EF0::ROOM*)a1, a2); }

// 0x0000000140262350
int UNITROOM_AddUnitToRoom(UNIT* hUnit, ROOM* hRoom, int nArg3)
{
    UNIT* ptUnit = hUnit;
    D2_ASSERT(ptUnit);
    D2_ASSERT(hRoom);
    D2_ASSERT(sTestUnitInRoom(hUnit, hRoom, 1));
    UNIT** pptUnitFirst = (UNIT**)sub_000000014090D8B0(hRoom);
    D2_ASSERT(pptUnitFirst);
    ptUnit->p160 = *pptUnitFirst;
    *pptUnitFirst = ptUnit;
    Call_sub_0000000140262540(hUnit);
    switch (UnitGetType(hUnit))
    {
    case 0:
        sub_000000014090DB00((Object_14090DB00*)hRoom);
        break;
    case 1:
        if (Call_STATLIST_GetUnitAlignment(hUnit) == 2)
            sub_000000014090DB00((Object_14090DB00*)hRoom);
    }
    return 1;
}
