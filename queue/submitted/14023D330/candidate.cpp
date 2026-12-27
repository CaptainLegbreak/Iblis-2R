// The Debug build's source for this function (Iblis-2R-Debug 0x1409FF3C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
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
namespace dbg_140A41060 {
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x1360];
    int n1360;                              // 0x1360
    char _unk0x1364[0x4];
    unsigned char n1368;                    // 0x1368
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
static __forceinline void* sub_0000000140867EE0(void* a0, void* a1) { return (void*)((dbg_140867EE0::Object_140388510*)a0)->sub_0000000140867EE0((unsigned long long)(unsigned long long)a1); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int DataTablesGetNumItemTypes(unsigned char a0) { return dbg_1409E5DA0::DataTablesGetNumItemTypes((unsigned char)a0); }

static __forceinline int sub_0000000140A41060(unsigned char ver, int nType, int nItemType)
{
    BC_ASSERT(nType >= 0 && nType < DataTablesGetNumItemTypes(ver));
    if (nType < 0 || nType >= DataTablesGetNumItemTypes(ver))
        return 0;
    BC_ASSERT(nItemType >= 0 && nItemType < DataTablesGetNumItemTypes(ver));
    if (nItemType < 0 || nItemType >= DataTablesGetNumItemTypes(ver))
        return 0;
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(ver);
    void* pLocal2 = &pLocal1->n1368;
    int* pLocal3 = (int*)sub_0000000140867EE0(pLocal2, (void*)(long long)(nType * pLocal1->n1360));
    return pLocal3[nItemType >> 5] & ((unsigned int*)g_dwBitMasks)[nItemType & 0x1F];
}
#undef BC_ASSERT
}
namespace dbg_140ADD070 {
struct Object_140ADD070;
struct UNIT;
struct Object_140ADD070
{
    char _unk0x00[0x80];
    short n80;                              // 0x80
    short n82;                              // 0x82
};

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline void sub_0000000140ADD070(UNIT* pArg1, int* pArg2, int* pArg3)
{
    if (pArg1 && UnitGetType(pArg1) == 1)
    {
        int nLocal1 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 792);
        unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
        Object_140ADD070* pLocal3 = (Object_140ADD070*)Call_sub_00000001400670E0(nLocal2, nLocal1);
        if (pLocal3)
        {
            *pArg2 = pLocal3->n80;
            *pArg3 = pLocal3->n82;
            return;
        }
    }
    *pArg2 = -1;
    *pArg3 = -1;
}

}
namespace dbg_140ADCFD0 {
enum class Byte : unsigned char {};
struct Object_140ADCFD0;
struct UNIT;
struct Object_140ADCFD0
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
};

static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Record_14026DE80;
Record_14026DE80* sub_000000014026DE80(unsigned char, int, int);   // 0x000000014026DE80
static __forceinline void* Call_sub_000000014026DE80(unsigned char a0, int a1, int a2) { return (void*)sub_000000014026DE80((unsigned char)a0, a1, a2); }

static __forceinline unsigned int MONSTERS_GetHirelingAct(UNIT* pArg1)
{
    if (UnitGetType(pArg1) != 1)
        return 0;
    int nLocal1 = UnitGetClassEx(pArg1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 778);
    int nLocal2;
    if (Byte(UnitGetGameVersion((UNIT const*)pArg1)) != Byte(1))
        nLocal2 = 1;
    else
        nLocal2 = 0;
    unsigned char nLocal3 = UnitGetGameVersion((UNIT const*)pArg1);
    Object_140ADCFD0* pLocal4 = (Object_140ADCFD0*)Call_sub_000000014026DE80(nLocal3, nLocal2, nLocal1);
    if (pLocal4)
        return pLocal4->n0C;
    return 0;
}

}
namespace dbg_140ADD250 {
struct D2InventoryStrc;
struct Object_140ADD250;
struct UNIT;
struct Object_140ADD250
{
    char _unk0x00[0x3C];
    unsigned char an3C[1];                  // 0x3C
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
static __forceinline unsigned int MonsterIsHireable(UNIT* a0) { return (unsigned int)dbg_140ADCFD0::MONSTERS_GetHirelingAct((dbg_140ADCFD0::UNIT*)a0); }

static __forceinline D2InventoryStrc* sub_0000000140ADD250(UNIT* pArg1)
{
    if (pArg1 && UnitGetType(pArg1) == 1)
    {
        int nLocal1 = UnitGetClassEx(pArg1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 841);
        unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
        Object_140ADD250* pLocal3 = (Object_140ADD250*)Call_sub_00000001400670E0(nLocal2, nLocal1);
        if (pLocal3 && pLocal3->an3C[3] & 0x1 || MonsterIsHireable(pArg1))
            return Call_sub_0000000140236970(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 844);
    }
    return nullptr;
}

}
struct D2InventoryStrc;
struct UNIT;

static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_0000000140A41060(unsigned char a0, int a1, int a2) { return dbg_140A41060::sub_0000000140A41060((unsigned char)a0, a1, a2); }
static __forceinline void sub_0000000140ADD070(UNIT* a0, int* a1, int* a2) { dbg_140ADD070::sub_0000000140ADD070((dbg_140ADD070::UNIT*)a0, (int*)a1, (int*)a2); }
static __forceinline D2InventoryStrc* sub_0000000140ADD250(UNIT* a0) { return (D2InventoryStrc*)dbg_140ADD250::sub_0000000140ADD250((dbg_140ADD250::UNIT*)a0); }

// 0x000000014023D330
int sub_000000014023D330(UNIT* pArg1)
{
    int nLocal1 = UnitGetType(pArg1);
    int nLocal2 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Units\\Units.cpp", 0x1979);
    unsigned char nLocal3 = UnitGetGameVersion((UNIT const*)pArg1);
    int nLocal4;
    int nLocal5;
    switch (nLocal1)
    {
    case 0:
        switch (nLocal2)
        {
        case 4:
        case 6:
            return 1;
        }
        return 0;
        break;
    case 1:
        sub_0000000140ADD070(pArg1, &nLocal5, &nLocal4);
        nLocal5 = nLocal5 == 0 ? 45 : nLocal5;
        nLocal4 = nLocal4 == 0 ? 45 : nLocal4;
        return sub_0000000140ADD250(pArg1) && nLocal5 != -1 && nLocal4 != -1 && sub_0000000140A41060(nLocal3, nLocal5, 45) && sub_0000000140A41060(nLocal3, nLocal4, 45) ? 1 : 0;
    default:
        return 0;
    }
}
