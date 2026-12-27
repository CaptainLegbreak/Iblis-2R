// The Debug build's source for this function (Iblis-2R-Debug 0x140EEAC60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include "D2Assert.h"
namespace dbg_1409F3A00 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F3A00;
struct Object_1409F3A00
{
    char _unk0x00[0x124];
    int n124;                               // 0x124
};

static __forceinline void sub_00000001409F3A00(void* hUnit, int nArg2, int nArg3)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return;
    if (nArg3 != 0)
    {
        ((Object_1409F3A00*)hUnit)->n124 |= nArg2;
        return;
    }
    ((Object_1409F3A00*)hUnit)->n124 &= ~nArg2;
}
#undef BC_ASSERT
}
namespace dbg_1409F4550 {
static __forceinline void sub_00000001409F3A00(void* a0, int a1, int a2) { dbg_1409F3A00::sub_00000001409F3A00((void*)a0, a1, a2); }

static __forceinline void sub_00000001409F4550(void* pArg1, int nArg2)
{
    sub_00000001409F3A00(pArg1, 0x20000, nArg2);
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
namespace dbg_140CC9740 {
struct D2GameStrc;
struct UNIT;

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    UNIT* pUnit;                                 // +0x08
    UNIT* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    long long nUnk28;                                  // +0x28
};

struct D2UnitStrc;
struct ModeChange;
void sub_000000014038CB80(D2UnitStrc*, int, ModeChange*);   // 0x000000014038CB80
static __forceinline void Call_sub_000000014038CB80(UNIT* a0, int a1, D2MonsterModeEvent* a2) { sub_000000014038CB80((D2UnitStrc*)a0, a1, (ModeChange*)a2); }
struct D2GameStrc;
struct ModeChange;
void D2GAME_ModeChange(D2GameStrc*, ModeChange*, int);   // 0x000000014038C4A0
static __forceinline void Call_D2GAME_ModeChange(D2GameStrc* a0, D2MonsterModeEvent* a1, int a2) { D2GAME_ModeChange((D2GameStrc*)a0, (ModeChange*)a1, a2); }

static __forceinline void sub_0000000140CC9740(D2GameStrc* pGame, UNIT* pUnit, int nMode, UNIT* pTarget)
{
    D2MonsterModeEvent tEvent;
    Call_sub_000000014038CB80(pUnit, nMode, &tEvent);
    tEvent.pOwner = pTarget;
    Call_D2GAME_ModeChange(pGame, &tEvent, 1);
}

}
struct D2GameStrc;
struct Object_1409F7650;
struct Object_1409F7650_1;
struct Object_140EEAC60;
struct Object_140EEAC60_1;
struct UNIT;
struct Object_140EEAC60_1
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
    int n48;                                // 0x48
};
struct Object_140EEAC60
{
    Object_140EEAC60_1* p00;                // 0x00
    char _unk0x08[0x8];
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
};
struct Object_1409F7650_1
{
    unsigned int n00;                       // 0x00
    unsigned int n04;                       // 0x04
};
struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

static __forceinline void sub_00000001409F4550(void* a0, int a1) { dbg_1409F4550::sub_00000001409F4550((void*)a0, a1); }
static __forceinline void UNITS_GetCoords(Object_1409F7650* a0, Object_1409F7650_1* a1) { dbg_1409F7650::UNITS_GetCoords((dbg_1409F7650::Object_1409F7650*)a0, (dbg_1409F7650::Object_1409F7650_1*)a1); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }

// 0x000000014043CAA0
void sub_000000014043CAA0(D2GameStrc* pArg1, Object_1409F7650* pArg2, Object_140EEAC60* pArg3)
{
    UNIT* pLocal1 = pArg3->p10;
    int nLocal2 = pArg3->n20;
    int nLocal3 = pArg3->n24;
    Object_140EEAC60_1* pLocal4 = pArg3->p00;
    sub_00000001409F4550(pArg2, 1);
    Object_1409F7650_1 tLocal5;
    UNITS_GetCoords(pArg2, &tLocal5);
    if (pLocal1 && nLocal2 < 5)
    {
        if (pLocal4->n44 == 0)
        {
            pLocal4->n44 = 1;
            pLocal4->n48 = pArg1->dwGameFrame;
            sub_0000000140CC9740(pArg1, (UNIT*)pArg2, 9, pLocal1);
            return;
        }
        if (nLocal3 != 0 && pArg1->dwGameFrame > pLocal4->n48)
        {
            Object_1409F7650_1 tLocal6;
            UNITS_GetCoords((Object_1409F7650*)pLocal1, &tLocal6);
            if (tLocal5.n00 >= tLocal6.n00 && tLocal5.n04 <= tLocal6.n04)
            {
                sub_0000000140CC9740(pArg1, (UNIT*)pArg2, 4, pLocal1);
                pLocal4->n48 = pArg1->dwGameFrame + 35;
            }
            else if (tLocal5.n00 <= tLocal6.n00 && tLocal5.n04 >= tLocal6.n04)
            {
                sub_0000000140CC9740(pArg1, (UNIT*)pArg2, 5, pLocal1);
                pLocal4->n48 = pArg1->dwGameFrame + 35;
            }
            else
            {
                sub_0000000140CC9740(pArg1, (UNIT*)pArg2, 8, pLocal1);
                pLocal4->n48 = pArg1->dwGameFrame + 5;
            }
            return;
        }
        sub_0000000140CC9740(pArg1, (UNIT*)pArg2, 8, pLocal1);
        return;
    }
    if (pLocal4->n44 != 0)
    {
        sub_0000000140CC9740(pArg1, (UNIT*)pArg2, 8, pLocal1);
        return;
    }
    Call_sub_00000001403D47E0(pArg1, (UNIT*)pArg2, 15);
}
