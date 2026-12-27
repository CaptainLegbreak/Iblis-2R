// The Debug build's source for this function (Iblis-2R-Debug 0x140A411A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_140867EE0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT_CAPTURE(capture, expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

#define D2_CAPTURE(...) __VA_ARGS__

struct Object_140388510;
struct Object_140388510
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
    void* sub_0000000140867EE0(unsigned long long nArg2);
};

__forceinline void* Object_140388510::sub_0000000140867EE0(unsigned long long nArg2)
{
    BC_ASSERT_CAPTURE((&nArg2, this), nArg2 < this->n08, "n < m_size", "n", sub_0000000140334FE0, nArg2, this->n08);
    return (int*)this->p00 + (nArg2);
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT_CAPTURE
#undef BC_ASSERT
#undef D2_CAPTURE
}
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
namespace dbg_140340C30 {
static __forceinline int sub_0000000140340C30(int* pArg1)
{
    return *pArg1 < 0 ? -1 : 1;
}

}
namespace dbg_1403823D0 {
static __forceinline int sub_00000001403823D0(void* pArg1)
{
    return 1;
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140340C30(int* a0) { return dbg_140340C30::sub_0000000140340C30((int*)a0); }
static __forceinline int sub_00000001403823D0(void* a0) { return dbg_1403823D0::sub_00000001403823D0((void*)a0); }

static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14068C070 {
static __forceinline long long sub_000000014068C070(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_1409E5DA0 {
struct D2DataTablesStrc;
struct Object_1409E5DA0;
struct Object_1409E5DA0
{
    char _unk0x00[0x1348];
    unsigned char n1348;                    // 0x1348
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014068C070(void* a0) { return (void*)(unsigned long long)dbg_14068C070::sub_000000014068C070((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumItemTypes(unsigned char nArg1)
{
    return sub_0000000140382210(sub_000000014068C070(&((Object_1409E5DA0*)DATATBLS_GetDataTables(nArg1))->n1348));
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
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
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
    D2_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140A425A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2ItemsTxt;
struct Object_140A425A0;
struct Object_140A425A0
{
    char _unk0x00[0x12E];
    short n12E;                         // 0x12E
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }

static __forceinline int ITEMS_GetItemTypeFromItemId(unsigned char nArg1, int nArg2)
{
    Object_140A425A0* pLocal1 = (Object_140A425A0*)Call_sub_0000000140214DE0(nArg1, nArg2);
    if (!pLocal1)
    {
        D2_ASSERT(false);
        return -1;
    }
    return pLocal1->n12E;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2DataTablesStrc;
struct D2ItemsTxt;
struct UNIT;
struct D2DataTablesStrc
{
    char _unk0x00[0x1360];
    int n1360;                              // 0x1360
    char _unk0x1364[0x4];
    unsigned char n1368;                    // 0x1368
};
struct D2ItemsTxt
{
    char _unk0x00[0x130];
    short n130;                             // 0x130
};

extern unsigned int g_dwBitMasks[];   // 0x0000000141578EC0
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline void* sub_0000000140867EE0(void* a0, void* a1) { return (void*)((dbg_140867EE0::Object_140388510*)a0)->sub_0000000140867EE0((unsigned long long)(unsigned long long)a1); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }
static __forceinline int DataTablesGetNumItemTypes(unsigned char a0) { return dbg_1409E5DA0::DataTablesGetNumItemTypes((unsigned char)a0); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_0000000140A425A0(unsigned char a0, int a1) { return dbg_140A425A0::ITEMS_GetItemTypeFromItemId((unsigned char)a0, a1); }

// 0x000000014022CD00
int ITEMSIsA(UNIT* hItem, int nArg2)
{
    if (!hItem)
        return 0;
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumItemTypes(UnitGetGameVersion((UNIT const*)hItem)))
        return 0;
    int nLocal1 = UnitGetClassEx(hItem, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x1275);
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)hItem);
    int nLocal3 = sub_0000000140A425A0(nLocal2, nLocal1);
    if (nLocal3 == -1)
        return 0;
    D2DataTablesStrc* pLocal4 = (D2DataTablesStrc*)DATATBLS_GetDataTables(UnitGetGameVersion((UNIT const*)hItem));
    void* pLocal5 = &pLocal4->n1368;
    int* pLocal6 = (int*)sub_0000000140867EE0(pLocal5, (void*)(long long)(nLocal3 * pLocal4->n1360));
    if (pLocal6[nArg2 >> 5] & g_dwBitMasks[nArg2 & 0x1F])
        return 1;
    int nLocal7 = UnitGetClassEx(hItem, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x1283);
    unsigned char nLocal8 = UnitGetGameVersion((UNIT const*)hItem);
    D2ItemsTxt* pLocal9 = Call_sub_0000000140214DE0(nLocal8, nLocal7);
    if (!pLocal9)
        return 0;
    if (pLocal9->n130 <= 0 || pLocal9->n130 >= DataTablesGetNumItemTypes(UnitGetGameVersion((UNIT const*)hItem)))
        return 0;
    nLocal3 = pLocal9->n130;
    void* pLocal10 = &pLocal4->n1368;
    pLocal6 = (int*)sub_0000000140867EE0(pLocal10, (void*)(long long)(nLocal3 * pLocal4->n1360));
    return pLocal6[nArg2 >> 5] & g_dwBitMasks[nArg2 & 0x1F];
}
