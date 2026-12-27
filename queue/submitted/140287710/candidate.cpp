// The Debug build's source for this function (Iblis-2R-Debug 0x140B206D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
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
namespace dbg_1409F4D40 {
#define BC_ASSERT(...) ((void)0)
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct UNIT { unsigned char pad0000[0x28]; D2SeedStrc pSeed; };
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return &hUnit->pSeed;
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
namespace dbg_140A3F4C0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2SeedStrc;
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x4];
    unsigned char n08;                      // 0x08
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline D2SeedStrc* ITEMS_GetItemSeed(UNIT* hItem)
{
    D2_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return nullptr;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return nullptr;
    return (D2SeedStrc*)(&ptItemData->n08);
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
namespace dbg_140A406E0 {
struct UNIT;

static __forceinline int ITEMSDataTestFlagsDebug(UNIT* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }

static __forceinline bool sub_0000000140A406E0(void* pArg1)
{
    return ITEMSDataTestFlagsDebug((UNIT*)pArg1, (int)0x80000000, 0xAA2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp") ? true : false;
}

}
namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
    return pArg1->n00;
}

}
namespace dbg_140491090 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_0000000140491090(D2SeedStrc* pArg1, int nArg2)
{
    if (nArg2 <= 0)
        return 0;
    if (nArg2 & nArg2 - 1)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    else
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
}

}
namespace dbg_140A20210 {
static __forceinline int sub_0000000140491090(void* a0, unsigned int a1) { return (int)dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, (int)a1); }

static __forceinline int sub_0000000140A20210(void* pArg1, int nArg2)
{
    return (int)sub_0000000140491090(pArg1, nArg2);
}

}
namespace dbg_140AED7D0 {
static __forceinline int sub_0000000140A20210(void* a0, int a1) { return (int)dbg_140A20210::sub_0000000140A20210((void*)a0, a1); }

static __forceinline int sub_0000000140AED7D0(void* pArg1, int nArg2, int nArg3)
{
    if (nArg2 >= nArg3)
    {
        return nArg2;
    }
    return sub_0000000140A20210(pArg1, nArg3 - nArg2 + 1) + nArg2;
}

}
struct D2SeedStrc;
struct UNIT;

extern int g_0000000149E92AF0;
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline D2SeedStrc* ITEMS_GetItemSeed(UNIT* a0) { return (D2SeedStrc*)dbg_140A3F4C0::ITEMS_GetItemSeed((dbg_140A3F4C0::UNIT*)a0); }
static __forceinline int ITEMSDataTestFlagsDebug(UNIT* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
static __forceinline bool sub_0000000140A406E0(void* a0) { return dbg_140A406E0::sub_0000000140A406E0((void*)a0); }
static __forceinline int sub_0000000140AED7D0(void* a0, int a1, int a2) { return dbg_140AED7D0::sub_0000000140AED7D0((void*)a0, a1, a2); }

// 0x0000000140287710
int sub_0000000140287710(void* pArg1, int nArg2, int nArg3)
{
    if (nArg2 == nArg3)
    {
        return nArg2;
    }
    if (nArg3 < nArg2)
    {
        int nLocal1 = nArg3;
        nArg3 = nArg2;
        nArg2 = nLocal1;
    }
    if (g_0000000149E92AF0)
    {
        if (nArg3 > 0)
        {

        }
        else
        {

        }
    }
    if (UnitGetType((UNIT*)pArg1) == 4)
    {
        if (sub_0000000140A406E0(pArg1) && ITEMSDataTestFlagsDebug((UNIT*)pArg1, 0x10000000, 0x8C6, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\ItemMods.cpp"))
        {
            return nArg3;
        }
        else
        {
            if (sub_0000000140A406E0(pArg1))
            {
                return nArg2;
            }
            else
            {
                return sub_0000000140AED7D0(ITEMS_GetItemSeed((UNIT*)pArg1), nArg2, nArg3);
            }
        }
    }
    else
    {
        return sub_0000000140AED7D0(UNITS_GetSeed((UNIT*)pArg1), nArg2, nArg3);
    }
}
