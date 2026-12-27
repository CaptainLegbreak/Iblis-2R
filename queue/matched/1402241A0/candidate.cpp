// The Debug build's source for this function (Iblis-2R-Debug 0x1409EECD0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include "D2Assert.h"
extern float g_00000001418B32E0[512];   // 0x00000001418B32E0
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
namespace dbg_1409F8BB0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F8BB0;
struct Object_1409F8BB0_1;
struct Object_1409F8BB0_1
{
    char _unk0x00[0xFA];
    unsigned char nFA;                      // 0xFA
};
struct Object_1409F8BB0
{
    int n00;                                // 0x00
    char _unk0x04[0xC];
    Object_1409F8BB0_1** p10;               // 0x10
};

static __forceinline int sub_00000001409F8BB0(Object_1409F8BB0* pArg1)
{
    Object_1409F8BB0* ptUnit = pArg1;
    D2_ASSERT(ptUnit);
    if (ptUnit->n00 == 2)
        return (*ptUnit->p10)->nFA;
    return 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F8C70 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_OBJECT = 2,
};
struct Object_1409F8C70;
struct Object_1409F8C70_1;
struct Object_1409F8C70_1
{
    char _unk0x00[0xFC];
    unsigned char nFC;                      // 0xFC
};
struct Object_1409F8C70
{
    int eType;                              // 0x00
    char _unk0x04[0xC];
    Object_1409F8C70_1** p10;               // 0x10
};

