// The Debug build's source for this function (Iblis-2R-Debug 0x140407690) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdarg>
#include "D2Assert.h"
#define D2HALT_() ((void)0)
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_140511370 {
struct Object_140511FB0;
struct Object_140511370;
struct Object_140511370
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
    char _unk0x0C[0x10];
    int n1C;                            // 0x1C
    char _unk0x20[0x10];
    void* p30;                          // 0x30
};

extern Object_140511FB0* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
// iblis: differs the parameters the caller really passes, and types of this unit

static __forceinline int sub_0000000140511370(int nArg1)
{
    Object_140511370* pLocal1 = (Object_140511370*)g_0000000141DEAAD0;
    while (pLocal1)
    {
        if (pLocal1->n08 == nArg1)
        {
            return pLocal1->n1C;
        }
        pLocal1 = (Object_140511370*)pLocal1->p30;
    }
    return 0;
}

}
namespace dbg_14090D300 {
struct ROOM;
struct Room;

static __forceinline int DungeonTestRoomTown(Room* pArg1)
{
    if (!pArg1)
        return 0;
    // room -> room ex -> level -> id
    struct L { char a[0x1F8]; int nId; }; struct E { char a[0x90]; L* pLevel; }; struct R { char a[0x18]; E* pEx; };
    switch (((R*)pArg1)->pEx->pLevel->nId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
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
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F4750 {
static __forceinline void* sub_00000001409F3900(void* a0, void* a1) { return (void*)(unsigned long long)dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)(unsigned long long)a1); }

static __forceinline void* sub_00000001409F4750(void* pArg1)
{
    return sub_00000001409F3900(pArg1, (void*)4);
}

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
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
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
    BC_ASSERT(hUnit);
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
    BC_ASSERT(hUnit);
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
struct ROOM;
struct Room;
struct UNIT;

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
struct D2UnitStrc;
int sub_000000014006D0B0(D2UnitStrc*, D2UnitStrc*, int);   // 0x000000014006D0B0
static __forceinline int Call_sub_000000014006D0B0(void* a0, void* a1, int a2) { return (int)sub_000000014006D0B0((D2UnitStrc*)a0, (D2UnitStrc*)a1, a2); }
struct Unit;
int sub_000000014006E360(Unit*);   // 0x000000014006E360
static __forceinline int Call_sub_000000014006E360(UNIT* a0) { return (int)sub_000000014006E360((Unit*)a0); }
static __forceinline int sub_0000000140511370(int a0) { return dbg_140511370::sub_0000000140511370(a0); }
static __forceinline int DungeonTestRoomTown(Room* a0) { return dbg_14090D300::DungeonTestRoomTown((dbg_14090D300::Room*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_00000001409F4750(void* a0) { return (int)(unsigned long long)dbg_1409F4750::sub_00000001409F4750((void*)a0); }
static __forceinline int UnitIsDead(UNIT* a0) { return dbg_1409F67C0::UnitIsDead((dbg_1409F67C0::UNIT*)a0); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }

// 0x000000014008CB30
int sub_000000014008CB30(UNIT* pArg1, int nArg2, int nArg3)
{
    int nLocal1 = 0;
    if (pArg1 && UnitGetType(pArg1) == 1 && !UnitIsDead(pArg1))
    {
        nLocal1 = nArg3;
        int nLocal2 = nArg2;
        UNIT* pLocal3 = Call_sub_000000014006B290(sub_0000000140367E00());
        bool bLocal4 = sub_00000001409F4750(pArg1) && Call_sub_000000014006D0B0(pLocal3, pArg1, -1) && !DungeonTestRoomTown((Room*)Call_UNITS_GetRoom(pLocal3));
        int nLocal5 = sub_0000000140511370(UnitGetIdEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\ui.cpp", 347));
        if (!bLocal4 && nLocal5 > 0)
            nLocal2 = nLocal5 * nArg2 / 100;
        else
            nLocal2 = Call_sub_000000014006E360(pArg1) * nArg2 / 100;
        nLocal1 = (nLocal2 > nArg3 ? nLocal2 : nArg3) < nArg2 ? nLocal2 > nArg3 ? nLocal2 : nArg3 : nArg2;
    }
    return nLocal1;
}
