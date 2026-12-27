#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1400670E0
{

typedef unsigned char uint8_t;

struct Record_1400670E0
{
    char aData[0x1FC];
};

struct D2DataTablesStrc
{
    char unk0x00[0xF58];
    Record_1400670E0* pRecords_1368;                    // 0xF90
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400670E0
static __declspec(noinline) Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1368)
            return &pDataTables->pRecords_1368[nId];
    }
    return nullptr;
}

template<class A0, class A1> __forceinline Record_1400670E0* Call(A0&& a0, A1&& a1)
{
    return sub_00000001400670E0((uint8_t)a0, (int)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140067150
{

typedef unsigned char uint8_t;

struct Record_140067150
{
    char unk0x00[0x4C];
    short nLinkId;                          // 0x4C
    char unk0x4E[0x1FC - 0x4E];
};

struct MonsterStats
{
    char aData[0x128];
};

struct D2DataTablesStrc
{
    char unk0x000[0xF58];
    Record_140067150* pRecords_F90;         // 0xF90
    unsigned long long nRecords_F98;        // 0xF98
    char unk0xFA0[0xFD0 - 0xFA0];
    MonsterStats* pLinked_FD0;          // 0xFD0
    unsigned long long nLinked_FD8;         // 0xFD8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Looks up a record by index and returns the linked record its id at +0x4C points to,
// or null when either index is out of range.
// 0x0000000140067150
static __declspec(noinline) MonsterStats* sub_0000000140067150(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex < 0)
        return nullptr;
    if ((unsigned long long)nIndex >= pDataTables->nRecords_F98)
        return nullptr;
    Record_140067150* pRecord = &pDataTables->pRecords_F90[nIndex];
    short nLinkId = pRecord->nLinkId;
    if (nLinkId < 0)
        return nullptr;
    if ((unsigned long long)nLinkId >= pDataTables->nLinked_FD8)
        return nullptr;
    return &pDataTables->pLinked_FD0[nLinkId];
}

template<class A0, class A1> __forceinline MonsterStats* Call(A0&& a0, A1&& a1)
{
    return sub_0000000140067150((uint8_t)a0, (int)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140CAB3E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14041E790 {
#define BC_ASSERT(...) ((void)0)
struct Object_14041E790;
struct Object_14041E790
{
    char _unk0x00[0x3C];
    unsigned char an3C[1];                  // 0x3C
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
struct Record_1400670E0;
static __forceinline Record_1400670E0* Ask_sub_00000001400670E0(unsigned char a0, int a1) { return (Record_1400670E0*)::Known_1400670E0::Call(a0, a1); }
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)Ask_sub_00000001400670E0((unsigned char)a0, a1); }

static __forceinline int sub_000000014041E790(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_14041E790* ptStats = (Object_14041E790*)Call_sub_00000001400670E0(nArg1, nArg2);
    BC_ASSERT(ptStats);
    if (!ptStats)
        return 0;
    return ptStats->an3C[nArg3 >> 3] & ((unsigned int*)g_dwBitMasks)[nArg3 & 7];
}
#undef BC_ASSERT
}
namespace dbg_14049F0B0 {
#define BC_ASSERT(...) ((void)0)
struct Object_14049F0B0;
struct Object_14049F0B0
{
    char _unk0x00[0xF0];
    unsigned char anF0[1];                  // 0xF0
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
struct MonsterStats;
static __forceinline MonsterStats* Ask_sub_0000000140067150(unsigned char a0, int a1) { return (MonsterStats*)::Known_140067150::Call(a0, a1); }
static __forceinline void* Call_sub_0000000140067150(unsigned char a0, int a1) { return (void*)Ask_sub_0000000140067150((unsigned char)a0, a1); }

static __forceinline int sub_000000014049F0B0(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_14049F0B0* ptStatsEx = (Object_14049F0B0*)Call_sub_0000000140067150(nArg1, nArg2);
    BC_ASSERT(ptStatsEx);
    if (!ptStatsEx)
        return 0;
    return ptStatsEx->anF0[nArg3 >> 3] & ((unsigned int*)g_dwBitMasks)[nArg3 & 7];
}
#undef BC_ASSERT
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
namespace dbg_1409F3E10 {
struct UNIT
{
    char _unk0x00[0x4];
    unsigned int dwClassId;                  // +0x04
};

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
        return ~0u;
    return hUnit->dwClassId;
}

}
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
namespace dbg_1408ED550 {
static __forceinline long long sub_00000001408ED550(char* pThis)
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
namespace dbg_140CBDCF0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2DataTablesStrc;
struct Object_140CBDCF0;
struct UNIT;
struct Object_140CBDCF0
{
    char _unk0x00[0x50];
    short n50;                              // 0x50
};
struct D2DataTablesStrc
{
    char _unk0x00[0x1408];
    unsigned char n1408;                    // 0x1408
    char _unk0x1409[0x17];
    unsigned char n1420;                    // 0x1420
    char _unk0x1421[0x17];
    int n1438;                              // 0x1438
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
struct Record_1400670E0;
static __forceinline Record_1400670E0* Ask_sub_00000001400670E0(unsigned char a0, int a1) { return (Record_1400670E0*)::Known_1400670E0::Call(a0, a1); }
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)Ask_sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline void* sub_0000000140867EE0(void* a0, void* a1) { return (void*)((dbg_140867EE0::Object_140388510*)a0)->sub_0000000140867EE0((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_00000001408ED550(void* a0) { return (void*)(unsigned long long)dbg_1408ED550::sub_00000001408ED550((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return (int)dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline int sub_0000000140CBDCF0(unsigned char nArg1, UNIT* hUnit, int nArg3)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return 0;
    Object_140CBDCF0* pLocal2 = (Object_140CBDCF0*)Call_sub_00000001400670E0(nArg1, UnitGetClassEx(hUnit, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\include\\D2Common\\CmnAccess.h", 0x7DB));
    if (!pLocal2 || pLocal2->n50 < 0 || (unsigned long long)(long long)pLocal2->n50 >= (unsigned long long)sub_00000001408ED550(&pLocal1->n1408))
        return 0;
    BC_ASSERT_TEXT(nArg3 >= 0 && (unsigned long long)(long long)nArg3 < (unsigned long long)sub_00000001408ED550(&pLocal1->n1408), "nType >= 0 && size_t(nType) < dataTable->monsterTypeTbl.size()");
    if (nArg3 < 0 || (unsigned long long)(long long)nArg3 >= (unsigned long long)sub_00000001408ED550(&pLocal1->n1408))
        return 0;
    void* pLocal3 = &pLocal1->n1420;
    int* pLocal4 = (int*)sub_0000000140867EE0(pLocal3, (void*)(long long)(nArg3 * pLocal1->n1438));
    return pLocal4[pLocal2->n50 >> 5] & ((unsigned int*)g_dwBitMasks)[pLocal2->n50 & 0x1F];
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
enum class Byte : unsigned char {};
struct Object_140CAB3E0;
struct UNIT;
struct Object_140CAB3E0
{
    char _unk0x00[0x4];
    unsigned short n04;                     // 0x04
    unsigned char n06;                      // 0x06
    char _unk0x07[0x2];
    unsigned char n09;                      // 0x09
    short an0A[1];                          // 0x0A
};

static __forceinline int MonsterClassTestFlag(unsigned char a0, int a1, int a2) { return dbg_14041E790::sub_000000014041E790((unsigned char)a0, a1, a2); }
static __forceinline int sub_000000014049F0B0(unsigned char a0, int a1, int a2) { return dbg_14049F0B0::sub_000000014049F0B0((unsigned char)a0, a1, a2); }
static __forceinline unsigned char UNITS_GetDataSet(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UNITS_GetUnitClassId(UNIT* a0, char const* a1, int a2) { return (int)dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_0000000140CBDCF0(unsigned char a0, void* a1, int a2) { return dbg_140CBDCF0::sub_0000000140CBDCF0((unsigned char)a0, (dbg_140CBDCF0::UNIT*)a1, a2); }

// 0x00000001403D6A20
int sub_00000001403D6A20(UNIT* pArg1, Object_140CAB3E0* pArg2, int nArg3)
{
    if (!pArg2->n06)
        return 0;
    if (nArg3 == 0 && pArg2->n04 >= 100)
        return 0;
    unsigned char nLocal1 = UNITS_GetDataSet((UNIT const*)pArg1);
    for (int nLocal2 = 0; nLocal2 < 2; ++nLocal2)
    {
        if (pArg2->an0A[nLocal2] <= 0)
            break;
        if (sub_0000000140CBDCF0(nLocal1, pArg1, pArg2->an0A[nLocal2]))
            return 0;
    }
    switch (Byte(pArg2->n09))
    {
    case Byte(1):
        if (!sub_000000014049F0B0(nLocal1, UNITS_GetUnitClassId(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Monster\\MonsterUnique.cpp", 337), 4))
            return 0;
        break;
    case Byte(2):
        if (MonsterClassTestFlag(nLocal1, UNITS_GetUnitClassId(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Monster\\MonsterUnique.cpp", 343), 1))
            return 0;
        if (MonsterClassTestFlag(nLocal1, UNITS_GetUnitClassId(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Monster\\MonsterUnique.cpp", 347), 17))
            return 0;
        break;
    case Byte(3):
        if (!sub_000000014049F0B0(nLocal1, UNITS_GetUnitClassId(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Monster\\MonsterUnique.cpp", 353), 2))
            return 0;
    }
    return 1;
}
