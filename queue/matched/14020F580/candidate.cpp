// The Debug build's source for this function (Iblis-2R-Debug 0x1409142A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
namespace dbg_1409147C0 {
struct Object_1409147C0;
struct Object_1409147C0
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
};

struct List;
void STATLIST_FreeStatList(unsigned char, List*);   // 0x000000014020D610
static __forceinline void Call_STATLIST_FreeStatList(unsigned char a0, void* a1) { STATLIST_FreeStatList((unsigned char)a0, (List*)a1); }

static __forceinline void sub_00000001409147C0(unsigned char nArg1, Object_1409147C0* pArg2)
{
    if (!pArg2)
    {
        return;
    }
    if (pArg2->n1C & 0x80000000)
    {
        return;
    }
    Call_STATLIST_FreeStatList(nArg1, pArg2);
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
namespace dbg_1409D2DB0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct UNIT;
struct Object_1409D2DB0;
struct Object_1409D2DB0
{
    char _unk0x00[0x2C8];
    long long a2C8[1];
};

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_00000001409D2DB0(void* pArg1, int nArg2)
{
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)))
    {
        return 0;
    }
    Object_1409D2DB0* pLocal1 = (Object_1409D2DB0*)DataTablesGetInstance((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet));
    if (UnitGetType((UNIT*)pArg1) == 1)
    {
        return ((int*)((void*)pLocal1->a2C8[15]))[nArg2 >> 5] & (int)g_dwBitMasks[nArg2 & 31];
    }
    else
    {
        return ((int*)((void*)pLocal1->a2C8[14]))[nArg2 >> 5] & (int)g_dwBitMasks[nArg2 & 31];
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct Object_1409142A0;
struct UNIT;
struct Object_1409142A0
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    char _unk0x0C[0x10];
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_1409142A0* p68;                  // 0x68
};
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x70];
    Object_1409142A0* p90;                  // 0x90
};

static __forceinline void sub_00000001409147C0(unsigned char a0, void* a1) { dbg_1409147C0::sub_00000001409147C0((unsigned char)a0, (dbg_1409147C0::Object_1409147C0*)a1); }
static __forceinline int sub_00000001409D2DB0(void* a0, int a1) { return dbg_1409D2DB0::sub_00000001409D2DB0((void*)a0, a1); }
static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

// 0x000000014020F580
void sub_000000014020F580(UNIT* hUnit)
{
    if (!hUnit)
        return;
    D2StatListExStrc* pLocal1 = UNITS_GetStatListEx(hUnit);
    if (!pLocal1)
        return;
    if (!(pLocal1->n1C & 0x80000000))
        return;
    unsigned char nLocal2 = (!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet);
    Object_1409142A0* pLocal3 = pLocal1->p90;
    while (pLocal3)
    {
        Object_1409142A0* pLocal4 = pLocal3->p68;
        if (pLocal3->n08 != 4 && !(pLocal3->n1C & 0x181) && !sub_00000001409D2DB0(hUnit, pLocal3->n20))
        {
            sub_00000001409147C0(nLocal2, pLocal3);
            pLocal4 = pLocal1->p90;
        }
        pLocal3 = pLocal4;
    }
}