static __forceinline int sub_00000001409F8C70(Object_1409F8C70* pArg1)
{
    Object_1409F8C70* ptUnit = pArg1;
    BC_ASSERT(ptUnit->eType == UNIT_OBJECT);
    if ((*ptUnit->p10)->nFC == 1)
        return 1;
    return 0;
}
#undef BC_ASSERT
}
namespace dbg_1409EEBC0 {
struct Object_1409EEBC0;
struct Object_1409EEBC0_1;
struct UNIT;
struct Object_1409EEBC0_1
{
    char _unk0x00[0x38];
    Object_1409EEBC0* p38;                  // 0x38
};
struct Object_1409EEBC0
{
    unsigned int n00;                       // 0x00
    unsigned int n04;                       // 0x04
    char _unk0x08[0x8];
    unsigned short n10;                     // 0x10
    unsigned short n12;                     // 0x12
    char _unk0x14[0x5C];
    UNIT* p70;                              // 0x70
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline int sub_00000001409F8BB0(void* a0) { return dbg_1409F8BB0::sub_00000001409F8BB0((dbg_1409F8BB0::Object_1409F8BB0*)a0); }
static __forceinline int sub_00000001409F8C70(void* a0) { return dbg_1409F8C70::sub_00000001409F8C70((dbg_1409F8C70::Object_1409F8C70*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline unsigned char sub_00000001409EEBC0(Object_1409EEBC0_1* pArg1)
{
    Object_1409EEBC0* pLocal1 = pArg1->p38;
    UNIT* pLocal2 = pLocal1->p70;
    (void)(sub_00000001409F8BB0(pLocal2) || (_wassert((wchar_t const*)L"UnitIsDoor(hTarget)", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Path\\Path.cpp", 952), 0));
    if (sub_00000001409F8C70(pLocal2))
    {
        if ((unsigned int)(unsigned short)(pLocal1->n04 >> 16) < UnitGetGameY(pLocal2))
            pLocal1->n12 -= 2;
        else
            pLocal1->n12 += 2;
    }
    else if ((unsigned int)(unsigned short)(pLocal1->n00 >> 16) < UnitGetGameX(pLocal2))
        pLocal1->n10 -= 2;
    else
        pLocal1->n10 += 2;
    return 4;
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
namespace dbg_1409E8A80 {
struct Object_1409E8A80;
struct Object_1409E8A80
{
    char _unk0x00[0x80];
    float f80;                              // 0x80
};

static __forceinline float sub_00000001409E8A80(Object_1409E8A80* pArg1)
{
    if (!pArg1)
        return 0.0f;
    Object_1409E8A80* pLocal1 = pArg1;
    return pLocal1->f80;
}

}
namespace dbg_1409E8A50 {
typedef struct Object_1409E8A80 Object_1409E8A80;

static __forceinline float sub_00000001409E8A80(Object_1409E8A80* a0) { return dbg_1409E8A80::sub_00000001409E8A80((dbg_1409E8A80::Object_1409E8A80*)a0); }

static __forceinline unsigned char PATH_GetDirection(void* pArg1)
{
    return (int)sub_00000001409E8A80((Object_1409E8A80*)pArg1);
}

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
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_ROOMTILE);
    return pUnit->pDynamicPath;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_141973960 {

static __forceinline float sub_0000000141973960(int nArg1)
{
    return g_00000001418B32E0[nArg1 + 128 & 511];
}

}
namespace dbg_1419739A0 {

static __forceinline float sub_00000001419739A0(int nArg1)
{
    return g_00000001418B32E0[nArg1 & 511];
}

}
namespace dbg_140B07FB0 {
#define BC_ASSERT(...) ((void)0)
struct D2DynamicPathStrc;
struct Object_140B07FB0;
struct UNIT;
struct Object_140B07FB0
{
    char _unk0x00[0x10];
    unsigned short n10;                     // 0x10
    unsigned short n12;                     // 0x12
    char _unk0x14[0x5C];
    UNIT* hTarget;                          // 0x70
    char _unk0x78[0x15];
    unsigned char n8D;                      // 0x8D
};

static __forceinline int sub_00000001409E8A50(void* a0) { return (int)dbg_1409E8A50::PATH_GetDirection((void*)a0); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
static __forceinline float sub_0000000141973960(int a0) { return dbg_141973960::sub_0000000141973960(a0); }
static __forceinline float sub_00000001419739A0(int a0) { return dbg_1419739A0::sub_00000001419739A0(a0); }

static __forceinline void sub_0000000140B07FB0(Object_140B07FB0* ptPath)
{
    D2_ASSERT(ptPath);
    BC_ASSERT(ptPath->hTarget);
    int nLocal1 = sub_00000001409E8A50(sub_00000001409F41F0(ptPath->hTarget));
    nLocal1 <<= 3;
    nLocal1 += ptPath->n8D << 8;
    nLocal1 &= 511;
    float fLocal2 = (float)ptPath->n8D;
    int nLocal3 = ptPath->n10;
    ptPath->n10 = (unsigned short)(nLocal3 + (int)(sub_0000000141973960(nLocal1) * fLocal2));
    int nLocal4 = ptPath->n12;
    ptPath->n12 = (unsigned short)(nLocal4 + (int)(sub_00000001419739A0(nLocal1) * fLocal2));
}
#undef BC_ASSERT
}
struct Object_1409EEBC0_1;
struct Object_1409EECD0;
struct UNIT;
struct Object_1409EECD0
{
    char _unk0x00[0x10];
    unsigned short n10;                     // 0x10
    unsigned short n12;                     // 0x12
    char _unk0x14[0x2C];
    int* p40;                               // 0x40
    int n48;                                // 0x48
    char _unk0x4C[0x24];
    UNIT* p70;                              // 0x70
    char _unk0x78[0x15];
    unsigned char n8D;                      // 0x8D
    char _unk0x8E[0x2F3];
    unsigned char n381;                     // 0x381
};
struct Object_1409EEBC0_1
{
    char _unk0x00[0x38];
    Object_1409EECD0* p38;                  // 0x38
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline unsigned char sub_00000001409EEBC0(Object_1409EEBC0_1* a0) { return (unsigned char)dbg_1409EEBC0::sub_00000001409EEBC0((dbg_1409EEBC0::Object_1409EEBC0_1*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int sub_00000001409F8BB0(void* a0) { return dbg_1409F8BB0::sub_00000001409F8BB0((dbg_1409F8BB0::Object_1409F8BB0*)a0); }
static __forceinline void sub_0000000140B07FB0(void* a0) { dbg_140B07FB0::sub_0000000140B07FB0((dbg_140B07FB0::Object_140B07FB0*)a0); }

// 0x00000001402241A0
unsigned char sub_00000001402241A0(Object_1409EEBC0_1* pArg1)
{
    Object_1409EECD0* pLocal1 = pArg1->p38;
    if (pLocal1->p70)
    {
        UNIT* pLocal2 = pLocal1->p70;
        if (!(pLocal1->n48 & 0x10) || *pLocal1->p40 != 1 || !pLocal1->n381)
        {
            pLocal1->n10 = UnitGetGameX(pLocal2);
            pLocal1->n12 = UnitGetGameY(pLocal2);
        }
        if (!pLocal1->n10 && !pLocal1->n12)
            return 0;
        switch (UnitGetType(pLocal2))
        {
        case 4:
            return 4;
        case 2:
            if (sub_00000001409F8BB0(pLocal2))
                return sub_00000001409EEBC0(pArg1);
            return 2;
        case 0:
        case 1:
            if (pLocal1->n8D)
                sub_0000000140B07FB0(pLocal1);
            return 1;
        }
    }
    return 1;
}
