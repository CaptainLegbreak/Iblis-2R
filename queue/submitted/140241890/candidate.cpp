// The Debug build's source for this function (Iblis-2R-Debug 0x140A70130) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_140A3F330 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x54];
    unsigned char n5C;                      // 0x5C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline unsigned char sub_0000000140A3F330(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->n5C;
}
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
    int n20;                                // 0x20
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
namespace dbg_140A4A4B0 {
static __forceinline int ITEMSDataTestFlagsDebug(void* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }

static __forceinline int sub_0000000140A4A4B0(void* pArg1)
{
    if (!pArg1)
        return 0;
    if (ITEMSDataTestFlagsDebug(pArg1, 256, 0x16A5, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp") || ITEMSDataTestFlagsDebug(pArg1, 0x4000, 0x16A5, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"))
        return 0;
    return 1;
}

}
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140A75E30 {
#define BC_ASSERT(...) ((void)0)
enum
{
    DEBUG_MAGIC_TAG = 0x1020304,
    UNIT_ITEM = 4,
};
struct Object_140A75E30;
struct UNIT;
struct Object_140A75E30
{
    int dwDebugMagicTag;                    // 0x00
    char _unk0x04[0x34];
    int n38;                                // 0x38
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }

static __forceinline void sub_0000000140A75E30(Object_140A75E30* hInventory, UNIT* hItem, int nArg3)
{
    BC_ASSERT(hInventory);
    if (!hInventory)
        return;
    Object_140A75E30* pInventory = hInventory;
    BC_ASSERT(pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG);
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return;
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    if (nArg3 != 0)
    {
        pInventory->n38 = UnitGetIdEx(hItem, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0xF50);
        return;
    }
    if (pInventory->n38 == UnitGetIdEx(hItem, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0xF54))
        pInventory->n38 = -1;
}
#undef BC_ASSERT
}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140A6CA10;
struct Object_140A75E30;
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned char sub_0000000140A3F330(UNIT* a0) { return (unsigned char)dbg_140A3F330::sub_0000000140A3F330((dbg_140A3F330::UNIT*)a0); }
int ITEMSIsA(void*, int);   // 0x000000014022CD00
static __forceinline int Call_ITEMSIsA(UNIT* a0, int a1) { return (int)ITEMSIsA((void*)a0, a1); }
static __forceinline int ITEMS_CanBeEquipped(void* a0) { return dbg_140A4A4B0::sub_0000000140A4A4B0((void*)a0); }
struct Unit;
struct Inventory;
Unit* sub_000000014023FBB0(Inventory*);   // 0x000000014023FBB0
static __forceinline void* Call_sub_000000014023FBB0(Object_140A6CA10* a0) { return (void*)sub_000000014023FBB0((Inventory*)a0); }
static __forceinline void sub_0000000140A75E30(Object_140A75E30* a0, UNIT* a1, int a2) { dbg_140A75E30::sub_0000000140A75E30((dbg_140A75E30::Object_140A75E30*)a0, (dbg_140A75E30::UNIT*)a1, a2); }

// 0x0000000140241890
void INVENTORY_UpdateWeaponGUIDOnInsert(void* hInventory, void* pArg2)
{
    BC_ASSERT_TEXT(hInventory, "hInventory");
    if (!hInventory)
    {
        return;
    }
    BC_ASSERT_TEXT(pArg2 && UnitGetType((UNIT*)pArg2) == 4, "hItem && UnitGetType(hItem) == UNIT_ITEM");
    if (!pArg2 || UnitGetType((UNIT*)pArg2) != 4)
    {
        return;
    }
    if (!Call_ITEMSIsA((UNIT*)pArg2, 45))
    {
        return;
    }
    unsigned char nLocal1 = sub_0000000140A3F330((UNIT*)pArg2);
    if (nLocal1 != 4 && nLocal1 != 5)
    {
        return;
    }
    if (!ITEMS_CanBeEquipped(pArg2))
    {
        sub_0000000140A75E30((Object_140A75E30*)hInventory, (UNIT*)pArg2, 0);
        return;
    }
    void* pLocal2 = Call_sub_000000014023FBB0((Object_140A6CA10*)hInventory);
    if (!pLocal2)
    {
        sub_0000000140A75E30((Object_140A75E30*)hInventory, (UNIT*)pArg2, 1);
        return;
    }
    if (!Call_ITEMSIsA((UNIT*)pLocal2, 45))
    {
        sub_0000000140A75E30((Object_140A75E30*)hInventory, (UNIT*)pArg2, 1);
        return;
    }
    if (Call_ITEMSIsA((UNIT*)pLocal2, 38) && !Call_ITEMSIsA((UNIT*)pArg2, 38))
    {
        sub_0000000140A75E30((Object_140A75E30*)hInventory, (UNIT*)pArg2, 1);
        return;
    }
    if (nLocal1 == 4 && (Call_ITEMSIsA((UNIT*)pLocal2, 38) || !Call_ITEMSIsA((UNIT*)pArg2, 38)))
    {
        sub_0000000140A75E30((Object_140A75E30*)hInventory, (UNIT*)pArg2, 1);
        return;
    }
    sub_0000000140A75E30((Object_140A75E30*)hInventory, (UNIT*)pArg2, 0);
}
