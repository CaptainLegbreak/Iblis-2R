// The Debug build's source for this function (Iblis-2R-Debug 0x1408B18E0) with the calls the Release build inlines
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
struct Object_1408B18E0;
struct UNIT;
struct Object_1408B18E0
{
    char _unk0x00[0x156];
    unsigned char n156;                     // 0x156
};

static __forceinline int ITEMSDataTestFlagsDebug(void* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
int ITEMSIsA(void*, int);   // 0x000000014022CD00
static __forceinline int Call_ITEMSIsA(UNIT* a0, int a1) { return (int)ITEMSIsA((void*)a0, a1); }

// 0x00000001401D77A0
int sub_00000001401D77A0(UNIT* pArg1, Object_1408B18E0* pArg2, int nArg3)
{
    int nLocal1 = 0;
    switch (nArg3)
    {
    case 7:
        nLocal1 = 4;
        break;
    case 4:
        nLocal1 = 3;
        break;
    case 6:
        nLocal1 = 9;
        break;
    case 8:
        nLocal1 = 8;
        break;
    case 9:
        nLocal1 = 10;
        break;
    case 5:
        nLocal1 = 2;
        break;
    default:
        if (ITEMSDataTestFlagsDebug(pArg1, 0x800, 0x8A2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\InventoryTooltips.cpp") || ITEMSDataTestFlagsDebug(pArg1, 0x400000, 0x8A2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\InventoryTooltips.cpp"))
            nLocal1 = 5;
    }
    if (ITEMSDataTestFlagsDebug(pArg1, 256, 0x8A9, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\InventoryTooltips.cpp"))
        nLocal1 = 1;
    else if (pArg2->n156)
        nLocal1 = 28;
    if (Call_ITEMSIsA(pArg1, 75))
        nLocal1 = 26;
    return nLocal1;
}
