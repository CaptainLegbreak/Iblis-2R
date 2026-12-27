// The Debug build's source for this function (Iblis-2R-Debug 0x140C27BF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include "D2Assert.h"
namespace dbg_14090E170 {
struct Object_14090E170;
struct Object_14090E170
{
    char _unk0x00[0xA8];
    void* pB0;                              // 0xB0
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014090E170(void* pArg1)
{
    Object_14090E170* pLocal1 = (Object_14090E170*)pArg1;
    pLocal1 || (_wassert(L"ptRoom", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 0x267), 0);
    return pLocal1->pB0;
}
#undef _wassert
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
    D2_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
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
struct D2CoordStrc;
struct ROOM;
struct UNIT;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

static __forceinline void* sub_000000014090E170(void* a0) { return (void*)dbg_14090E170::sub_000000014090E170((void*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UNITS_GetUnitClassId(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline UNIT* sub_00000001409F4150(UNIT* a0) { return (UNIT*)dbg_1409F4150::sub_00000001409F4150((dbg_1409F4150::Object_1409F4150*)a0); }
static __forceinline void UNITS_GetCoords(UNIT* a0, D2CoordStrc* a1) { dbg_1409F7650::UNITS_GetCoords((dbg_1409F7650::Object_1409F7650*)a0, (dbg_1409F7650::Object_1409F7650_1*)a1); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }
struct Unit;
void UNITS_ChangeAnimMode(Unit*, int);   // 0x0000000140238380
static __forceinline void Call_UNITS_ChangeAnimMode(UNIT* a0, int a1) { UNITS_ChangeAnimMode((Unit*)a0, a1); }
struct D2UnitStrc;
void sub_0000000140237A30(D2UnitStrc*);   // 0x0000000140237A30
static __forceinline void Call_sub_0000000140237A30(UNIT* a0) { sub_0000000140237A30((D2UnitStrc*)a0); }

// 0x000000014034E400
void sub_000000014034E400(UNIT* pArg1, int nArg2)
{
    ROOM* pLocal1 = Call_UNITS_GetRoom(pArg1);
    if (pLocal1)
    {
        UNIT* pLocal2 = (UNIT*)sub_000000014090E170(pLocal1);
        while (pLocal2)
        {
            UNIT* pLocal3 = sub_00000001409F4150(pLocal2);
            if (pLocal2 && UnitGetType(pLocal2) == 2 && UNITS_GetUnitClassId(pLocal2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Unit\\SUnitDmg.cpp", 0x95A) == nArg2)
            {
                D2CoordStrc tLocal4;
                UNITS_GetCoords(pLocal2, &tLocal4);
                D2CoordStrc tLocal5;
                UNITS_GetCoords(pArg1, &tLocal5);
                if (tLocal4.nX == tLocal5.nX && tLocal4.nY == tLocal5.nY)
                {
                    Call_UNITS_ChangeAnimMode(pLocal2, 2);
                    Call_sub_0000000140237A30(pLocal2);
                    break;
                }
            }
            pLocal2 = pLocal3;
        }
    }
}
