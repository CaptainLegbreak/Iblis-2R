// The Debug build's source for this function (Iblis-2R-Debug 0x143EF1870) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_1403811F0 {
static __forceinline int sub_00000001403811F0(int nValue)
{
    return nValue;
}

}
namespace dbg_140381860 {
static __forceinline int sub_00000001403811F0(int a0) { return dbg_1403811F0::sub_00000001403811F0(a0); }

static __forceinline int sub_0000000140381860(int* pArg1)
{
    int nLocal1 = *pArg1;
    return sub_00000001403811F0(nLocal1);
}

}
namespace dbg_140381400 {
static __forceinline int sub_0000000140381400(int nValue)
{
    return nValue;
}

}
namespace dbg_1403823A0 {
static __forceinline int sub_0000000140381400(int a0) { return dbg_140381400::sub_0000000140381400(a0); }

static __forceinline void sub_00000001403823A0(int* pArg1, int* pArg2)
{
    *pArg1 = sub_0000000140381400(*pArg2);
}

}
namespace dbg_1403837F0 {
struct Object_1403837F0;
struct Object_1403837F0
{
    int n00;                            // 0x00
};

static __forceinline void sub_00000001403823A0(int* a0, int* a1) { dbg_1403823A0::sub_00000001403823A0((int*)a0, (int*)a1); }

static __forceinline void* sub_00000001403837F0(Object_1403837F0* pArg1, void* pArg2)
{
    pArg1->n00 = 0;
    sub_00000001403823A0((int*)pArg1, (int*)pArg2);
    return pArg1;
}

}
namespace dbg_140481F60 {
struct Object_140481F60;
#pragma pack(push, 1)
struct Object_140481F60
{
    unsigned char n00;                  // 0x00
    int n01;                            // 0x01
    int n05;                            // 0x05
    int n09;                            // 0x09
    char _unk0x0D[0x3];
};
#pragma pack(pop)

void sub_0000000140120D50(void*, int);   // 0x0000000140120D50
static __forceinline void Call_sub_0000000140120D50(unsigned char* a0, int a1) { sub_0000000140120D50((void*)a0, a1); }

static __forceinline void MSG_SendDwords3(unsigned char nArg1, int nArg2, int nArg3, int nArg4)
{
    Object_140481F60 tLocal1;
    tLocal1.n00 = nArg1;
    tLocal1.n01 = nArg2;
    tLocal1.n05 = nArg3;
    tLocal1.n09 = nArg4;
    Call_sub_0000000140120D50((unsigned char*)(&tLocal1), 13);
}

}
namespace dbg_14074C0B0 {
struct Object_14074C0B0;
struct Object_14074C0B0
{
    char _unk0x00[0xA88];
    bool bB88;                              // 0xB88
};

static __forceinline bool sub_000000014074C0B0(Object_14074C0B0* pArg1)
{
    return pArg1->bB88;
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
enum class Byte : unsigned char {};
struct Object_14074C0B0;
struct Object_143EF1870;
struct UNIT;
struct Object_143EF1870
{
    char _unk0x00[0x558];
    unsigned char n558;                     // 0x558
    char _unk0x559[0x2F];
    Object_14074C0B0* p588;                 // 0x588
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
static __forceinline int sub_0000000140381860(int* a0) { return dbg_140381860::sub_0000000140381860((int*)a0); }
static __forceinline void* sub_00000001403837F0(void* a0, void* a1) { return (void*)dbg_1403837F0::sub_00000001403837F0((dbg_1403837F0::Object_1403837F0*)a0, (void*)a1); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline void sub_0000000140481F60(unsigned char a0, int a1, int a2, int a3) { dbg_140481F60::MSG_SendDwords3((unsigned char)a0, a1, a2, a3); }
static __forceinline bool sub_000000014074C0B0(Object_14074C0B0* a0) { return dbg_14074C0B0::sub_000000014074C0B0((dbg_14074C0B0::Object_14074C0B0*)a0); }
static __forceinline int StatsGetState(UNIT* a0, int a1) { return dbg_1409D1C80::StatsGetState_1409D1C80((void*)a0, a1); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140C4BF10
void sub_0000000140C4BF10(Object_143EF1870* pArg1)
{
    bool bLocal1 = sub_000000014074C0B0(pArg1->p588);
    switch (Byte(pArg1->n558))
    {
    case Byte(1):
        if (bLocal1 != (StatsGetState(Call_sub_000000014006B290(sub_0000000140367E00()), 218) ? true : false))
        {
            int nLocal2 = 101;
            int nLocal3;
            sub_0000000140481F60(sub_0000000140381860((int*)sub_00000001403837F0(&nLocal3, &nLocal2)), 218, bLocal1, 0);
        }
        break;
    case Byte(0):
        if (bLocal1 != (StatsGetState(Call_sub_000000014006B290(sub_0000000140367E00()), 219) ? true : false))
        {
            int nLocal4 = 101;
            int nLocal5;
            sub_0000000140481F60(sub_0000000140381860((int*)sub_00000001403837F0(&nLocal5, &nLocal4)), 219, bLocal1, 0);
        }
        break;
    case Byte(2):
        if (bLocal1 != (StatsGetState(Call_sub_000000014006B290(sub_0000000140367E00()), 220) ? true : false))
        {
            int nLocal6;
            if (bLocal1)
                nLocal6 = 1;
            else
                nLocal6 = 0;
            int nLocal7 = 101;
            int nLocal8;
            sub_0000000140481F60(sub_0000000140381860((int*)sub_00000001403837F0(&nLocal8, &nLocal7)), 220, bLocal1, nLocal6);
        }
        break;
    default:
        LogRelease((char const*)"\"Chronicle\"", 3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\ChronicleRewardsPanelEntry.cpp", 116, (char const*)"Attempted to activate a reward of value %d", pArg1->n558);
    }
}
