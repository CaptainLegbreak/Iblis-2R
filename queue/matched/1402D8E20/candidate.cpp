// The Debug build's source for this function (Iblis-2R-Debug 0x140C6BD10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstddef>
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
    BC_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A43DE0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x55];
    unsigned char n5D;                      // 0x55
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline void sub_0000000140A43DE0(UNIT* hItem, unsigned char nArg2)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return;
    ptItemData->n5D = nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140A6F520 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum { DEBUG_MAGIC_TAG = 0x1020304 };
struct UNIT;
struct D2InventoryStrc
{
    int dwDebugMagicTag;
    unsigned char pad0004[0x10-4];
    UNIT* pFirstItem;
};
static __forceinline UNIT* INVENTORY_GetFirstItem(const D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return nullptr;
    const D2InventoryStrc* pInv = pInventory;
    BC_ASSERT_TEXT(pInv->dwDebugMagicTag == DEBUG_MAGIC_TAG, "pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG");
    if (pInv->dwDebugMagicTag != 0x1020304)
        return nullptr;
    return pInv->pFirstItem;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A73050 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0xA0];
    unsigned char nA8;                      // 0xA0
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }
#define DebugTrace(...) ((void)0)

static __forceinline void* ItemGetInvDataEx(UNIT* hItem, void* pArg2, int nArg3)
{
    if (!hItem)
    {
        DebugTrace((char const*)"ItemGetInvDataEx() passed nullptr item");
        BC_ASSERT(hItem);
        return nullptr;
    }
    if (UnitGetType(hItem) != 4)
    {
        DebugTrace((char const*)"ItemGetInvDataEx() passed non-item unit");
        BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
        return nullptr;
    }
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return nullptr;
    return &ptItemData->nA8;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140A72320 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct Object_140A72320;
struct UNIT;
struct Object_140A72320
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline void* ItemGetInvDataEx(void* a0, void* a1, int a2) { return (void*)dbg_140A73050::ItemGetInvDataEx((dbg_140A73050::UNIT*)a0, (void*)a1, a2); }

static __forceinline void* sub_0000000140A72320(UNIT* hInvList)
{
    BC_ASSERT(hInvList);
    if (!hInvList)
        return nullptr;
    UNIT* hItem = hInvList;
    BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    if (UnitGetType(hItem) != 4)
        return nullptr;
    Object_140A72320* pInvData = (Object_140A72320*)ItemGetInvDataEx(hItem, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0x14E9);
    BC_ASSERT(pInvData);
    if (!pInvData)
        return nullptr;
    return pInvData->p10;
}
#undef BC_ASSERT
}
namespace dbg_140C6BA90 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_STATE_ADVANCEDSTASH = 209,
};
struct D2InventoryStrc;
struct UNIT;

static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
static __forceinline UNIT* INVENTORY_GetFirstItem(D2InventoryStrc const* a0) { return (UNIT*)dbg_140A6F520::INVENTORY_GetFirstItem((const dbg_140A6F520::D2InventoryStrc*)a0); }
static __forceinline void* sub_0000000140A72320(UNIT* a0) { return (void*)dbg_140A72320::sub_0000000140A72320((dbg_140A72320::UNIT*)a0); }

static __forceinline void* AdvancedStashGetItem(UNIT* proxy, int nArg2)
{
    BC_ASSERT(StatsGetState(proxy, UNIT_STATE_ADVANCEDSTASH));
    D2InventoryStrc* pLocal1 = Call_sub_0000000140236970(proxy, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xE00);
    for (UNIT* pLocal2 = INVENTORY_GetFirstItem((D2InventoryStrc const*)pLocal1); pLocal2; pLocal2 = (UNIT*)sub_0000000140A72320(pLocal2))
    {
        if (nArg2 == UnitGetClassEx(pLocal2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xE03))
            return pLocal2;
    }
    return nullptr;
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
namespace dbg_140C6BFE0 {
enum class E8 : unsigned char {};
struct D2ItemsTxt;
struct UNIT;
struct Object_140C6BFE0;
struct Object_140C6BFE0
{
    char _unk0x00[0x1BD];
    E8 n1BD;                            // 0x1BD
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }

static __forceinline bool sub_0000000140C6BFE0(void* pArg1)
{
    Object_140C6BFE0* pLocal3 = (Object_140C6BFE0*)sub_0000000140214DE0(!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet, !pArg1 ? (unsigned int)-1 : ((dbg_1409F3E10::UNIT*)pArg1)->dwClassId);
    return pLocal3->n1BD != E8() ? true : false;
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

struct D2InventoryStrc;
struct UNIT;

static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
static __forceinline void sub_0000000140A43DE0(UNIT* a0, unsigned char a1) { dbg_140A43DE0::sub_0000000140A43DE0((dbg_140A43DE0::UNIT*)a0, (unsigned char)a1); }
struct D2InventoryStrc;
struct D2UnitStrc;
int INVENTORY_PlaceItemInSocket(D2InventoryStrc*, D2UnitStrc*);   // 0x000000014023ED00
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline int Call_INVENTORY_PlaceItemInSocket(void* a0, void* a1, int a2) { return (int)INVENTORY_PlaceItemInSocket((D2InventoryStrc*)a0, (D2UnitStrc*)a1); }
static __forceinline void* AdvancedStashGetItem(void* a0, int a1) { return (void*)dbg_140C6BA90::AdvancedStashGetItem((dbg_140C6BA90::UNIT*)a0, a1); }
static __forceinline bool sub_0000000140C6BFE0(void* a0) { return dbg_140C6BFE0::sub_0000000140C6BFE0((void*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x00000001402D8E20
bool sub_00000001402D8E20(UNIT* proxy, UNIT* pArg2)
{
    int itemClass = UnitGetClassEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xE3C);
    bool bLocal1 = sub_0000000140C6BFE0(pArg2);
    if (!bLocal1)
    {
        LogRelease((char const*)"AdvancedStash", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xE40, (char const*)"Failed AdvancedStashItemAllowed() itemClass=%d item=%p", itemClass, pArg2);
        BC_ASSERT(false);
        return false;
    }
    if (!BC_VERIFIED(AdvancedStashGetItem(proxy, itemClass) == NULL, "AdvancedStashGetItem(proxy, itemClass) == NULL"))
        return false;
    D2InventoryStrc* pLocal2 = Call_sub_0000000140236970(proxy, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 0xE49);
    Call_INVENTORY_PlaceItemInSocket(pLocal2, pArg2, 0);
    sub_0000000140A43DE0(pArg2, 4);
    return true;
}
