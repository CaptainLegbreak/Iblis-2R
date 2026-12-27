// The Debug build's source for this function (Iblis-2R-Debug 0x140DDB3A0) with the calls the Release build inlines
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
namespace dbg_140A3F3F0 {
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

static __forceinline void sub_0000000140A3F3F0(UNIT* hItem, unsigned char nArg2)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return;
    ptItemData->n5C = nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140A40250 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ItemData;
struct UNIT;
struct Object_140A40250;
struct Object_140A40250
{
    char _unk0x00[0x18];
    int n20;                            // 0x20
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline void ItemSetFlags(void* pArg1, int nArg2, int nArg3)
{
    BC_ASSERT_TEXT(pArg1 && UnitGetType((UNIT*)pArg1) == 4, "hItem && UnitGetType(hItem) == UNIT_ITEM");
    if (!pArg1 || UnitGetType((UNIT*)pArg1) != 4)
    {
        return;
    }
    Object_140A40250* ptItemData = (Object_140A40250*)UnitGetItemData((UNIT*)pArg1);
    BC_ASSERT_TEXT(ptItemData, "ptItemData");
    if (!ptItemData)
    {
        return;
    }
    int nLocal3;
    if (nArg3)
    {
        int nLocal2 = ptItemData->n20 | nArg2;
        ptItemData->n20 = nLocal2;
        nLocal3 = nLocal2;
        return;
    }
    nLocal3 = (ptItemData->n20 &= ~nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A40500 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ItemData;
struct UNIT;
struct Object_140A40500;
struct Object_140A40500
{
    char _unk0x00[0x14];
    int n1C;                                // 0x1C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline void sub_0000000140A40500(void* pArg1, int nArg2, int nArg3)
{
    BC_ASSERT_TEXT(pArg1 && UnitGetType((UNIT*)pArg1) == 4, "hItem && UnitGetType(hItem) == UNIT_ITEM");
    if (!pArg1 || UnitGetType((UNIT*)pArg1) != 4)
    {
        return;
    }
    Object_140A40500* ptItemData = (Object_140A40500*)UnitGetItemData((UNIT*)pArg1);
    BC_ASSERT_TEXT(ptItemData, "ptItemData");
    if (!ptItemData)
    {
        return;
    }
    int nLocal3;
    if (nArg3)
    {
        int nLocal2 = ptItemData->n1C | nArg2;
        ptItemData->n1C = nLocal2;
        nLocal3 = nLocal2;
        return;
    }
    nLocal3 = (ptItemData->n1C &= ~nArg2);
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
    unsigned char n5D;                      // 0x5D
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
struct Object_140DDB3A0;
struct UNIT;
struct Object_140DDB3A0
{
    UNIT* p00;                              // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    unsigned char n14;                      // 0x14
    char _unk0x15[0x3];
    unsigned char n18;                      // 0x18
    char _unk0x19[0x3];
    unsigned short n1C;                     // 0x1C
    unsigned short n1E;                     // 0x1E
};
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                         // 0x0C
};

struct D2UnitStrc;
void sub_0000000140237520(D2UnitStrc*, int);   // 0x0000000140237520
static __forceinline void Call_sub_0000000140237520(void* a0, int a1) { sub_0000000140237520((D2UnitStrc*)a0, a1); }
struct D2UnitStrc;
void sub_0000000140237590(D2UnitStrc*, int);   // 0x0000000140237590
static __forceinline void Call_sub_0000000140237590(void* a0, int a1) { sub_0000000140237590((D2UnitStrc*)a0, a1); }
static __forceinline void sub_0000000140A3F3F0(void* a0, unsigned char a1) { dbg_140A3F3F0::sub_0000000140A3F3F0((dbg_140A3F3F0::UNIT*)a0, (unsigned char)a1); }
static __forceinline void sub_0000000140A40250(UNIT* a0, int a1, int a2) { dbg_140A40250::ItemSetFlags((void*)a0, a1, a2); }
static __forceinline void sub_0000000140A40500(void* a0, int a1, int a2) { dbg_140A40500::sub_0000000140A40500((void*)a0, a1, a2); }
static __forceinline void sub_0000000140A43DE0(void* a0, unsigned char a1) { dbg_140A43DE0::sub_0000000140A43DE0((dbg_140A43DE0::UNIT*)a0, (unsigned char)a1); }

// 0x0000000140347770
void sub_0000000140347770(Object_140DDB3A0* pArg1)
{
    sub_0000000140A40250(pArg1->p00, -1, 0);
    sub_0000000140A40500(pArg1->p00, -1, 0);
    sub_0000000140A40250(pArg1->p00, pArg1->n08, 1);
    sub_0000000140A40500(pArg1->p00, pArg1->n0C, 1);
    pArg1->p00->dwAnimMode = pArg1->n10;
    sub_0000000140A43DE0(pArg1->p00, pArg1->n14);
    sub_0000000140A3F3F0(pArg1->p00, pArg1->n18);
    Call_sub_0000000140237520(pArg1->p00, pArg1->n1C);
    Call_sub_0000000140237590(pArg1->p00, pArg1->n1E);
}
