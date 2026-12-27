// The Debug build's source for this function (Iblis-2R-Debug 0x140C1BB60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "D2Assert.h"
namespace dbg_1409D49C0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409D49C0;
struct Object_1409D49C0
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

static __forceinline void sub_00000001409D49C0(Object_1409D49C0* skillInfo, void* pArg2)
{

    if (!skillInfo)
    {
        return;
    }
    skillInfo->p18 = pArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409F65C0 {
struct Object_1409F65C0;
struct Object_1409F65C0
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline void sub_00000001409F65C0(Object_1409F65C0* pArg1, int nArg2)
{
    if (!pArg1)
        return;
    pArg1->n12C = nArg2;
}

}
namespace dbg_1409F6540 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F65C0;
struct Object_1409F65C0
{
    char _unk0x00[0x100];
    void* p100;                             // 0x100
};

static __forceinline void sub_00000001409D49C0(void* a0, void* a1) { dbg_1409D49C0::sub_00000001409D49C0((dbg_1409D49C0::Object_1409D49C0*)a0, (void*)a1); }
static __forceinline void sub_00000001409F65C0(Object_1409F65C0* a0, int a1) { dbg_1409F65C0::sub_00000001409F65C0((dbg_1409F65C0::Object_1409F65C0*)a0, a1); }

static __forceinline void sub_00000001409F6540(Object_1409F65C0* hUnit, void* pArg2, int nArg3)
{
    D2_ASSERT(hUnit);
    sub_00000001409D49C0(hUnit->p100, pArg2);
    sub_00000001409F65C0(hUnit, nArg3);
}
#undef BC_ASSERT
}
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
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
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_1409F67C0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int sub_00000001409F3900(void* a0, int a1) { return dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UNITS_GetUnitMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }

static __forceinline int UnitIsDead(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 1;
    if (sub_00000001409F3900(hUnit, 0x10000))
        return 1;
    switch (UnitGetType(hUnit))
    {
    case 1:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (sub_00000001409F3980(hUnit, 0x4000000))
        return 1;
    return 0;
}
#undef BC_ASSERT
}
struct Object_140C1BB60;
struct UNIT;
struct Object_140C1BB60
{
    int n00;                                // 0x00
    int _unk0x04;
    UNIT* p08;                              // 0x08
    void* _unk0x10[4];
};

static __forceinline void sub_00000001409F6540(void* a0, void* a1, int a2) { dbg_1409F6540::sub_00000001409F6540((dbg_1409F6540::Object_1409F65C0*)a0, (void*)a1, a2); }
static __forceinline int UnitIsDead(UNIT* a0) { return dbg_1409F67C0::UnitIsDead((dbg_1409F67C0::UNIT*)a0); }
int MONSTERMODE_StartNeutral(void*, void*);   // 0x000000014038AF60

// 0x000000014038C2C0
int sub_000000014038C2C0(void* pArg1, UNIT* pArg2, int nArg3)
{
    sub_00000001409F6540(pArg2, nullptr, -1);
    if (nArg3 != 0 && nArg3 != 12 && UnitIsDead(pArg2))
        return 1;
    Object_140C1BB60 tLocal1;
    memset(&tLocal1, 0, 48);
    tLocal1.p08 = pArg2;
    tLocal1.n00 = 1;
    MONSTERMODE_StartNeutral(pArg1, &tLocal1);
    return 0;
}
