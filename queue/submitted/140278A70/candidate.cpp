// The Debug build's source for this function (Iblis-2R-Debug 0x140A26EA0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "D2Assert.h"
namespace dbg_140A272F0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
int sub_00000001414E6E40(char const*, char const*);   // 0x00000001414E6E40
static __forceinline int Call_sub_00000001414E6E40(void* a0, void* a1) { return (int)sub_00000001414E6E40((char const*)a0, (char const*)a1); }

static __forceinline int sub_0000000140A272F0(void* pArg1, int* pArg2)
{
    *pArg2 = 1;
    if (!Call_sub_00000001414E6E40(pArg1, (void*)"player"))
        return 0;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"monster"))
        return 1;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"object"))
        return 2;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"missile"))
        return 3;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"item"))
        return 4;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"roomtile"))
        return 5;
    BC_ASSERT_ARGS(0, "false", "\"Unknown unit type while parsing param string.\"", sub_0000000140A287E0, "Unknown unit type while parsing param string.", pArg1);
    return -1;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140A27650 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
int sub_00000001414E6E40(char const*, char const*);   // 0x00000001414E6E40
static __forceinline int Call_sub_00000001414E6E40(void* a0, void* a1) { return (int)sub_00000001414E6E40((char const*)a0, (char const*)a1); }

static __forceinline int sub_0000000140A27650(void* pArg1, int* pArg2)
{
    *pArg2 = 1;
    if (!Call_sub_00000001414E6E40(pArg1, (void*)"unique"))
        return 8;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"champion"))
        return 4;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"super"))
        return 2;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"minion"))
        return 16;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"herald"))
        return 512;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"heraldminion"))
        return 0x400;
    BC_ASSERT_ARGS(0, "false", "\"Unknown monster elite type while parsing param string.\"", sub_0000000140A28D60, "Unknown monster elite type while parsing param string.", pArg1);
    return -1;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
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
namespace dbg_140A27760 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x1340];
    void* hItemTypesIdx;                    // 0x1340
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void sub_0000000140A27130(void* a0, void* a1) { dbg_140A27130::sub_0000000140A27130((char*)a0, (char*)a1); }

struct Table_140761FF0;
int sub_0000000140761FF0(Table_140761FF0 const*, unsigned int);   // 0x0000000140761FF0
static __forceinline int Call_sub_0000000140761FF0(void* a0, unsigned int a1, int a2) { return (int)sub_0000000140761FF0((Table_140761FF0 const*)a0, (unsigned int)a1); }

static __forceinline int sub_0000000140A27760(unsigned char nArg1, void* pArg2, int* pArg3)
{
    *pArg3 = 1;
    D2DataTablesStrc* dataTable = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT(dataTable->hItemTypesIdx);
    if (dataTable->hItemTypesIdx && strlen((const char*)pArg2) <= 4)
    {
        int nLocal1;
        sub_0000000140A27130(pArg2, &nLocal1);
        int nLocal2 = Call_sub_0000000140761FF0(dataTable->hItemTypesIdx, nLocal1, 0);
        if (nLocal2 >= 0)
            return nLocal2;
    }
    BC_ASSERT_ARGS(0, "false", "\"Unknown item type while parsing param string.\"", sub_0000000140A287E0, "Unknown item type while parsing param string.", pArg2);
    return -1;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140A27850 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
int sub_00000001414E6E40(char const*, char const*);   // 0x00000001414E6E40
static __forceinline int Call_sub_00000001414E6E40(void* a0, void* a1) { return (int)sub_00000001414E6E40((char const*)a0, (char const*)a1); }

static __forceinline int sub_0000000140A27850(void* pArg1, int* pArg2)
{
    *pArg2 = 1;
    if (!Call_sub_00000001414E6E40(pArg1, (void*)"unique"))
        return 7;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"set"))
        return 5;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"rare"))
        return 6;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"magic"))
        return 4;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"crafted"))
        return 8;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"lowquality"))
        return 1;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"normal"))
        return 2;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"hiquality"))
        return 3;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"tempered"))
        return 9;
    BC_ASSERT_ARGS(0, "false", "\"Unknown item mod type while parsing param string.\"", sub_0000000140A28AA0, "Unknown item mod type while parsing param string.", pArg1);
    return -1;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140A279D0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
int sub_00000001414E6E40(char const*, char const*);   // 0x00000001414E6E40
static __forceinline int Call_sub_00000001414E6E40(void* a0, void* a1) { return (int)sub_00000001414E6E40((char const*)a0, (char const*)a1); }

static __forceinline int sub_0000000140A279D0(void* pArg1, int* pArg2)
{
    *pArg2 = 1;
    if (!Call_sub_00000001414E6E40(pArg1, (void*)"normal"))
        return 0;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"nightmare"))
        return 1;
    else if (!Call_sub_00000001414E6E40(pArg1, (void*)"hell"))
        return 2;
    BC_ASSERT_ARGS(0, "false", "\"Unknown difficulty level while parsing param string.\"", sub_0000000140A28C00, "Unknown difficulty level while parsing param string.", pArg1);
    return -1;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140A272F0(void* a0, void* a1) { return dbg_140A272F0::sub_0000000140A272F0((void*)a0, (int*)a1); }
int sub_00000001402788A0(unsigned char, void*, int*);   // 0x00000001402788A0
static __forceinline int Call_sub_00000001402788A0(unsigned char a0, void* a1, void* a2) { return (int)sub_00000001402788A0((unsigned char)a0, (void*)a1, (int*)a2); }
static __forceinline int sub_0000000140A27650(void* a0, void* a1) { return dbg_140A27650::sub_0000000140A27650((void*)a0, (int*)a1); }
static __forceinline int sub_0000000140A27760(unsigned char a0, void* a1, void* a2) { return dbg_140A27760::sub_0000000140A27760((unsigned char)a0, (void*)a1, (int*)a2); }
static __forceinline int sub_0000000140A27850(void* a0, void* a1) { return dbg_140A27850::sub_0000000140A27850((void*)a0, (int*)a1); }
static __forceinline int sub_0000000140A279D0(void* a0, void* a1) { return dbg_140A279D0::sub_0000000140A279D0((void*)a0, (int*)a1); }

// 0x0000000140278A70
int sub_0000000140278A70(unsigned char nArg1, int nArg2, void* pArg3, void* pArg4)
{
    switch (nArg2)
    {
    case 2:
    case 7:
        BC_ASSERT_ARGS(0, "false", "\"Trying to parse a parameter from a condition that doesn't support parameters.\"", sub_0000000140A291D0, "Trying to parse a parameter from a condition that doesn't support parameters.", nArg2, pArg3);
        return -1;
    case 0:
        return sub_0000000140A272F0(pArg3, pArg4);
    case 1:
        return Call_sub_00000001402788A0(nArg1, pArg3, pArg4);
    case 3:
        return sub_0000000140A27650(pArg3, pArg4);
    case 4:
        return sub_0000000140A27760(nArg1, pArg3, pArg4);
    case 5:
        return sub_0000000140A27850(pArg3, pArg4);
    case 6:
        return sub_0000000140A279D0(pArg3, pArg4);
    }
    BC_ASSERT_ARGS(0, "false", "\"Unknown condition detected while parsing param string.\"", sub_0000000140A28EE0, "Unknown condition detected while parsing param string.", nArg2, pArg3);
    return -1;
}
