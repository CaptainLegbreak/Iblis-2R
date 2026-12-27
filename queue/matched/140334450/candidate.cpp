// The Debug build's source for this function (Iblis-2R-Debug 0x140BE7DA0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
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
namespace dbg_1409D54B0 {
struct Object_1409D54B0;
struct Object_1409D54B0_1;
struct Object_1409D54B0
{
    short n00;                          // 0x00
};
struct Object_1409D54B0_1
{
    Object_1409D54B0* p00;              // 0x00
};

#define DebugTrace(...) ((void)0)

static __forceinline int sub_00000001409D54B0(void* pArg1, void* pArg2, int nArg3)
{
    if (!pArg1)
    {
        DebugTrace("Null skill passed to SkillsGetType() from FILE:%s  LINE:%d", pArg2, nArg3);
        return 0;
    }
    Object_1409D54B0_1* pLocal1 = (Object_1409D54B0_1*)pArg1;
    return pLocal1->p00->n00;
}
#undef DebugTrace
}
struct D2SkillsTxt;
struct Object_140BE7DA0;
struct UNIT;
struct Object_140BE7DA0
{
    char _unk0x00[0x106];
    unsigned char n106;                     // 0x106
};
struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char an24[1];                  // 0x24
};
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                         // 0x0C
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int StatsGetState(UNIT* a0, int a1) { return dbg_1409D1C80::StatsGetState_1409D1C80((void*)a0, a1); }
static __forceinline int sub_00000001409D54B0(void* a0, void* a1, int a2) { return dbg_1409D54B0::sub_00000001409D54B0((void*)a0, (void*)a1, a2); }
int sub_0000000140333C10(void*, void*, int, unsigned char);   // 0x0000000140333C10
int sub_0000000140333E30(void*, void*, int, void*, int);   // 0x0000000140333E30

// 0x0000000140334450
int sub_0000000140334450(Object_140BE7DA0* pArg1, UNIT* pArg2, int nArg3, void* pArg4, int nArg5)
{
    if (nArg5 != 0 && nArg3 != 1 && nArg3 != 5)
        return 1;
    unsigned char nLocal1 = 0;
    if (pArg4)
    {
        int nLocal2 = sub_00000001409D54B0(pArg4, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Player\\PlrModes.cpp", 324);
        D2SkillsTxt* pLocal3 = (D2SkillsTxt*)Call_sub_0000000140067390(pArg1->n106, nLocal2);
        if (!pLocal3)
            return 1;
        nLocal1 = pLocal3->an24[0] & g_dwBitMasks[4] ? true : false;
    }
    switch (pArg2->dwAnimMode)
    {
    case 0:
        if (nArg3 == 17)
            return 0;
        return 1;
    case 17:
        if (nArg5 != 0 && !StatsGetState(pArg2, 7))
            return 0;
        return 1;
    case 2:
    case 3:
    case 6:
        if (pArg4 && nLocal1)
            return 1;
        else
            return 0;
    case 1:
    case 5:
        return 0;
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
        return sub_0000000140333E30(pArg1, pArg2, nArg3, pArg4, nArg5);
    case 4:
    case 9:
    case 19:
        return sub_0000000140333C10(pArg1, pArg2, nArg3, nArg5 != 0 ? true : false);
    }
    return 1;
}
