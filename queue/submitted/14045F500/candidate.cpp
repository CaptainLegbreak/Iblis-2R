// The Debug build's source for this function (Iblis-2R-Debug 0x140ED7250) with the calls the Release build inlines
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
namespace dbg_1409E8EF0 {
struct Object_1409E8EF0;
struct Object_1409E8EF0
{
    char _unk0x00[0x10];
    short n10;                              // 0x10
    short n12;                              // 0x12
    char _unk0x14[0x5C];
    void* p70;                              // 0x70
};

static __forceinline void sub_00000001409E8EF0(Object_1409E8EF0* pArg1, unsigned int nArg2, unsigned int nArg3)
{
    if (!pArg1)
        return;
    Object_1409E8EF0* pLocal1 = pArg1;
    pLocal1->n10 = (short)nArg2;
    pLocal1->n12 = (short)nArg3;
    pLocal1->p70 = nullptr;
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
namespace dbg_140ADBB00 {
extern unsigned char g_000000014163C870[];   // 0x000000014163C870

static __forceinline unsigned char sub_0000000140ADBB00(unsigned char nArg1)
{
    return g_000000014163C870[(unsigned long long)(unsigned int)nArg1];
}

}
struct D2DynamicPathStrc;
struct D2GameStrc;
struct UNIT;
struct Object_140ED7250;
struct Object_140ED7250_1;
struct Object_140ED7250_2;
struct Object_140ED7250_3;
struct Object_140ED7250_4;
struct Object_140ED7250
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    void* p10;                          // 0x10
    char _unk0x18[0x8];
    int n20;                            // 0x20
    char _unk0x24[0x4];
    void* p28;                          // 0x28
    char _unk0x30[0x8];
    unsigned char n38;                  // 0x38
};
struct Object_140ED7250_1
{
    char _unk0x00[0x90];
    unsigned short a90[3];
    unsigned short a96[3];
    unsigned short a9C[3];
    unsigned short aA2[3];
    unsigned short aA8[142];
    unsigned short a1C4[8];
    unsigned char a1D4[1];
};
struct Object_140ED7250_2
{
    char _unk0x00[0x44];
    int n44;                            // 0x44
    int n48;                            // 0x48
    int n4C;                            // 0x4C
};
struct Object_140ED7250_3
{
    char _unk0x00[0x170];
    int n170;                           // 0x170
};
struct Object_140ED7250_4
{
    long long _unk0x00[4];
};

extern char g_00000001416477A0[];   // 0x00000001416477A0
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline void PATH_SetTargetPos(void* a0, unsigned int a1, unsigned int a2) { dbg_1409E8EF0::sub_00000001409E8EF0((dbg_1409E8EF0::Object_1409E8EF0*)a0, (unsigned int)a1, (unsigned int)a2); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
struct Unit_140237D10;
struct Link_140237D10;
void sub_0000000140237D10(Unit_140237D10*, Link_140237D10*);   // 0x0000000140237D10
static __forceinline void Call_sub_0000000140237D10(UNIT* a0, void* a1) { sub_0000000140237D10((Unit_140237D10*)a0, (Link_140237D10*)a1); }
struct D2UnitStrc;
unsigned char sub_000000014023A290(D2UnitStrc*, int, int);   // 0x000000014023A290
static __forceinline unsigned char Call_sub_000000014023A290(void* a0, int a1, int a2) { return sub_000000014023A290((D2UnitStrc*)a0, a1, a2); }
static __forceinline unsigned char sub_0000000140ADBB00(unsigned char a0) { return dbg_140ADBB00::sub_0000000140ADBB00((unsigned char)a0); }
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game*, Unit*, unsigned char, int, Unit*, int, int, unsigned char);   // 0x00000001403D4660
static __forceinline int Call_AITACTICS_UseSkill(D2GameStrc* a0, UNIT* a1, unsigned char a2, int a3, void* a4, int a5, int a6, unsigned char a7) { return (int)AITACTICS_UseSkill((Game*)a0, (Unit*)a1, (unsigned char)a2, a3, (Unit*)a4, a5, a6, (unsigned char)a7); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
struct D2GameStrc;
struct D2UnitStrc;
int sub_0000000140447EB0(D2GameStrc*, D2UnitStrc*, int, D2UnitStrc*, int, int);   // 0x0000000140447EB0
static __forceinline int Call_sub_0000000140447EB0(void* a0, void* a1, int a2, void* a3, int a4, int a5) { return (int)sub_0000000140447EB0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2, (D2UnitStrc*)a3, a4, a5); }

extern Object_140ED7250_4 g_0000000141647670[];   // 0x0000000141647670

// 0x000000014045F500
void sub_000000014045F500(Object_140ED7250_3* pArg1, void* pArg2, Object_140ED7250* pArg3)
{
    int nLocal1 = pArg3->n20;
    void* pLocal2 = pArg3->p10;
    Object_140ED7250_1* pLocal3 = (Object_140ED7250_1*)pArg3->p28;
    Object_140ED7250_2* pLocal4 = (Object_140ED7250_2*)pArg3->p00;
    unsigned char nLocal5 = pArg3->n38;
    if ((short)pLocal3->a1C4[0] >= 0 && !pLocal4->n44)
    {
        Call_AITACTICS_UseSkill((D2GameStrc*)pArg1, (UNIT*)pArg2, pLocal3->a1D4[0], (short)pLocal3->a1C4[0], 0, 0, 0, 0);
        pLocal4->n4C = 0;
        pLocal4->n44 = pArg1->n170;
        return;
    }
    if (pArg1->n170 < pLocal4->n44)
    {
        Call_sub_00000001403D47E0((D2GameStrc*)pArg1, (UNIT*)pArg2, 10);
        return;
    }
    if (nLocal1 > (short)pLocal3->aA2[nLocal5])
    {
        if (pLocal4->n48 > 0)
        {
            --pLocal4->n48;
        }
        Call_sub_00000001403D47E0((D2GameStrc*)pArg1, (UNIT*)pArg2, 15);
        return;
    }
    int nLocal6 = UnitGetGameX((UNIT*)pLocal2);
    int nLocal7 = UnitGetGameY((UNIT*)pLocal2);
    int nLocal8 = UnitGetGameX((UNIT*)pArg2);
    int nLocal9 = UnitGetGameY((UNIT*)pArg2);
    int nDir = Call_sub_000000014023A290(pArg2, nLocal6, nLocal7);
    int nLocal11 = pLocal4->n4C % 8;
    int nLocal10 = sub_0000000140ADBB00(nDir) % 8;
    nLocal11 = ((int*)(g_0000000141647670 + nLocal10))[nLocal11];
    pLocal4->n4C = nLocal11;
    int nDist = (short)pLocal3->aA8[nLocal5];
    nLocal8 += ((int*)((void**)g_00000001416477A0 + nLocal11))[0] * nDist;
    nLocal9 += ((int*)((void**)g_00000001416477A0 + nLocal11))[1] * nDist;
    Call_sub_0000000140237D10((UNIT*)pArg2, pLocal2);
    if ((short)pLocal3->a1C4[0] >= 0 && Call_sub_0000000140447EB0(pArg1, pArg2, (short)pLocal3->a1C4[0], pLocal2, nLocal8, nLocal9))
    {
        int nLocal12 = UnitGetGameY((UNIT*)pLocal2);
        int nLocal13 = UnitGetGameX((UNIT*)pLocal2);
        int nLocal14 = (short)pLocal3->a1C4[0];
        if (Call_sub_0000000140447EB0(pArg1, pArg2, nLocal14, pLocal2, nLocal13, nLocal12))
        {
            Call_AITACTICS_UseSkill((D2GameStrc*)pArg1, (UNIT*)pArg2, pLocal3->a1D4[0], (short)pLocal3->a1C4[0], 0, nLocal8, nLocal9, 0);
            PATH_SetTargetPos(sub_00000001409F41F0((UNIT*)pArg2), nLocal8, nLocal9);
            ++pLocal4->n48;
            if (pLocal4->n48 > (short)pLocal3->a96[nLocal5])
            {
                pLocal4->n44 = (short)pLocal3->a9C[nLocal5] + pArg1->n170;
                pLocal4->n48 = 0;
            }
            else
            {
                pLocal4->n44 = (short)pLocal3->a90[nLocal5] + pArg1->n170;
            }
            return;
        }
    }
    if (pLocal4->n48 > 0)
    {
        --pLocal4->n48;
    }
    Call_sub_00000001403D47E0((D2GameStrc*)pArg1, (UNIT*)pArg2, 10);
}
