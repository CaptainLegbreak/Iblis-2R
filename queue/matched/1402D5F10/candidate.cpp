// The Debug build's source for this function (Iblis-2R-Debug 0x140C698C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
namespace dbg_14041E790 {
#define BC_ASSERT(...) ((void)0)
struct Object_14041E790;
struct Object_14041E790
{
    char _unk0x00[0x3C];
    unsigned char an3C[1];                  // 0x3C
};

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }

static __forceinline int sub_000000014041E790(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_14041E790* ptStats = (Object_14041E790*)Call_sub_00000001400670E0(nArg1, nArg2);
    BC_ASSERT(ptStats);
    if (!ptStats)
        return 0;
    return ptStats->an3C[nArg3 >> 3] & g_dwBitMasks[nArg3 & 7];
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

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F5900 {
static __forceinline int sub_00000001409F3900(void* a0, int a1) { return (int)dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }

static __forceinline int sub_00000001409F5900(void* pArg1)
{
    return (int)sub_00000001409F3900(pArg1, 512);
}

}
namespace dbg_1409FF7D0 {
enum class Byte : unsigned char {};
struct Object_1409FF7D0;
struct UNIT;
struct Object_1409FF7D0
{
    char _unk0x00[0x8C];
    char c8C;                               // 0x8C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int sub_00000001409F5900(void* a0) { return (int)dbg_1409F5900::sub_00000001409F5900((void*)a0); }
struct Record_14026DE80;
Record_14026DE80* sub_000000014026DE80(unsigned char, int, int);   // 0x000000014026DE80
static __forceinline void* Call_sub_000000014026DE80(unsigned char a0, int a1, int a2) { return (void*)sub_000000014026DE80((unsigned char)a0, a1, a2); }

static __forceinline int sub_00000001409FF7D0(UNIT* pArg1)
{
    if (UnitGetType(pArg1) == 1 && sub_00000001409F5900(pArg1))
    {
        unsigned char nLocal1 = (!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet);
        Object_1409FF7D0* pLocal3 = (Object_1409FF7D0*)Call_sub_000000014026DE80(nLocal1, Byte(nLocal1) != Byte(1) ? 1 : 0, (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId));
        if (pLocal3)
            return pLocal3->c8C >= 0 ? pLocal3->c8C : 8;
    }
    return 8;
}

}
namespace dbg_1409F4C50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ItemData;
struct UNIT;
struct UNIT
{
    char _unk0x00[0x10];
    int* pMonsterData;                      // 0x10
};

static __forceinline ItemData* UnitGetItemData(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A40170 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x18];
    int n20;                                // 0x18
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int ITEMSDataTestFlagsDebug(UNIT* hItem, int nArg2, int nArg3, void* pArg4)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->n20 & nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140680250 {
static __forceinline int DataTablesGetNumPlayerClass(unsigned char nArg1)
{
    return 8;
}

}
namespace dbg_140A42620 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline int Call_sub_0000000140214DE0(unsigned char a0, int a1) { char* p = (char*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); if (!p) FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1); return *(short*)(p + 0x12E); }

static __forceinline int ITEMSGetType(void* hItem)
{
    D2_ASSERT(hItem);
    if (UnitGetType((UNIT*)hItem) != 4)
    {
        return 0;
    }
    return Call_sub_0000000140214DE0((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), (!hItem ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)hItem)->dwClassId));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A41570 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemTypesTxt;
struct UNIT;
struct D2ItemTypesTxt
{
    char _unk0x00[0x20];
    unsigned char n20;                      // 0x20
};

