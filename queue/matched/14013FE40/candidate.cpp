#include <atomic>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14006B290
{

struct UnitHashTable_140067470;
struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

// The player in one of the eight places, or null when the place is empty.
// 0x000000014006B290
static __declspec(noinline) Unit* sub_000000014006B290(unsigned int nPlace)
{
    if (nPlace >= 8)
        return nullptr;
    const int nUnitId = g_0000000141C79000[nPlace];
    if (nUnitId == -1)
        return nullptr;
    return sub_0000000140067470(g_0000000141DCF310, nUnitId & 0x7F, nUnitId, 0);
}

template<class A0> __forceinline Unit* Call(A0&& a0)
{
    return sub_000000014006B290((unsigned int)a0);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140236970
{

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// Reconstructed game control block: two reserved slots precede destroy/delete.
// Atomic counters retain the observed increment-if-live and acq_rel release behavior.
struct RefCount_140236970
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                        // 0x08
    std::atomic<long> nWeaks;                       // 0x0C
};

struct Unit_140236970
{
    char pad00[0x90];
    void* pDefault;                             // 0x90
    void* pObject;                              // 0x98
    RefCount_140236970* pRep;                   // 0xA0
};

inline bool IncrementIfNonZero_140236970(RefCount_140236970* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses.load(std::memory_order_relaxed);
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&pRep->nUses), nCount + 1, nCount) != nCount);
    return true;
}

