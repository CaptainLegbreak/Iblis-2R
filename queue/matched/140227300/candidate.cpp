// The Debug build's source for this function (Iblis-2R-Debug 0x140A45D40) with the calls the Release build inlines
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
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemTypesTxt;
struct UNIT;
struct D2ItemTypesTxt
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

struct ItemTypeRecord;
ItemTypeRecord* sub_0000000140226B90(unsigned char, int);   // 0x0000000140226B90
static __forceinline D2ItemTypesTxt* Call_sub_0000000140226B90(unsigned char a0, int a1) { return (D2ItemTypesTxt*)sub_0000000140226B90((unsigned char)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int ITEMSDataTestFlagsDebug(void* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
static __forceinline int ITEMSGetType(void* a0) { return dbg_140A42620::ITEMSGetType((void*)a0); }
struct Unit;
int sub_000000014022BB30(Unit*);   // 0x000000014022BB30
static __forceinline int Call_sub_000000014022BB30(void* a0) { return (int)sub_000000014022BB30((Unit*)a0); }
struct Unit;
int sub_000000014022F320(Unit*, int*);   // 0x000000014022F320
static __forceinline int Call_sub_000000014022F320(void* a0, void* a1) { return (int)sub_000000014022F320((Unit*)a0, (int*)a1); }
struct D2UnitStrc;
int sub_00000001402271F0(D2UnitStrc*);   // 0x00000001402271F0
static __forceinline int Call_sub_00000001402271F0(void* a0) { return (int)sub_00000001402271F0((D2UnitStrc*)a0); }

// 0x0000000140227300
int ITEMS_IsRepairable(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    if (!ITEMSDataTestFlagsDebug(hItem, 16, 0x597, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"))
        return 0;
    if (ITEMSDataTestFlagsDebug(hItem, 0x400000, 0x59C, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"))
        return 0;
    int nLocal1;
    int nLocal2 = Call_sub_000000014022F320(hItem, &nLocal1);
    if (nLocal2 != 0 && nLocal1 == 0)
        return 1;
    int nLocal3 = ITEMSGetType(hItem);
    D2ItemTypesTxt* pLocal5 = Call_sub_0000000140226B90((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), nLocal3);
    if (!pLocal5 || !pLocal5->n08)
        return 0;
    if (Call_sub_00000001402271F0(hItem))
        return 1;
    if (!Call_sub_000000014022BB30(hItem))
        return 0;
    return 1;
}
