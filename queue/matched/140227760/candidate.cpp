// The Debug build's source for this function (Iblis-2R-Debug 0x140A423C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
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
namespace dbg_14064A100 {
static __forceinline long long sub_000000014064A100(char* pThis)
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
namespace dbg_1406460D0 {
struct D2DataTablesStrc;
struct Object_1406460D0;
struct Object_1406460D0
{
    char _unk0x00[0x1300];
    unsigned char n1300;                    // 0x1300
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014064A100(void* a0) { return (void*)(unsigned long long)dbg_14064A100::sub_000000014064A100((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumItemUICategories(unsigned char nArg1)
{
    return sub_0000000140382210(sub_000000014064A100(&((Object_1406460D0*)DATATBLS_GetDataTables(nArg1))->n1300));
}

}
namespace dbg_140A5FE80 {
static __forceinline int sub_0000000140A5FE80(unsigned char nValue)
{
    return nValue;
}

}
#define BC_VERIFIED(expr, text) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
struct VerifySite
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};

struct D2ItemTypesTxt;
struct Object_140A423C0;
struct Object_140A423C0
{
    char _unk0x00[0x12E];
    short n12E;                             // 0x12E
    char _unk0x130[0x8C];
    bool b1BC;                              // 0x1BC
};
struct D2ItemTypesTxt
{
    char _unk0x00[0xE3];
    bool bE3;                               // 0xE3
};

static __forceinline int DataTablesGetNumItemUICategories(unsigned char a0) { return dbg_1406460D0::DataTablesGetNumItemUICategories((unsigned char)a0); }
struct ItemTypeRecord;
ItemTypeRecord* sub_0000000140226B90(unsigned char, int);   // 0x0000000140226B90
static __forceinline D2ItemTypesTxt* Call_sub_0000000140226B90(unsigned char a0, int a1) { return (D2ItemTypesTxt*)sub_0000000140226B90((unsigned char)a0, a1); }
static __forceinline unsigned char sub_0000000140A5FE80(unsigned char a0) { return (unsigned char)dbg_140A5FE80::sub_0000000140A5FE80((unsigned char)a0); }

// 0x0000000140227760
bool sub_0000000140227760(unsigned char nArg1, Object_140A423C0* ptItemStats)
{
    bool bLocal1 = false;
    if (!BC_VERIFIED(ptItemStats, "ptItemStats"))
        return bLocal1;
    if (ptItemStats->b1BC < DataTablesGetNumItemUICategories(nArg1) && ptItemStats->b1BC != sub_0000000140A5FE80(46))
        bLocal1 = ptItemStats->b1BC;
    else
    {
        D2ItemTypesTxt* pLocal2 = Call_sub_0000000140226B90(nArg1, ptItemStats->n12E);
        if (pLocal2 && pLocal2->bE3 < DataTablesGetNumItemUICategories(nArg1))
            bLocal1 = pLocal2->bE3;
    }
    return bLocal1;
}
