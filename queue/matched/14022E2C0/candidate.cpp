// The Debug build's source for this function (Iblis-2R-Debug 0x140A4A900) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_1409F4E40 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;

struct UNIT
{
    unsigned char pad0[0x88];
    D2StatListExStrc* pStatListEx;
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pStatListEx;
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
namespace dbg_140912380 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct ItemStatCostTxt;
struct D2StatListExStrc;
enum GameVersion : unsigned char;

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
static __forceinline GameVersion UNITS_GetDataSet(const UNIT* a0) { return (GameVersion)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
static __forceinline ItemStatCostTxt* Call_sub_00000001400DD5D0(GameVersion a0, int a1) { return (ItemStatCostTxt*)sub_00000001400DD5D0((unsigned char)a0, a1); }
struct StatList;
struct StatRecord;
int sub_000000014020BB70(StatList*, int, StatRecord*);   // 0x000000014020BB70
static __forceinline int Call_sub_000000014020BB70(D2StatListExStrc* a0, int a1, ItemStatCostTxt* a2) { return (int)sub_000000014020BB70((StatList*)a0, a1, (StatRecord*)a2); }

static __forceinline int StatsGetCurrentStat(UNIT* hUnit, int nStat, unsigned short nLayer)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    D2StatListExStrc* ptList = UNITS_GetStatListEx(hUnit);
    if (!ptList)
        return 0;
    GameVersion ver = UNITS_GetDataSet(hUnit);
    ItemStatCostTxt* ptData = Call_sub_00000001400DD5D0(ver, nStat);
    BC_ASSERT(ptData);
    if (!ptData)
        return 0;
    int nStatAndLayer = (nStat << 16) + (nLayer & 0xFFFF);
    return Call_sub_000000014020BB70(ptList, nStatAndLayer, ptData);
}
#undef BC_ASSERT
}
namespace dbg_140A45C20 {
struct D2UnitStrc;
int ITEMS_CalculateTransactionCost(D2UnitStrc*, D2UnitStrc*, int, void*, int, int);   // 0x0000000140229F60
static __forceinline int Call_ITEMS_CalculateTransactionCost(void* a0, void* a1, int a2, void* a3, int a4, int a5) { return (int)ITEMS_CalculateTransactionCost((D2UnitStrc*)a0, (D2UnitStrc*)a1, a2, (void*)a3, a4, a5); }

static __forceinline int sub_0000000140A45C20(void* pArg1, void* pArg2, int nArg3, void* pArg4, int nArg5, int nArg6)
{
    return Call_ITEMS_CalculateTransactionCost(pArg1, pArg2, nArg3, pArg4, nArg5, nArg6);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)0)

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_1409A1B90 {
static __forceinline long long sub_00000001409A1B90(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14098BBE0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_1408F87B0
{
    char aData[0x1C0];
};
struct Vector_1408F87B0
{
    Element_1408F87B0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1408F87B0& operator[](unsigned long long n);
};

__forceinline Element_1408F87B0& Vector_1408F87B0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_14095E020 {
struct D2DataTablesStrc
{
    char _unk0x00[0x15A0];
    unsigned char n15A0;                // 0x15A0
};
struct D2ItemsTxt
{
    char _unk0x00[0x1C0];
};

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_00000001409A1B90(void* a0) { return (void*)(unsigned long long)dbg_1409A1B90::sub_00000001409A1B90((char*)a0); }
static __forceinline void* sub_000000014098BBE0(void* a0, void* a1) { return (void*)&((dbg_14098BBE0::Vector_1408F87B0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline D2ItemsTxt* DataTables_GetItemsTxt(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DataTablesGetInstance(nArg1);
    if ((unsigned int)nArg2 >= (unsigned int)sub_00000001409A1B90(&pLocal1->n15A0))
        return 0;
    void* pLocal2 = &pLocal1->n15A0;
    return (D2ItemsTxt*)sub_000000014098BBE0(pLocal2, (void*)(long long)(unsigned int)nArg2);
}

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
namespace dbg_140A42040 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemsTxt;
struct UNIT;
struct D2ItemsTxt
{
    char _unk0x00[0x11E];
    unsigned char n11E;                     // 0x11E
    unsigned char n11F;                     // 0x11F
};

static __forceinline D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char a0, int a1) { return (D2ItemsTxt*)dbg_14095E020::DataTables_GetItemsTxt((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline void sub_0000000140A42040(UNIT* hItem, unsigned char* pArg2, unsigned char* pArg3, void* pArg4, void* pArg5)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    int nLocal1 = UnitGetClassEx(hItem, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x72E);
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)hItem);
    D2ItemsTxt* ptStats = DATATBLS_GetItemsTxtRecord(nLocal2, nLocal1);
    BC_ASSERT(ptStats);
    if (ptStats)
    {
        *pArg2 = ptStats->n11E;
        *pArg3 = ptStats->n11F;
    }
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
namespace dbg_140A75910 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    DEBUG_MAGIC_TAG = 0x1020304,
};
struct Object_140A75910;
struct Object_140A75910_1;
struct UNIT;
struct Object_140A75910_1
{
    int dwDebugMagicTag;                    // 0x00
    char _unk0x04[0x3C];
    UNIT* p40;                              // 0x40
};
struct Object_140A75910
{
    Object_140A75910_1* p00;                // 0x00
    char _unk0x08[0x10];
    char nInvPage;                          // 0x18
};

static __forceinline void sub_0000000140A42040(void* a0, void* a1, void* a2, void* a3, int a4) { dbg_140A42040::sub_0000000140A42040((dbg_140A42040::UNIT*)a0, (unsigned char*)a1, (unsigned char*)a2, (void*)a3, (void*)(unsigned long long)a4); }
static __forceinline void* ItemGetInvDataEx(void* a0, void* a1, int a2) { return (void*)dbg_140A73050::ItemGetInvDataEx((dbg_140A73050::UNIT*)a0, (void*)a1, a2); }

static __forceinline void sub_0000000140A75910(Object_140A75910_1* pInventory, UNIT* pArg2, int page, int nArg4, int nArg5)
{
    Object_140A75910* pInvData = (Object_140A75910*)ItemGetInvDataEx(pArg2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0x6B0);
    BC_ASSERT(pInvData);
    if (!pInvData)
        return;
    BC_ASSERT(pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG);
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return;
    BC_ASSERT_TEXT(pInvData->p00 == pInventory, "pInvData->hContainer == (HINVENTORY)pInventory");
    if (pInventory->p40 == pArg2)
        return;
    BC_ASSERT(pInvData->nInvPage == page + 1);
    if (page >= 2)
    {
        unsigned char bHeight;
        unsigned char bWidth;
        sub_0000000140A42040(pArg2, &bWidth, &bHeight, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0x6C8);
        BC_ASSERT(bWidth > 0 && bHeight > 0);
        BC_ASSERT_TEXT(nArg4 >= UnitGetGameX(pArg2) && nArg4 < UnitGetGameX(pArg2) + bWidth, "x >= (int)UnitGetGameX(hItem) && x < (int)UnitGetGameX(hItem) + bWidth");
        BC_ASSERT_TEXT(nArg5 >= UnitGetGameY(pArg2) && nArg5 < UnitGetGameY(pArg2) + bHeight, "y >= (int)UnitGetGameY(hItem) && y < (int)UnitGetGameY(hItem) + bHeight");
        return;
    }
    BC_ASSERT_TEXT(nArg4 == UnitGetGameX(pArg2), "x == (int)UnitGetGameX(hItem)");
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A6C8B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140A74310;
struct Object_140A74310_1;
struct Object_140A74310_3;
struct Object_140A75910_1;
struct UNIT;
struct Object_140A6C8B0;
struct Object_140A6C8B0_1;
struct Object_140A6C8B0
{
    int n00;                            // 0x00
};
struct Object_140A6C8B0_1
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

extern char g_GridInfo[];   // 0x00000001418A6950
// iblis: differs the debug build's source gives it this type
struct Grid;
struct Inventory;
struct Info;
Grid* INVENTORY_GetGrid(Inventory*, unsigned long long, Info const*);   // 0x000000014023E110
static __forceinline void* Call_INVENTORY_GetGrid(Object_140A74310* a0, Object_140A74310_1* a1, Object_140A74310_3* a2) { return (void*)INVENTORY_GetGrid((Inventory*)a0, (unsigned long long)(unsigned long long)a1, (Info const*)a2); }
static __forceinline void sub_0000000140A75910(Object_140A75910_1* a0, UNIT* a1, int a2, int a3, int a4) { dbg_140A75910::sub_0000000140A75910((dbg_140A75910::Object_140A75910_1*)a0, (dbg_140A75910::UNIT*)a1, a2, a3, a4); }

static __forceinline void* sub_0000000140A6C8B0(void* hInventory, int nArg2)
{
    BC_ASSERT_TEXT(hInventory, "hInventory");
    if (!hInventory)
    {
        return 0;
    }
    Object_140A6C8B0* pLocal1 = (Object_140A6C8B0*)hInventory;
    BC_ASSERT_TEXT(pLocal1->n00 == 0x1020304, "pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG");
    if (pLocal1->n00 != 0x1020304)
    {
        return 0;
    }
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < 13, "eLocation >= 0 && eLocation < NUM_TOTAL_INVBODYLOCS");
    if (nArg2 < 0 || nArg2 >= 13)
    {
        return 0;
    }
    Object_140A6C8B0_1* pLocal2 = (Object_140A6C8B0_1*)Call_INVENTORY_GetGrid((Object_140A74310*)pLocal1, 0, (Object_140A74310_3*)g_GridInfo);
    if (!pLocal2)
    {
        return 0;
    }
    void* pLocal3 = (void*)((long long*)pLocal2->p18)[nArg2];
    if (!pLocal3)
    {
        return 0;
    }
    sub_0000000140A75910((Object_140A75910_1*)pLocal1, (UNIT*)pLocal3, 0, nArg2, 0);
    return pLocal3;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
typedef void (*Fn_140A4A900)(void*, void*, void*);
struct D2InventoryStrc;
struct UNIT;

static __forceinline int StatsGetCurrentStat(UNIT* a0, int a1, unsigned short a2) { return dbg_140912380::StatsGetCurrentStat((dbg_140912380::UNIT*)a0, a1, (unsigned short)a2); }
struct Unit;
int sub_000000014020FB70(Unit*);   // 0x000000014020FB70
static __forceinline int Call_sub_000000014020FB70(UNIT* a0) { return (int)sub_000000014020FB70((Unit*)a0); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
static __forceinline int sub_0000000140A45C20(void* a0, void* a1, int a2, void* a3, int a4, int a5) { return dbg_140A45C20::sub_0000000140A45C20((void*)a0, (void*)a1, a2, (void*)a3, a4, a5); }
struct Unit;
int ITEMS_IsRepairable(Unit*);   // 0x0000000140227300
static __forceinline int Call_ITEMS_IsRepairable(void* a0) { return (int)ITEMS_IsRepairable((Unit*)a0); }
struct Unit;
int sub_000000014022B9A0(Unit*);   // 0x000000014022B9A0
static __forceinline int Call_sub_000000014022B9A0(UNIT* a0) { return (int)sub_000000014022B9A0((Unit*)a0); }
struct Unit;
int sub_000000014022BB30(Unit*);   // 0x000000014022BB30
static __forceinline int Call_sub_000000014022BB30(UNIT* a0) { return (int)sub_000000014022BB30((Unit*)a0); }
struct Unit;
int sub_000000014022F320(Unit*, int*);   // 0x000000014022F320
static __forceinline int Call_sub_000000014022F320(void* a0, void* a1) { return (int)sub_000000014022F320((Unit*)a0, (int*)a1); }
struct D2UnitStrc;
int sub_00000001402271F0(D2UnitStrc*);   // 0x00000001402271F0
static __forceinline int Call_sub_00000001402271F0(void* a0) { return (int)sub_00000001402271F0((D2UnitStrc*)a0); }
static __forceinline void* sub_0000000140A6C8B0(void* a0, int a1) { return (void*)dbg_140A6C8B0::sub_0000000140A6C8B0((void*)a0, a1); }

// 0x000000014022E2C0
int ITEMS_GetAllRepairCosts(void* pArg1, UNIT* hPlayer, int nArg3, int nArg4, void* pArg5, Fn_140A4A900 pArg6)
{
    BC_ASSERT(hPlayer);
    if (!hPlayer)
        return 0;
    int nLocal1 = 0;
    D2InventoryStrc* pLocal2 = Call_sub_0000000140236970(hPlayer, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x15BF);
    if (!pLocal2)
        return 0;
    for (int nLocal3 = 0; nLocal3 < 13; ++nLocal3)
    {
        UNIT* pLocal4 = (UNIT*)sub_0000000140A6C8B0(pLocal2, nLocal3);
        if (!pLocal4)
            continue;
        int nLocal5 = 0;
        if (Call_ITEMS_IsRepairable(pLocal4) && Call_sub_000000014022BB30(pLocal4))
        {
            int nLocal6 = Call_sub_000000014020FB70(pLocal4);
            int nLocal7 = StatsGetCurrentStat(pLocal4, 72, 0);
            if (nLocal6 != 0 && nLocal7 != nLocal6)
                nLocal5 = 1;
        }
        int nLocal8;
        int nLocal9;
        if (Call_sub_00000001402271F0(pLocal4) && (nLocal9 = Call_sub_000000014022B9A0(pLocal4), (nLocal8 = StatsGetCurrentStat(pLocal4, 70, 0)) < nLocal9))
            nLocal5 = 1;
        int nLocal10 = 0;
        if (Call_sub_000000014022F320(pLocal4, &nLocal10) && nLocal10 == 0)
            nLocal5 = 1;
        if (nLocal5 != 0)
        {
            nLocal1 += sub_0000000140A45C20(hPlayer, pLocal4, nArg4, pArg5, (short)(unsigned short)nArg3, 3);
            if (pArg6)
                pArg6(pArg1, pLocal4, hPlayer);
        }
    }
    return nLocal1;
}
