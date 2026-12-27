// The Debug build's source for this function (Iblis-2R-Debug 0x140CC9E70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long lSeed = 0x6AC690C5ull * pArg1->n00 + pArg1->n04;
    pArg1->n04 = (unsigned int)(lSeed >> 32);
    pArg1->n00 = (unsigned int)lSeed;
    return pArg1->n00;
}

}
namespace dbg_140491090 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_0000000140491090(D2SeedStrc* pArg1, int nArg2)
{
    if (nArg2 <= 0)
        return 0;
    if (!(nArg2 & nArg2 - 1))
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
    return SEED_RollRandomNumber(pArg1) % nArg2;
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1405780A0 {
static __forceinline long long sub_00000001405780A0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_140573F50 {
struct D2DataTablesStrc;
struct Object_140573F50;
struct Object_140573F50
{
    char _unk0x00[0x290];
    unsigned char n290;                     // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumStates(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001405780A0(&((Object_140573F50*)DATATBLS_GetDataTables(nArg1))->n290));
}

}
namespace dbg_1409F4E40 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;

struct UNIT
{
    unsigned char pad0[0x88];
    D2StatListExStrc* pStatListEx;
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pStatListEx;
}
#undef BC_ASSERT
}
namespace dbg_140913CA0 {
#define BC_ASSERT(...) ((void)0)
struct TStats { char unk0x000[0x1C]; unsigned int dwFlags; char unk0x020[0xAF0 - 0x20]; unsigned int aBits[1]; };
struct Unit;
typedef Unit* UnitHandle;
static __forceinline TStats* UnitGetStats(UnitHandle a0) { return (TStats*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
#define STATS_UNITSTATS_FLAG 31
#define MAX_STATES 511
static __forceinline unsigned int StatsGetState(UnitHandle hUnit, int nState)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    TStats* ptStats = UnitGetStats(hUnit);
    if (!ptStats)
        return 0;
    BC_ASSERT(((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG))));
    if (!(((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))
        return 0;
    BC_ASSERT(nState >= 0 && nState < MAX_STATES);
    if (nState < 0 || nState >= MAX_STATES)
        return 0;
    return ptStats->aBits[nState >> 5] & g_dwBitMasks[nState & 31];
}
#undef BC_ASSERT
#undef STATS_UNITSTATS_FLAG
#undef MAX_STATES
}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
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
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409D1C80 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Unit;

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline unsigned int StatsGetState(Unit* a0, int a1) { return (unsigned int)dbg_140913CA0::StatsGetState((dbg_140913CA0::UnitHandle)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int StatsGetState_1409D1C80(void* pArg1, int nArg2)
{
    switch (UnitGetType((UNIT*)pArg1))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)), "nShift >= 0 && nShift < DataTablesGetNumStates((!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet))");
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)))
    {
        return 0;
    }
    return StatsGetState((Unit*)pArg1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409E9DD0 {
struct D2DynamicPathStrc
{
    char _unk0x00[0xBF];
    unsigned char nBF;                      // 0xBF
};

static __forceinline void sub_00000001409E9DD0(D2DynamicPathStrc* pArg1, bool bArg2)
{
    D2DynamicPathStrc* pLocal1 = pArg1;
    if (!pLocal1)
        return;
    if (bArg2 > 0 && bArg2 < 20)
    {
        pLocal1->nBF = (unsigned char)(bArg2 - 1);
        return;
    }
    pLocal1->nBF = 0;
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
namespace dbg_1409F4D40 {
#define BC_ASSERT(...) ((void)0)
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct UNIT { unsigned char pad0000[0x28]; D2SeedStrc pSeed; };
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return &hUnit->pSeed;
}
#undef BC_ASSERT
}
namespace dbg_140B95BA0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiControlStrc;
struct Object_140B95BA0;
struct UNIT;
struct Object_140B95BA0
{
    char _unk0x00[0x30];
    void* p30;                              // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140B95BA0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->pMonsterData->p30, "ptUnit->uTypeData.ptMonsterInfo->tUser.tServer.hAi");
    return (D2AiControlStrc*)pLocal1->pMonsterData->p30;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C9B810 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C9B810;
struct Object_140C9B810
{
    char _unk0x00[0x148];
    void* p148;                         // 0x148
};

static __forceinline void* UnitGetEventList(void* hUnit)
{
    if (!hUnit)
    {
        return 0;
    }
    Object_140C9B810* pLocal1 = (Object_140C9B810*)hUnit;
    return pLocal1->p148;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C94A50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2EventTimerStrc;
struct D2GameStrc;
struct UNIT;
struct D2EventTimerStrc
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    UNIT* pUnit;                            // 0x08
    char _unk0x10[0x8];
    int an18[1];                            // 0x18
    char _unk0x1C[0x1C];
    D2EventTimerStrc* pNext;                // 0x38
};

struct Game;
struct UnitEvent;
void sub_00000001402EB5B0(Game*, UnitEvent*);   // 0x00000001402EB5B0
static __forceinline void Call_sub_00000001402EB5B0(D2GameStrc* a0, D2EventTimerStrc* a1) { sub_00000001402EB5B0((Game*)a0, (UnitEvent*)a1); }
static __forceinline void* UnitGetEventList(void* a0) { return (void*)dbg_140C9B810::UnitGetEventList((void*)a0); }

static __forceinline void EVENT_DeleteEvent(D2GameStrc* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    BC_ASSERT(nArg3 != 14);
    D2EventTimerStrc* pLocal1 = (D2EventTimerStrc*)UnitGetEventList(pArg2);
    while (pLocal1)
    {
        D2EventTimerStrc* pLocal2 = pLocal1->pNext;
        BC_ASSERT_TEXT(pLocal1->pUnit == pArg2, "ptEvent->hUnit == hUnit");
        if (pLocal1->n00 == nArg3 && (nArg4 == 0 || pLocal1->an18[0] == nArg4))
            Call_sub_00000001402EB5B0(pArg1, pLocal1);
        pLocal1 = pLocal2;
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C1DED0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiParamStrc;
struct Object_140C1DED0;
struct UNIT;
struct Object_140C1DED0
{
    char _unk0x00[0x38];
    void* p38;                              // 0x38
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140C1DED0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiParamStrc* MONSTER_GetAiParam(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    return (D2AiParamStrc*)pLocal1->pMonsterData->p38;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C174A0 {
struct D2AiParamStrc;
struct UNIT;
struct Object_140C174A0;
struct Object_140C174A0
{
    char _unk0x00[0x20];
    int n20;                            // 0x20
    int n24;                            // 0x24
    unsigned char n28;                  // 0x28
};

static __forceinline D2AiParamStrc* MONSTER_GetAiParam(UNIT* a0) { return (D2AiParamStrc*)dbg_140C1DED0::MONSTER_GetAiParam((dbg_140C1DED0::UNIT*)a0); }

static __forceinline void sub_0000000140C174A0(void* pArg1)
{
    void* pLocal1 = MONSTER_GetAiParam((UNIT*)pArg1);
    Object_140C174A0* pLocal2 = (Object_140C174A0*)pLocal1;
    pLocal2->n20 = 0;
    pLocal2->n24 = 0;
    pLocal2->n28 = 0;
}

}
namespace dbg_140CC9B60 {
struct UNIT;

static __forceinline UNIT* sub_0000000140C174A0(UNIT* a0) { dbg_140C174A0::sub_0000000140C174A0((void*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140CC9B60(UNIT* pUnit)
{
    return sub_0000000140C174A0(pUnit);
}

}
namespace dbg_140E905A0 {
struct Object_140E905A0;
struct Object_140E905A0
{
    char _unk0x00[0x38];
    unsigned short n38;                     // 0x38
};

static __forceinline void sub_0000000140E905A0(Object_140E905A0* pArg1, unsigned short nArg2, int nArg3)
{
    if (nArg3 != 0)
    {
        pArg1->n38 |= nArg2;
        return;
    }
    pArg1->n38 &= nArg2 ^ 0xFFFF;
}

}
#define BC_ASSERT(...) ((void)0)
enum
{
    AIMOVE_EVENTDELETE = 4,
};
struct D2AiControlStrc;
struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2MonsterModeEvent;
struct D2SeedStrc;
struct UNIT;
struct D2MonsterModeEvent
{
    void* _unk0x00[2];
    void* pOwner;                           // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* _unk0x20[2];
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline int StatsGetState(UNIT* a0, int a1) { return dbg_1409D1C80::StatsGetState_1409D1C80((void*)a0, a1); }
static __forceinline void sub_00000001409E9DD0(D2DynamicPathStrc* a0, bool a1) { dbg_1409E9DD0::sub_00000001409E9DD0((dbg_1409E9DD0::D2DynamicPathStrc*)a0, a1); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }
struct D2UnitStrc;
struct ModeChange;
void sub_000000014038CB80(D2UnitStrc*, int, ModeChange*);   // 0x000000014038CB80
static __forceinline void Call_sub_000000014038CB80(UNIT* a0, int a1, D2MonsterModeEvent* a2) { sub_000000014038CB80((D2UnitStrc*)a0, a1, (ModeChange*)a2); }
int D2GAME_ModeChange(D2GameStrc*, D2MonsterModeEvent*, int);   // 0x000000014038C4A0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void EVENT_DeleteEvent(D2GameStrc* a0, UNIT* a1, int a2, int a3) { dbg_140C94A50::EVENT_DeleteEvent((dbg_140C94A50::D2GameStrc*)a0, (dbg_140C94A50::UNIT*)a1, a2, a3); }
struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_WalkCloseToUnit(D2GameStrc*, D2UnitStrc*, unsigned char);   // 0x00000001403D5110
static __forceinline int Call_AITACTICS_WalkCloseToUnit(D2GameStrc* a0, UNIT* a1, unsigned char a2) { return (int)AITACTICS_WalkCloseToUnit((D2GameStrc*)a0, (D2UnitStrc*)a1, (unsigned char)a2); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
static __forceinline void sub_0000000140CC9B60(void* a0) { dbg_140CC9B60::sub_0000000140CC9B60((dbg_140CC9B60::UNIT*)a0); }
static __forceinline void sub_0000000140E905A0(void* a0, unsigned short a1, int a2) { dbg_140E905A0::sub_0000000140E905A0((dbg_140E905A0::Object_140E905A0*)a0, (unsigned short)a1, a2); }

// 0x00000001403D4A30
int AITACTICS_MoveToTarget(D2GameStrc* ptGame, UNIT* hUnit, void* pArg3, int nArg4, int nArg5, int nArg6, unsigned char nArg7, unsigned short fFlags)
{
    BC_ASSERT(ptGame && hUnit);
    if (nArg4 == 15 && StatsGetState(hUnit, 60))
    {
        sub_0000000140CC9B60(hUnit);
        nArg4 = 2;
    }
    sub_00000001409E9DD0(sub_00000001409F41F0(hUnit), *(bool*)&nArg7);
    D2MonsterModeEvent tLocal1;
    Call_sub_000000014038CB80(hUnit, nArg4, &tLocal1);
    if (pArg3)
        tLocal1.pOwner = pArg3;
    else
    {
        tLocal1.nX = nArg5;
        tLocal1.nY = nArg6;
    }
    int nLocal2 = D2GAME_ModeChange(ptGame, &tLocal1, 1);
    if (nLocal2 == 0)
    {
        if (fFlags & 4)
            EVENT_DeleteEvent(ptGame, hUnit, 2, 0);
        if (fFlags & 1)
        {
            D2AiControlStrc* pLocal3 = CMNACCESS_GetMonsterUnk30(hUnit);
            if (pLocal3)
                sub_0000000140E905A0(pLocal3, 64, 1);
        }
        if (fFlags & 2)
        {
            BC_ASSERT(fFlags & AIMOVE_EVENTDELETE);
            nLocal2 = 1;
            if (sub_0000000140491090(UNITS_GetSeed(hUnit), 100) < 70)
                Call_AITACTICS_WalkCloseToUnit(ptGame, hUnit, 4);
            else
                Call_sub_00000001403D47E0(ptGame, hUnit, 10);
        }
    }
    return nLocal2;
}
