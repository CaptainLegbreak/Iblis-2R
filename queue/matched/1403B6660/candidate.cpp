// The Debug build's source for this function (Iblis-2R-Debug 0x140EA3700) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include "D2Assert.h"
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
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
struct D2GameStrc;
struct Object_1409F7650;
struct Object_1409F7650_1;
struct Object_140EA3700;
struct Object_140EA3700_1;
struct ROOM;
struct UNIT;
struct Object_140EA3700_1
{
    char _unk0x00[0x8];
    D2GameStrc* p08;                        // 0x08
    char _unk0x10[0x10];
    unsigned char n20;                      // 0x20
};
struct Object_140EA3700
{
    char _unk0x00[0x12];
    unsigned char n12;                      // 0x12
    char _unk0x13[0x2];
    unsigned char n15;                      // 0x15
    char _unk0x16[0xE];
    int n24;                                // 0x24
    int n28;                                // 0x28
    char _unk0x2C[0x10];
    int n3C;                                // 0x3C
    char _unk0x40[0x4];
    short n44;                              // 0x44
};
struct Object_1409F7650_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct UNIT
{
    char _unk0x00[0x124];
    int n124;                               // 0x124
};

static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline void UNITS_GetCoords(Object_1409F7650* a0, Object_1409F7650_1* a1) { dbg_1409F7650::UNITS_GetCoords((dbg_1409F7650::Object_1409F7650*)a0, (dbg_1409F7650::Object_1409F7650_1*)a1); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }
void* sub_000000014032B170(int, int, int, int, void*, void*, short, int, int, void*);   // 0x000000014032B170
static __forceinline void* Call_sub_000000014032B170(int a0, int a1, int a2, int a3, D2GameStrc* a4, UNIT* a5, unsigned short a6, int a7, int a8, void* a9) { return (void*)sub_000000014032B170(a0, a1, a2, a3, (void*)a4, (void*)a5, (short)a6, a7, a8, (void*)a9); }

// 0x00000001403B6660
void ACT2Q4_InitializeHaremBlockerObject(Object_140EA3700_1* pArg1, Object_1409F7650* pArg2)
{
    Object_140EA3700* pLocal1 = (Object_140EA3700*)(&pArg1->n20);
    Object_1409F7650_1 tLocal2;
    UNITS_GetCoords(pArg2, &tLocal2);
    if (!pLocal1->n12 && !pLocal1->n15)
    {
        pLocal1->n44 = 0;
        pLocal1->n24 = tLocal2.n00 - 2;
        pLocal1->n28 = tLocal2.n04 - 1;
        ROOM* pLocal3 = Call_UNITS_GetRoom((UNIT*)pArg2);
        D2GameStrc* pLocal4 = pArg1->p08;
        int nLocal5 = pLocal1->n28;
        int nLocal6 = pLocal1->n24;
        UNIT* pLocal7 = (UNIT*)Call_sub_000000014032B170(2, 318, nLocal6, nLocal5, pLocal4, (UNIT*)pLocal3, 1, 0, 0, nullptr);
        if (!pLocal7)
        {
            pLocal1->n28 = tLocal2.n04;
            ROOM* pLocal8 = Call_UNITS_GetRoom((UNIT*)pArg2);
            D2GameStrc* pLocal9 = pArg1->p08;
            int nLocal10 = pLocal1->n28;
            int nLocal11 = pLocal1->n24;
            pLocal7 = (UNIT*)Call_sub_000000014032B170(2, 318, nLocal11, nLocal10, pLocal9, (UNIT*)pLocal8, 1, 0, 0, nullptr);
        }
        if (pLocal7)
        {
            pLocal7->n124 |= 0x3000000;
            pLocal1->n15 = 1;
            pLocal1->n3C = UnitGetIdEx(pLocal7, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a2q4.cpp", 0x404);
        }
    }
}