struct ItemTypeRecord;
ItemTypeRecord* sub_0000000140226B90(unsigned char, int);   // 0x0000000140226B90
static __forceinline D2ItemTypesTxt* Call_sub_0000000140226B90(unsigned char a0, int a1) { return (D2ItemTypesTxt*)sub_0000000140226B90((unsigned char)a0, a1); }
static __forceinline int DataTablesGetNumPlayerClass(unsigned char a0) { return dbg_140680250::DataTablesGetNumPlayerClass((unsigned char)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int ITEMSGetType(void* a0) { return dbg_140A42620::ITEMSGetType((void*)a0); }

static __forceinline int sub_0000000140A41570(UNIT* hItem)
{
    D2_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    int nLocal1 = ITEMSGetType(hItem);
    D2ItemTypesTxt* pLocal3 = Call_sub_0000000140226B90((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), nLocal1);
    if (!pLocal3)
        return 0;
    return pLocal3->n20 >= 0 && pLocal3->n20 < DataTablesGetNumPlayerClass((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet)) ? 1 : 0;
}
#undef BC_ASSERT
}
namespace dbg_140A453D0 {
#define BC_ASSERT(...) ((void)0)
struct Object_140A453D0;
struct Object_140A453D0
{
    char _unk0x00[0x12B];
    bool b12B;                              // 0x12B
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline void* Call_sub_0000000140214DE0(unsigned char a0, unsigned int a1) { return (void*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }

static __forceinline bool sub_0000000140A453D0(unsigned char nArg1, int nArg2)
{
    Object_140A453D0* ptItemStats = (Object_140A453D0*)Call_sub_0000000140214DE0(nArg1, nArg2);
    D2_ASSERT(ptItemStats);
    return ptItemStats->b12B;
}
#undef BC_ASSERT
}
namespace dbg_140A44FB0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int sub_0000000140A453D0(unsigned char a0, int a1) { return (int)dbg_140A453D0::sub_0000000140A453D0((unsigned char)a0, a1); }

static __forceinline int ITEMS_CheckWeaponIfTwoHanded(void* pArg1)
{
    BC_ASSERT_TEXT(pArg1 && UnitGetType((UNIT*)pArg1) == 4, "hItem && UnitGetType(hItem) == UNIT_ITEM");
    if (!pArg1 || UnitGetType((UNIT*)pArg1) != 4)
    {
        return 0;
    }
    return sub_0000000140A453D0((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet), (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct Record_14026DE80;
Record_14026DE80* sub_000000014026DE80(unsigned char, int, int);   // 0x000000014026DE80
static __forceinline void* Call_sub_000000014026DE80(unsigned char a0, int a1, int a2) { return (void*)sub_000000014026DE80((unsigned char)a0, a1, a2); }

static __forceinline unsigned int MONSTERS_GetHirelingAct(UNIT* pArg1)
{
    if (UnitGetType(pArg1) != 1)
        return 0;
    int nLocal1 = (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId);
    int nLocal2;
    if (Byte((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)) != Byte(1))
        nLocal2 = 1;
    else
        nLocal2 = 0;
    Object_140ADCFD0* pLocal4 = (Object_140ADCFD0*)Call_sub_000000014026DE80((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet), nLocal2, nLocal1);
    if (pLocal4)
        return pLocal4->n0C;
    return 0;
}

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
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void sub_0000000140ADD070(UNIT* pArg1, int* pArg2, int* pArg3)
{
    if (pArg1 && UnitGetType(pArg1) == 1)
    {
        Object_140ADD070* pLocal3 = (Object_140ADD070*)Call_sub_00000001400670E0((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet), (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId));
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
struct UNIT;

static __forceinline int MonsterClassTestFlag(unsigned char a0, int a1, int a2) { return dbg_14041E790::sub_000000014041E790((unsigned char)a0, a1, a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_00000001409FF7D0(UNIT* a0) { return dbg_1409FF7D0::sub_00000001409FF7D0((dbg_1409FF7D0::UNIT*)a0); }
static __forceinline int ITEMSDataTestFlagsDebug(UNIT* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
int ITEMSIsA(UNIT*, int);   // 0x000000014022CD00
static __forceinline int sub_0000000140A41570(UNIT* a0) { return dbg_140A41570::sub_0000000140A41570((dbg_140A41570::UNIT*)a0); }
struct Unit;
int sub_000000014022D230(Unit*);   // 0x000000014022D230
static __forceinline int Call_sub_000000014022D230(UNIT* a0) { return (int)sub_000000014022D230((Unit*)a0); }
static __forceinline int sub_0000000140A44FB0(void* a0) { return dbg_140A44FB0::ITEMS_CheckWeaponIfTwoHanded((void*)a0); }
struct Unit;
bool sub_000000014022C5D0(Unit*, Unit*, int);   // 0x000000014022C5D0
static __forceinline bool Call_sub_000000014022C5D0(void* a0, void* a1, int a2) { return (bool)sub_000000014022C5D0((Unit*)a0, (Unit*)a1, a2); }
static __forceinline unsigned int MonsterIsHireable(UNIT* a0) { return (unsigned int)dbg_140ADCFD0::MONSTERS_GetHirelingAct((dbg_140ADCFD0::UNIT*)a0); }
static __forceinline void sub_0000000140ADD070(UNIT* a0, int* a1, int* a2) { dbg_140ADD070::sub_0000000140ADD070((dbg_140ADD070::UNIT*)a0, (int*)a1, (int*)a2); }

// 0x00000001402D5F10
bool sub_00000001402D5F10(UNIT** pArg1, UNIT* pArg2)
{
    if (!ITEMSDataTestFlagsDebug(pArg2, 16, 0xB94, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp"))
        return false;
    unsigned char nLocal1 = sub_0000000140A41570(pArg2) ? true : false;
    if (nLocal1)
    {
        if (!UnitGetType(*pArg1) && UnitGetClassEx(*pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xB9A) == Call_sub_000000014022D230(pArg2))
            return true;
        if (UnitGetType(*pArg1) != 1)
            return false;
    }
    if (UnitGetType(*pArg1) != 1)
        return true;
    if (ITEMSDataTestFlagsDebug(pArg2, 256, 0xBA3, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp"))
        return false;
    if (Call_sub_000000014022C5D0(*pArg1, pArg2, 0))
        return false;
    unsigned char nLocal2 = MonsterIsHireable(*pArg1) ? true : false;
    unsigned char nLocal3 = (unsigned char)(nLocal2 && nLocal1 ? sub_00000001409FF7D0(*pArg1) == Call_sub_000000014022D230(pArg2) ? 1 : 0 : 1);
    if (nLocal2 && (ITEMSIsA(pArg2, 3) || ITEMSIsA(pArg2, 37)))
        return *(bool*)&nLocal3;
    unsigned char nLocal4 = sub_0000000140A44FB0(pArg2) ? true : false;
    int nLocal5;
    unsigned char nLocal6;
    bool bLocal7 = !nLocal4 || !(nLocal5 = UnitGetClassEx(*pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xBB2), (nLocal6 = UnitGetGameVersion((UNIT const*)*pArg1), MonsterClassTestFlag(nLocal6, nLocal5, 29)));
    int nLocal8;
    int nLocal9;
    sub_0000000140ADD070(*pArg1, &nLocal9, &nLocal8);
    return nLocal3 && bLocal7 && (nLocal9 != -1 && ITEMSIsA(pArg2, nLocal9) || nLocal8 != -1 && ITEMSIsA(pArg2, nLocal8));
}
