// The Debug build's source for this function (Iblis-2R-Debug 0x1409F6A00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include "D2Assert.h"
namespace dbg_140388C40 {
struct Object_140388C40;
struct Object_140388C40_1;
struct Object_140388C40_2;
struct Object_140388C40_2
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};
struct Object_140388C40_1
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};
struct Object_140388C40
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};

static __forceinline void* sub_0000000140388C40(Object_140388C40_1* pArg1, Object_140388C40_2* pArg2)
{
    Object_140388C40 tLocal1;
    tLocal1.f00 = pArg1->f00 - pArg2->f00;
    tLocal1.f04 = pArg1->f04 - pArg2->f04;
    return (void*)*(long long*)&tLocal1;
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
namespace dbg_1409E9A00 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline int sub_00000001409E9A00(int* pArg1)
{
    int* pLocal1 = pArg1;
    (void)(pArg1 || (_wassert((const wchar_t*)L"hPath != nullptr", (const wchar_t*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Path\\Path.cpp", 0x943), 0));
    return *pLocal1;
}
#undef _wassert
}
namespace dbg_1409E9A50 {
struct Object_1409E9A50;
struct Object_1409E9A50
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline int sub_00000001409E9A50(void* pArg1)
{
    Object_1409E9A50* pLocal1 = (Object_1409E9A50*)pArg1;
    pArg1 || (_wassert(L"hPath != nullptr", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Path\\Path.cpp", 0x94D), 0);
    return pLocal1->n04;
}
#undef _wassert
}
namespace dbg_140391BE0 {
#define BC_ASSERT(...) ((void)0)
struct Object_140391BE0;
struct UNIT;
struct Object_140391BE0
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};
struct UNIT
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x34];
    void* p38;                              // 0x38
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline int sub_00000001409E9A00(void* a0) { return dbg_1409E9A00::sub_00000001409E9A00((int*)a0); }
static __forceinline int sub_00000001409E9A50(void* a0) { return dbg_1409E9A50::sub_00000001409E9A50((void*)a0); }

static __forceinline void sub_0000000140391BE0(UNIT* hUnit, Object_140391BE0* pArg2)
{

    UNIT* pLocal1 = hUnit;
    switch (pLocal1->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pArg2->f00 = (float)(unsigned int)UnitGetGameX(hUnit);
        pArg2->f04 = (float)(unsigned int)UnitGetGameY(hUnit);
        return;
    }
    if (pLocal1->p38)
    {
        pArg2->f00 = (float)sub_00000001409E9A00(pLocal1->p38) / 65536.0f;
        pArg2->f04 = (float)sub_00000001409E9A50(pLocal1->p38) / 65536.0f;
    }
}
#undef BC_ASSERT
}
namespace dbg_140508DE0 {
struct Object_140508DE0;
struct Object_140508DE0_1;
struct Object_140508DE0_1
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};
struct Object_140508DE0
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};

static __forceinline float sub_0000000140508DE0(Object_140508DE0* pArg1, Object_140508DE0_1* pArg2)
{
    return pArg1->f00 * pArg2->f00 + pArg1->f04 * pArg2->f04;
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
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F41F0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DynamicPathStrc;
enum { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_ROOMTILE };
struct UNIT
{
    int dwUnitType;
    unsigned char pad[0x34];
    D2DynamicPathStrc* pDynamicPath;
};
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit->dwUnitType != UNIT_ROOMTILE);
    return pUnit->pDynamicPath;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
struct D2DynamicPathStrc;
struct Object_140388C40_1;
struct Object_140388C40_2;
struct Object_140391BE0;
struct Object_140508DE0;
struct Object_140508DE0_1;
struct UNIT;
struct Object_1409F6A00;
struct Object_1409F6A00_1;
struct Object_1409F6A00
{
    void* p00;                          // 0x00
    float f08;                          // 0x08
    float f0C;                          // 0x0C
};
#pragma pack(push, 1)
struct Object_1409F6A00_1
{
    char _unk0x00[0x96];
    void* p96;                          // 0x96
};
#pragma pack(pop)

static __forceinline void* sub_0000000140388C40(Object_140388C40_1* a0, Object_140388C40_2* a1) { return (void*)dbg_140388C40::sub_0000000140388C40((dbg_140388C40::Object_140388C40_1*)a0, (dbg_140388C40::Object_140388C40_2*)a1); }
static __forceinline void sub_0000000140391BE0(UNIT* a0, Object_140391BE0* a1) { dbg_140391BE0::sub_0000000140391BE0((dbg_140391BE0::UNIT*)a0, (dbg_140391BE0::Object_140391BE0*)a1); }
static __forceinline float sub_0000000140508DE0(Object_140508DE0* a0, Object_140508DE0_1* a1) { return dbg_140508DE0::sub_0000000140508DE0((dbg_140508DE0::Object_140508DE0*)a0, (dbg_140508DE0::Object_140508DE0_1*)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
struct Unit;
int sub_000000014023C840(Unit*);   // 0x000000014023C840
static __forceinline int Call_sub_000000014023C840(UNIT* a0) { return (int)sub_000000014023C840((Unit*)a0); }

// 0x000000014023C940
int sub_000000014023C940(void* pArg1, void* pArg2)
{
    int nLocal1 = 0;
    if (!UnitGetType((UNIT*)pArg1))
    {
        if (Call_sub_000000014023C840((UNIT*)pArg2))
        {
            void* pLocal2;
            sub_0000000140391BE0((UNIT*)pArg1, (Object_140391BE0*)(&pLocal2));
            void* pLocal3;
            sub_0000000140391BE0((UNIT*)pArg2, (Object_140391BE0*)(&pLocal3));
            void* pLocal4 = sub_0000000140388C40((Object_140388C40_1*)(&pLocal3), (Object_140388C40_2*)(&pLocal2));
            Object_1409F6A00_1* pLocal5 = (Object_1409F6A00_1*)sub_00000001409F41F0((UNIT*)pArg2);
            Object_1409F6A00 tLocal6;
            tLocal6.p00 = pLocal5->p96;
            tLocal6.f08 = (float)(*(int*)((char*)&tLocal6 + 0));
            tLocal6.f0C = (float)(*(int*)((char*)&tLocal6 + 4));
            float fLocal7 = sub_0000000140508DE0((Object_140508DE0*)(&pLocal4), (Object_140508DE0_1*)(&tLocal6.f08));
            nLocal1 = 0.0f > fLocal7;
        }
    }
    else
    {
        nLocal1 = Call_sub_000000014023C840((UNIT*)pArg1) != 0;
    }
    return nLocal1;
}
