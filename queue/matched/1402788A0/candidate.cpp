// The Debug build's source for this function (Iblis-2R-Debug 0x140A27400) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_140388CA0 {
static __forceinline int sub_0000000140388CA0(unsigned char nValue)
{
    return nValue;
}

}
namespace dbg_140949B90 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

struct Element_140949B90
{
    char aData[0x10];
};
struct Array_140949B90
{
    Element_140949B90 m_data[4];
    Element_140949B90& operator[](unsigned long long n);
};

__forceinline Element_140949B90& Array_140949B90::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 4, "n < N", "n", sub_0000000140334FE0, n, 4);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140959A50 {
static __forceinline long long sub_0000000140959A50(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
static __forceinline unsigned char sub_0000000140388CA0(unsigned char a0) { return (unsigned char)dbg_140388CA0::sub_0000000140388CA0((unsigned char)a0); }
static __forceinline void* sub_0000000140949B90(void* a0, void* a1) { return (void*)&((dbg_140949B90::Array_140949B90*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140959A50(void* a0) { return (void*)(unsigned long long)dbg_140959A50::sub_0000000140959A50((char*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    sub_0000000140388CA0(nArg1) >= sub_0000000140388CA0(1) && sub_0000000140388CA0(nArg1) <= sub_0000000140388CA0(3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return (D2DataTablesStrc const*)sub_0000000140959A50(sub_0000000140949B90(g_aDataTables, (void*)(unsigned long long)(unsigned int)sub_0000000140388CA0(nArg1)));
}
#undef _wassert
}
namespace dbg_14095E120 {
struct D2DataTablesStrc;
struct Object_14095E120;
struct Object_14095E120
{
    char _unk0x00[0x220];
    void* p220;                             // 0x220
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
struct Table_140761FF0;
int sub_0000000140761FF0(Table_140761FF0 const*, unsigned int);   // 0x0000000140761FF0
static __forceinline int Call_sub_0000000140761FF0(void* a0, unsigned int a1, int a2) { return (int)sub_0000000140761FF0((Table_140761FF0 const*)a0, (unsigned int)a1); }

static __forceinline int sub_000000014095E120(unsigned char nArg1, int nArg2)
{
    return sub_0000000140761FF0((Table_140761FF0 const*)((Object_14095E120*)DATATBLS_GetDataTables(nArg1))->p220, nArg2);
}

}
namespace dbg_140A27130 {
static __forceinline void sub_0000000140A27130(char* pArg1, char* pArg2)
{
    char* pLocal1 = pArg2;
    if (!pArg1[0])
    {
        pLocal1[0] = 32;
        pLocal1[1] = 32;
        pLocal1[2] = 32;
        pLocal1[3] = 32;
        return;
    }
    pLocal1[0] = pArg1[0];
    if (!pArg1[1])
    {
        pLocal1[1] = 32;
        pLocal1[2] = 32;
        pLocal1[3] = 32;
        return;
    }
    pLocal1[1] = pArg1[1];
    if (!pArg1[2])
    {
        pLocal1[2] = 32;
        pLocal1[3] = 32;
        return;
    }
    pLocal1[2] = pArg1[2];
    if (!pArg1[3])
    {
        pLocal1[3] = 32;
        return;
    }
    pLocal1[3] = pArg1[3];
}

}
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct Object_1419D8BC0;
struct D2DataTablesStrc
{
    char _unk0x00[0x18];
    Object_1419D8BC0* hPlayerClassCodeIdx;  // 0x18
    char _unk0x20[0x200];
    void* hItemIdx;                         // 0x220
    char _unk0x228[0xD48];
    void* hMonsterStatsIdx;                 // 0xF70
    char _unk0xF78[0x1C0];
    void* hMissileStatsIdx;                 // 0x1138
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int sub_000000014095E120(unsigned char a0, int a1) { return dbg_14095E120::sub_000000014095E120((unsigned char)a0, a1); }
static __forceinline void sub_0000000140A27130(void* a0, void* a1) { dbg_140A27130::sub_0000000140A27130((char*)a0, (char*)a1); }
struct Table_140761FF0;
int sub_0000000140761FF0(Table_140761FF0 const*, unsigned int);   // 0x0000000140761FF0
static __forceinline int Call_sub_0000000140761FF0(Object_1419D8BC0* a0, unsigned int a1, int a2) { return (int)sub_0000000140761FF0((Table_140761FF0 const*)a0, (unsigned int)a1); }
int sub_00000001407622C0(void*, char const*);   // 0x00000001407622C0
static __forceinline int Call_sub_00000001407622C0(void* a0, void* a1, int a2) { return (int)sub_00000001407622C0((void*)a0, (char const*)a1); }

// 0x00000001402788A0
int sub_00000001402788A0(unsigned char nArg1, void* pArg2, int* pArg3)
{
    *pArg3 = 1;
    D2DataTablesStrc* dataTable = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT(dataTable->hPlayerClassCodeIdx);
    BC_ASSERT(dataTable->hMonsterStatsIdx);
    BC_ASSERT(dataTable->hMissileStatsIdx);
    BC_ASSERT(dataTable->hItemIdx);
    if (dataTable->hPlayerClassCodeIdx && strlen((const char*)pArg2) <= 4)
    {
        int nLocal1;
        sub_0000000140A27130(pArg2, &nLocal1);
        int nLocal2 = Call_sub_0000000140761FF0(dataTable->hPlayerClassCodeIdx, nLocal1, 0);
        if (nLocal2 >= 0)
            return nLocal2;
    }
    if (dataTable->hMonsterStatsIdx)
    {
        int nLocal3 = Call_sub_00000001407622C0(dataTable->hMonsterStatsIdx, pArg2, 0);
        if (nLocal3 >= 0)
            return nLocal3;
    }
    if (dataTable->hMissileStatsIdx)
    {
        int nLocal4 = Call_sub_00000001407622C0(dataTable->hMissileStatsIdx, pArg2, 0);
        if (nLocal4 >= 0)
            return nLocal4;
    }
    if (dataTable->hItemIdx && strlen((const char*)pArg2) <= 4)
    {
        int nLocal5;
        sub_0000000140A27130(pArg2, &nLocal5);
        int nLocal6 = sub_000000014095E120(nArg1, nLocal5);
        if (nLocal6 >= 0)
            return nLocal6;
    }
    BC_ASSERT_ARGS(0, "false", "\"Unknown unit class while parsing param string.\"", sub_0000000140A28940, "Unknown unit class while parsing param string.", pArg2);
    return -1;
}
