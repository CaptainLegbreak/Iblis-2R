// The Debug build's source for this function (Iblis-2R-Debug 0x1408B4EF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_14040E5A0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_1403A6FE0
{
    char aData[0x1CC];
};
struct Vector_1403A6FE0
{
    Element_1403A6FE0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1403A6FE0& operator[](unsigned long long n);
};

__forceinline Element_1403A6FE0& Vector_1403A6FE0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140411070 {
static __forceinline long long sub_0000000140411070(char* pThis)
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
namespace dbg_14040F000 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x13A8];
    unsigned char n13A8;                    // 0x13A8
};

static __forceinline void* sub_000000014040E5A0(void* a0, void* a1) { return (void*)&((dbg_14040E5A0::Vector_1403A6FE0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140411070(void* a0) { return (void*)(unsigned long long)dbg_140411070::sub_0000000140411070((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline void* sub_000000014040F000(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT_TEXT(nArg2 >= 0 && (unsigned long long)(long long)nArg2 < (unsigned long long)sub_0000000140411070(&pLocal1->n13A8), "nIndex >= 0 && size_t(nIndex) < dataTable->setItemsTbl.size()");
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_0000000140411070(&pLocal1->n13A8))
        return nullptr;
    void* pLocal2 = &pLocal1->n13A8;
    return sub_000000014040E5A0(pLocal2, (void*)(long long)nArg2);
}
#undef BC_ASSERT_TEXT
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
    struct W_pLocal1_2 { int* v; }; W_pLocal1_2 w_pLocal1; w_pLocal1.v = hUnit->pMonsterData; int*& pLocal1 = w_pLocal1.v;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A3F7E0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    int n00;                                // 0x00
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int sub_0000000140A3F7E0(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 2;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 2;
    return ptItemData->n00;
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
namespace dbg_140A40920 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x34];
    int n3C;                                // 0x34
};

static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int sub_0000000140A40920(UNIT* hItem)
{
    D2_ASSERT(hItem);
    BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    ItemData* ptItemData = UnitGetItemData(hItem);
    D2_ASSERT(ptItemData);
    return ptItemData->n3C;
}
#undef BC_ASSERT
}
namespace dbg_140A43D20 {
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

static __forceinline unsigned char sub_0000000140A43D20(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 255;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 255;
    return ptItemData->n5D;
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
        D2_ASSERT(hItem);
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
namespace dbg_140A72430 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void* sub_0000000140A72430(UNIT* hInvList)
{
    D2_ASSERT(hInvList);
    if (!hInvList)
        return nullptr;
    UNIT* hItem = hInvList;
    BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    if (UnitGetType(hItem) != 4)
        return nullptr;
    return hItem;
}
#undef BC_ASSERT
}
namespace dbg_140A725A0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct Object_140A725A0;
struct UNIT;
struct Object_140A725A0
{
    char _unk0x00[0x19];
    char c19;                               // 0x19
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline void* ItemGetInvDataEx(void* a0, void* a1, int a2) { return (void*)dbg_140A73050::ItemGetInvDataEx((dbg_140A73050::UNIT*)a0, (void*)a1, a2); }

static __forceinline int sub_0000000140A725A0(UNIT* hInvList)
{
    D2_ASSERT(hInvList);
    if (!hInvList)
        return 0;
    UNIT* hItem = hInvList;
    BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    if (UnitGetType(hItem) != 4)
        return 0;
    Object_140A725A0* pInvData = (Object_140A725A0*)ItemGetInvDataEx(hItem, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0x152C);
    BC_ASSERT(pInvData);
    if (!pInvData)
        return 0;
    return pInvData->c19;
}
#undef BC_ASSERT
}
struct D2InventoryStrc;
struct UNIT;

static __forceinline void* sub_000000014040F000(unsigned char a0, int a1) { return (void*)dbg_14040F000::sub_000000014040F000((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int sub_0000000140A3F7E0(UNIT* a0) { return dbg_140A3F7E0::sub_0000000140A3F7E0((dbg_140A3F7E0::UNIT*)a0); }
static __forceinline int ITEMSDataTestFlagsDebug(UNIT* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
static __forceinline int sub_0000000140A40920(UNIT* a0) { return dbg_140A40920::sub_0000000140A40920((dbg_140A40920::UNIT*)a0); }
static __forceinline unsigned char sub_0000000140A43D20(UNIT* a0) { return (unsigned char)dbg_140A43D20::sub_0000000140A43D20((dbg_140A43D20::UNIT*)a0); }
static __forceinline UNIT* INVENTORY_GetFirstItem(D2InventoryStrc const* a0) { return (UNIT*)dbg_140A6F520::INVENTORY_GetFirstItem((const dbg_140A6F520::D2InventoryStrc*)a0); }
static __forceinline void* sub_0000000140A72320(UNIT* a0) { return (void*)dbg_140A72320::sub_0000000140A72320((dbg_140A72320::UNIT*)a0); }
static __forceinline void* sub_0000000140A72430(UNIT* a0) { return (void*)dbg_140A72430::sub_0000000140A72430((dbg_140A72430::UNIT*)a0); }
static __forceinline int sub_0000000140A725A0(UNIT* a0) { return dbg_140A725A0::sub_0000000140A725A0((dbg_140A725A0::UNIT*)a0); }

// 0x00000001401D3830
void* sub_00000001401D3830(D2InventoryStrc* pArg1, int nArg2)
{
    UNIT* pLocal1 = INVENTORY_GetFirstItem((D2InventoryStrc const*)pArg1);
    while (pLocal1)
    {
        UNIT* pLocal2 = (UNIT*)sub_0000000140A72430(pLocal1);
        if (sub_0000000140A3F7E0(pLocal2) == 5 && ITEMSDataTestFlagsDebug(pLocal2, 16, 0x4D3, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\InventoryTooltips.cpp"))
        {
            unsigned char nLocal3 = sub_0000000140A43D20(pLocal2);
            if (!nLocal3 || nLocal3 == 3 || nLocal3 == 4 || nLocal3 == 255)
            {
                int nLocal4 = sub_0000000140A725A0(pLocal1);
                if (nLocal4 == 1 || nLocal4 == 3 || nLocal4 == 4)
                {
                    int nLocal5 = sub_0000000140A40920(pLocal2);
                    unsigned char nLocal6 = UnitGetGameVersion((UNIT const*)pLocal2);
                    short* pLocal7 = (short*)sub_000000014040F000(nLocal6, nLocal5);
                    if (pLocal7 && *pLocal7 == nArg2)
                        return pLocal2;
                }
            }
        }
        pLocal1 = (UNIT*)sub_0000000140A72320(pLocal1);
    }
    return nullptr;
}
