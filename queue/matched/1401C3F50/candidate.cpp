// The Debug build's source for this function (Iblis-2R-Debug 0x140851D60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <assert.h>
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
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)0)

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_140391D20 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                  // +0x10
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }

static __forceinline int UnitGetGameX(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nX;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C20(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)0)

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
namespace dbg_140391DF0 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x14];
    int nY;                                  // +0x14
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline int UnitGetGameY(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nY;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C70(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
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

D2DataTablesStrc const* sub_0000000140924590(unsigned char);
static __forceinline void* sub_00000001409A1B90(void* a0) { return (void*)(unsigned long long)dbg_1409A1B90::sub_00000001409A1B90((char*)a0); }
static __forceinline void* sub_000000014098BBE0(void* a0, void* a1) { return (void*)&((dbg_14098BBE0::Vector_1408F87B0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline D2ItemsTxt* DataTables_GetItemsTxt(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)sub_0000000140924590(nArg1);
    if ((unsigned int)nArg2 >= (unsigned int)sub_00000001409A1B90(&pLocal1->n15A0))
        return 0;
    void* pLocal2 = &pLocal1->n15A0;
    return (D2ItemsTxt*)sub_000000014098BBE0(pLocal2, (void*)(long long)(unsigned int)nArg2);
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
    BC_ASSERT(hUnit);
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

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline void sub_0000000140A42040(void* a0, void* a1, void* a2, void* a3, int a4) { dbg_140A42040::sub_0000000140A42040((dbg_140A42040::UNIT*)a0, (unsigned char*)a1, (unsigned char*)a2, (void*)a3, (void*)(unsigned long long)a4); }
void* sub_0000000140A73050(void*, void*, int);

static __forceinline void sub_0000000140A75910(Object_140A75910_1* pInventory, UNIT* pArg2, int page, int nArg4, int nArg5)
{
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

extern char g_00000001499A4C20[];   // 0x00000001418A6950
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
    Object_140A6C8B0_1* pLocal2 = (Object_140A6C8B0_1*)Call_INVENTORY_GetGrid((Object_140A74310*)pLocal1, 0, (Object_140A74310_3*)g_00000001499A4C20);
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
typedef void (*Fn_140851D60)(bool, void*, void*, void*, void*, int, int, void*, int, void*);
struct D2InventoryStrc;
struct Object_140A6CA10;
struct UNIT;

void* sub_0000000140851A30(void*);   // 0x00000001401C3BC0
// iblis: differs the debug build's source gives it this prototype
void* sub_0000000140851B90(UNIT*);   // 0x00000001401C3D70
// iblis: differs the debug build's source gives it this prototype
struct D2UnitStrc;
void STATLIST_MergeStatLists(D2UnitStrc*, D2UnitStrc*, int);   // 0x000000014020EEF0
static __forceinline void Call_STATLIST_MergeStatLists(UNIT* a0, UNIT* a1, int a2) { STATLIST_MergeStatLists((D2UnitStrc*)a0, (D2UnitStrc*)a1, a2); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
struct Unit_14023D4E0;
bool sub_000000014023D4E0(Unit_14023D4E0*);   // 0x000000014023D4E0
static __forceinline bool Call_sub_000000014023D4E0(void* a0) { return (bool)sub_000000014023D4E0((Unit_14023D4E0*)a0); }
int ITEMSIsA(UNIT*, int);   // 0x000000014022CD00
static __forceinline int sub_0000000140A4A4B0(void* a0) { return dbg_140A4A4B0::sub_0000000140A4A4B0((void*)a0); }
static __forceinline void* sub_0000000140A6C8B0(void* a0, int a1) { return (void*)dbg_140A6C8B0::sub_0000000140A6C8B0((void*)a0, a1); }
struct Unit;
struct Inventory;
Unit* sub_000000014023FBB0(Inventory*);   // 0x000000014023FBB0
static __forceinline void* Call_sub_000000014023FBB0(Object_140A6CA10* a0) { return (void*)sub_000000014023FBB0((Inventory*)a0); }

// 0x00000001401C3F50
bool sub_00000001401C3F50(unsigned char nArg1, UNIT* pArg2, int* pArg3, int* pArg4, void* pArg5, int* pArg6, int* pArg7, void* pArg8, void* pArg9, Fn_140851D60 pArg10, int nArg11, int nArg12)
{
    D2InventoryStrc* pLocal1 = Call_sub_0000000140236970(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\SkillDesc.cpp", 0x5C5);
    if (!pLocal1)
        return false;
    if (!Call_sub_000000014023D4E0(pArg2))
        return false;
    UNIT* pLocal2 = (UNIT*)sub_0000000140A6C8B0(pLocal1, 4);
    if (!sub_0000000140A4A4B0(pLocal2) || ITEMSIsA(pLocal2, 38))
        pLocal2 = nullptr;
    UNIT* pLocal3 = (UNIT*)sub_0000000140A6C8B0(pLocal1, 5);
    if (!sub_0000000140A4A4B0(pLocal3) || ITEMSIsA(pLocal3, 38))
        pLocal3 = nullptr;
    if (pLocal2 && pLocal3)
    {
        void* pLocal4 = sub_0000000140851A30(pArg2);
        if (pLocal4)
            pArg10(*(bool*)&nArg1, pArg2, pArg6, pArg7, pArg8, nArg11, nArg12, pArg9, 0, pLocal4);
        else
        {
            *pArg6 = 0;
            *pArg7 = 0;
        }
        pLocal4 = sub_0000000140851B90(pArg2);
        if (pLocal4)
            pArg10(*(bool*)&nArg1, pArg2, pArg3, pArg4, pArg5, nArg11, nArg12, pArg9, 0, pLocal4);
        else
        {
            *pArg3 = 0;
            *pArg4 = 0;
        }
    }
    else
    {
        UNIT* pLocal5 = (UNIT*)Call_sub_000000014023FBB0((Object_140A6CA10*)pLocal1);
        if (pLocal5 && sub_0000000140A4A4B0(pLocal5))
            Call_STATLIST_MergeStatLists(pArg2, pLocal5, 1);
        pArg10(*(bool*)&nArg1, pArg2, pArg3, pArg4, pArg5, nArg11, nArg12, pArg9, 0, nullptr);
    }
    return true;
}