inline void Release_140236970(RefCount_140236970* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct Ref_140236970
{
    void* pObject;                              // 0x00
    RefCount_140236970* pRep;                   // 0x08

    ~Ref_140236970()
    {
        if (pRep)
            Release_140236970(pRep);
    }
};

struct Unit;

// 0x0000000140236970
static __declspec(noinline) void* sub_0000000140236970(Unit* pUnitArg)
{
    Unit_140236970* pUnit = (Unit_140236970*)pUnitArg;
    Ref_140236970 tRef;
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_140236970(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->pDefault;
}

template<class A0> __forceinline void* Call(A0&& a0)
{
    return sub_0000000140236970((Unit*)a0);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1400932B0
{

struct Flag_1400932B0
{
    char unk0x00[0x10];
    bool* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) bool sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

template<class A0, class A1> __forceinline unsigned char Call(A0&& a0, A1&& a1)
{
    return sub_00000001400932B0((const Map_1400932B0*)a0, (unsigned long long)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1405531B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_140A6A060 {
struct Object_140A6A060;
struct Object_140A6A060
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned short n08;                 // 0x08
    unsigned short n0A;                 // 0x0A
    int n0C;                            // 0x0C
};

static __forceinline void* sub_0000000140A6A060(Object_140A6A060* pArg1, int nArg2)
{
    pArg1->n00 = 1;
    pArg1->n04 = 255;
    pArg1->n08 = *(unsigned short*)&nArg2;
    pArg1->n0A = 0;
    pArg1->n0C = nArg2;
    return pArg1;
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
namespace dbg_140A6B450 {
#define BC_ASSERT(...) ((void)0)
static __forceinline void* ItemGetInvDataEx(void* a0, void* a1, int a2) { return (void*)dbg_140A73050::ItemGetInvDataEx((dbg_140A73050::UNIT*)a0, (void*)a1, a2); }

static __forceinline int INVENTORYHasItemTest(void* hInventory, void* pArg2)
{
    BC_ASSERT(hInventory);
    if (!hInventory)
        return 0;
    void** pInvData = (void**)ItemGetInvDataEx(pArg2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 617);
    BC_ASSERT(pInvData);
    if (!pInvData)
        return 0;
    if (*pInvData != hInventory)
        return 0;
    return 1;
}
#undef BC_ASSERT
}
namespace dbg_140A6B520 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int INVENTORYHasItemTest(void* a0, void* a1) { return dbg_140A6B450::INVENTORYHasItemTest((void*)a0, (void*)a1); }
struct D2UnitStrc;
int INVENTORY_RemoveItem(D2UnitStrc*);   // 0x000000014023DD50
static __forceinline int Call_INVENTORY_RemoveItem(void* a0, void* a1, int a2) { return (int)INVENTORY_RemoveItem((D2UnitStrc*)a0); }

static __forceinline void* sub_0000000140A6B520(void* hInventory, UNIT* hItem)
{
    BC_ASSERT(hInventory);
    if (!hInventory)
        return nullptr;
    BC_ASSERT(hItem);
    BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return nullptr;
    if (!INVENTORYHasItemTest(hInventory, hItem))
        return nullptr;
    Call_INVENTORY_RemoveItem(hItem, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 654);
    return hItem;
}
#undef BC_ASSERT
}
namespace dbg_14158F860 {
#define BC_ASSERT(...) ((void)0)
struct SChannelSsl;

extern void* g_0000000141E076B0;   // 0x0000000141E076B0

static __forceinline SChannelSsl* sub_000000014158F860()
{
    BC_ASSERT((*(SChannelSsl**)&g_0000000141E076B0));
    return (*(SChannelSsl**)&g_0000000141E076B0);
}
#undef BC_ASSERT
}
struct D2InventoryStrc;
struct Object_1405531B0;
struct Object_1405531B0_1;
struct Object_1405531B0_2;
struct Object_1405531B0_3;
struct Object_1406A5900_Arg4;
struct UNIT;
struct Unk_14010F420_UI;
struct Object_1406A5900_Arg4
{
    char _unk0x00[0x10];
};
struct Object_1405531B0_3
{
    void* _unk0x00[2];
};
struct Object_1405531B0_2
{
    void* _unk0x00[2];
};
struct Object_1405531B0_1
{
    void* _unk0x00[2];
};
struct Object_1405531B0
{
    void* _unk0x00[2];
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
static __forceinline Unit* Ask_sub_000000014006B290(unsigned int a0) { return (Unit*)::Known_14006B290::Call(a0); }
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)Ask_sub_000000014006B290((unsigned int)a0); }
struct Map_1400932B0;
static __forceinline bool Ask_sub_00000001400932B0(Map_1400932B0 const* a0, unsigned long long a1) { return (bool)::Known_1400932B0::Call(a0, a1); }
static __forceinline bool Call_sub_00000001400932B0(void* a0, void* a1) { return (bool)Ask_sub_00000001400932B0((Map_1400932B0 const*)a0, (unsigned long long)(unsigned long long)a1); }
void* sub_00000001400DCEF0(void*, void*, void*);   // 0x00000001400DCEF0
// iblis: differs the debug build's source gives it this prototype
bool sub_000000014015D510(void*, void*, void*, Object_1406A5900_Arg4);   // 0x000000014015D510
// iblis: differs the debug build's source gives it this prototype
struct Unit;
static __forceinline void* Ask_sub_0000000140236970(Unit* a0) { return (void*)::Known_140236970::Call(a0); }
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)Ask_sub_0000000140236970((Unit*)a0); }
static __forceinline void* sub_0000000140A6A060(void* a0, unsigned int a1) { return (void*)dbg_140A6A060::sub_0000000140A6A060((dbg_140A6A060::Object_140A6A060*)a0, (int)a1); }
static __forceinline void* sub_0000000140A6B520(void* a0, UNIT* a1) { return (void*)dbg_140A6B520::sub_0000000140A6B520((void*)a0, (dbg_140A6B520::UNIT*)a1); }
static __forceinline Unk_14010F420_UI* GetPropertyStore() { return (Unk_14010F420_UI*)dbg_14158F860::sub_000000014158F860(); }

// 0x000000014013FE40
void sub_000000014013FE40(UNIT* pArg1, UNIT* pArg2, UNIT* pArg3, UNIT* pArg4)
{
    UNIT* pLocal1 = Call_sub_000000014006B290(sub_0000000140367E00());
    if (!pLocal1)
        return;
    D2InventoryStrc* pLocal2 = Call_sub_0000000140236970(pLocal1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\InventoryItemManager.cpp", 0x841);
    if (!pLocal2)
        return;
    if (pArg1)
        sub_0000000140A6B520(pLocal2, pArg1);
    if (pArg2)
        sub_0000000140A6B520(pLocal2, pArg2);
    if (pArg3)
        sub_0000000140A6B520(pLocal2, pArg3);
    if (pArg4)
        sub_0000000140A6B520(pLocal2, pArg4);
    if (pArg1)
    {
        Object_1405531B0 tLocal3;
        sub_000000014015D510(pLocal1, pLocal2, pArg1, *(Object_1406A5900_Arg4*)sub_0000000140A6A060(&tLocal3, 12));
    }
    if (pArg2)
    {
        Object_1405531B0_1 tLocal4;
        sub_000000014015D510(pLocal1, pLocal2, pArg2, *(Object_1406A5900_Arg4*)sub_0000000140A6A060(&tLocal4, 5));
    }
    if (pArg3)
    {
        Object_1405531B0_2 tLocal5;
        sub_000000014015D510(pLocal1, pLocal2, pArg3, *(Object_1406A5900_Arg4*)sub_0000000140A6A060(&tLocal5, 11));
    }
    if (pArg4)
    {
        Object_1405531B0_3 tLocal6;
        sub_000000014015D510(pLocal1, pLocal2, pArg4, *(Object_1406A5900_Arg4*)sub_0000000140A6A060(&tLocal6, 4));
    }
    Unk_14010F420_UI* pLocal7 = GetPropertyStore();
    bool bLocal8 = Call_sub_00000001400932B0(pLocal7, (void*)-948060985116032494LL);
    Unk_14010F420_UI* pLocal9 = GetPropertyStore();
    unsigned char nLocal10 = !bLocal8 ? true : false;
    sub_00000001400DCEF0(pLocal9, (void*)-948060985116032494LL, &nLocal10);
}
