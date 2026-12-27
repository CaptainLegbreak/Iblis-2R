#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14032BC10
{

// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

template<class A0, class A1, class A2> __forceinline D2UnitStrc** Call(A0&& a0, A1&& a1, A2&& a2)
{
    return sub_000000014032BC10((int)a0, (D2GameStrc*)a1, (unsigned int)a2);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140C64BC0) with the calls the Release build inlines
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
namespace dbg_140A40430 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x14];
    int n1C;                                // 0x14
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int sub_0000000140A40430(UNIT* hItem, int nArg2)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->n1C & nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140C99C80 {
#define BC_ASSERT(...) ((void)0)
struct Object_140C99C80;
struct Object_140C9ED20;
struct Object_140C99C80
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    char _unk0x0C[0x14C];
    Object_140C99C80* p158;                 // 0x158
};
struct Object_140C9ED20
{
    char _unk0x00[0x3638];
    unsigned char n3638;                    // 0x3638
};

struct D2UnitStrc;
struct D2GameStrc;
static __forceinline D2UnitStrc** Ask_sub_000000014032BC10(int a0, D2GameStrc* a1, unsigned int a2) { return (D2UnitStrc**)::Known_14032BC10::Call(a0, a1, a2); }
static __forceinline void* Call_sub_000000014032BC10(int a0, Object_140C9ED20* a1, int a2) { return (void*)Ask_sub_000000014032BC10(a0, (D2GameStrc*)a1, (unsigned int)a2); }

static __forceinline void* SUNIT_GetServerUnit(Object_140C9ED20* ptGame, int nArg2, int nArg3)
{
    D2_ASSERT(ptGame);
    Object_140C99C80** pLocal1;
    if (nArg2 == 5)
        pLocal1 = (Object_140C99C80**)(&ptGame->n3638);
    else
        pLocal1 = (Object_140C99C80**)Call_sub_000000014032BC10(nArg2, ptGame, nArg3);
    if (!pLocal1)
        return nullptr;
    Object_140C99C80* pLocal2 = *pLocal1;
    while (pLocal2)
    {
        if (pLocal2->n08 == nArg3)
            return pLocal2;
        pLocal2 = pLocal2->p158;
    }
    return nullptr;
}
#undef BC_ASSERT
}
struct Object_140C9ED20;
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int ITEMSDataTestFlagsDebug(UNIT* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
static __forceinline int sub_0000000140A40430(UNIT* a0, int a1) { return dbg_140A40430::sub_0000000140A40430((dbg_140A40430::UNIT*)a0, a1); }
static __forceinline void* SUNIT_GetServerUnit(Object_140C9ED20* a0, int a1, int a2) { return (void*)dbg_140C99C80::SUNIT_GetServerUnit((dbg_140C99C80::Object_140C9ED20*)a0, a1, a2); }

// 0x00000001402D4C00
int sub_00000001402D4C00(void* pArg1, int nArg2, void* pArg3, void* pArg4)
{
    void* pLocal1 = SUNIT_GetServerUnit((Object_140C9ED20*)pArg1, 4, nArg2);
    if (!pLocal1)
    {
        return 1;
    }
    if (UnitGetType((UNIT*)pLocal1) != 4)
    {
        return 1;
    }
    if (sub_0000000140A40430((UNIT*)pLocal1, 1))
    {
        return 1;
    }
    if (ITEMSDataTestFlagsDebug((UNIT*)pLocal1, 32, 0xA1B, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp"))
    {
        return 1;
    }
    return 0;
}
