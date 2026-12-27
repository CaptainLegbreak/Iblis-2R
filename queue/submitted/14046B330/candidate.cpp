// The Debug build's source for this function (Iblis-2R-Debug 0x140EE3180) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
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
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140CC97A0 {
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

static __forceinline void sub_0000000140CC97A0(D2GameStrc* pGame, UNIT* pUnit, int nMode, int nX, int nY)
{
    D2MonsterModeEvent tEvent;
    Call_sub_000000014038CB80(pUnit, nMode, &tEvent);
    tEvent.nX = nX;
    tEvent.nY = nY;
    Call_D2GAME_ModeChange(pGame, &tEvent, 1);
}

}
typedef int (*Fn_140EE3180)(void*, void*);
typedef void (*Fn_140EE3180_1)(void*, void*);
struct D2GameStrc;
struct Object_140EE3180;
struct UNIT;
struct Object_140EE3180
{
    char _unk0x00[0x14];
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct Unit;
void STATLIST_SetUnitStat(Unit*, int, int, unsigned short);   // 0x000000014020E5D0
static __forceinline void Call_STATLIST_SetUnitStat(UNIT* a0, int a1, int a2, unsigned short a3) { STATLIST_SetUnitStat((Unit*)a0, a1, a2, (unsigned short)a3); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct AiCommand;
struct D2GameStrc;
struct D2UnitStrc;
AiCommand* sub_00000001402EF0E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001402EF0E0
static __forceinline void* Call_sub_00000001402EF0E0(void* a0, void* a1, int a2, int a3) { return (void*)sub_00000001402EF0E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
static __forceinline void sub_0000000140CC97A0(D2GameStrc* a0, UNIT* a1, int a2, int a3, int a4) { dbg_140CC97A0::sub_0000000140CC97A0((dbg_140CC97A0::D2GameStrc*)a0, (dbg_140CC97A0::UNIT*)a1, a2, a3, a4); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
void sub_0000000140340590(D2GameStrc*, UNIT*);   // 0x0000000140340590
// iblis: differs the debug build's source gives it this prototype
int sub_0000000140340530(void*, void*);   // 0x0000000140340530
// iblis: differs the debug build's source gives it this prototype
void ACT1Q4_SpawnCainPortalOutsideTown(void*, void*);   // 0x00000001403D0480
int sub_00000001403D0410(void*, void*);   // 0x00000001403D0410
// iblis: differs the debug build's source gives it this prototype

// 0x000000014046B330
int sub_000000014046B330(D2GameStrc* pArg1, UNIT* pArg2, void* pArg3)
{
    int nLocal1 = 0;
    Object_140EE3180* pLocal2 = (Object_140EE3180*)Call_sub_00000001402EF0E0(pArg1, pArg2, 3, 0);
    if (pLocal2 && pLocal2->n14 == 0 && pLocal2->n18 == 0)
    {
        pLocal2->n14 = UnitGetGameX(pArg2) + 3;
        pLocal2->n18 = UnitGetGameY(pArg2) + 3;
        Fn_140EE3180 pLocal3 = (Fn_140EE3180)(void*)sub_00000001403D0410;
        Fn_140EE3180_1 pLocal4 = (Fn_140EE3180_1)(void*)ACT1Q4_SpawnCainPortalOutsideTown;
        if (UnitGetClassEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Ai\\AiThink3.cpp", 0x148D) == 527)
        {
            pLocal3 = (Fn_140EE3180)(void*)sub_0000000140340530;
            pLocal4 = (Fn_140EE3180_1)(void*)sub_0000000140340590;
        }
        if (!pLocal3(pArg1, pArg2))
        {
            pLocal4(pArg1, pArg2);
            Call_STATLIST_SetUnitStat(pArg2, 6, 0, 0);
            int nLocal5 = UnitGetGameY(pArg2);
            int nLocal6 = UnitGetGameX(pArg2);
            sub_0000000140CC97A0(pArg1, pArg2, 12, nLocal6, nLocal5);
        }
        pLocal2->n1C = 1;
        pLocal2->n20 = 0;
        Call_sub_00000001403D47E0(pArg1, pArg2, 1);
        nLocal1 = 1;
    }
    return nLocal1;
}
