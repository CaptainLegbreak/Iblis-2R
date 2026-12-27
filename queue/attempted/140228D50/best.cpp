// The Debug build's source for this function (Iblis-2R-Debug 0x140A45500) with the calls the Release build inlines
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
namespace dbg_140A3FCB0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x4E];
    unsigned short an56[1];                 // 0x56
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline unsigned short sub_0000000140A3FCB0(UNIT* hItem, int nArg2)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->an56[nArg2];
}
#undef BC_ASSERT
}
struct UNIT;

static __forceinline unsigned short sub_0000000140A3FCB0(UNIT* a0, int a1) { return (unsigned short)dbg_140A3FCB0::sub_0000000140A3FCB0((dbg_140A3FCB0::UNIT*)a0, a1); }
struct D2UnitStrc;
int sub_0000000140227820(D2UnitStrc*);   // 0x0000000140227820
static __forceinline int Call_sub_0000000140227820(void* a0) { return (int)sub_0000000140227820((D2UnitStrc*)a0); }

// 0x0000000140228D50
int sub_0000000140228D50(UNIT* pArg1, UNIT* pArg2)
{
    if (!pArg1 || !pArg2)
        return 0;
    int nLocal1 = Call_sub_0000000140227820(pArg1);
    int nLocal2 = Call_sub_0000000140227820(pArg2);
    switch (nLocal1)
    {
    case 18:
    case 22:
        return nLocal1 == nLocal2 && sub_0000000140A3FCB0(pArg1, 0) == sub_0000000140A3FCB0(pArg2, 0) ? 1 : 0;
    }
    return nLocal1 == nLocal2 ? 1 : 0;
    return 0;
}
