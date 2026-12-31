#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// The unit's inventory, as 0x0000000140236970 finds it; the link put that function into one of the two places here.
struct RefCount_140236970
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};
struct Inventory;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char unk0x0C[0x90 - 0x0C];
    Inventory* tInventory;                   // 0x90
    Inventory* pObject;                     // 0x98
    RefCount_140236970* pInventoryRep;      // 0xA0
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
    Inventory* pObject;                     // 0x00
    RefCount_140236970* pRep;               // 0x08

    ~Ref_140236970()
    {
        if (pRep)
            Release_140236970(pRep);
    }
};
// A reference that doesn't keep its object, as the unit holds one at +0x98.
struct WeakRef
{
    Inventory* pObject;                     // 0x00
    RefCount_140236970* pRep;               // 0x08
};
inline Ref_140236970 Lock(const WeakRef& w)
{
    Ref_140236970 tRef;
    tRef.pObject = nullptr;
    tRef.pRep = w.pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_140236970(tRef.pRep))
            tRef.pObject = w.pObject;
        else
            tRef.pRep = nullptr;
    }
    return tRef;
}
__forceinline Inventory* GetInventory(D2UnitStrc* pUnit)
{
    Ref_140236970 tRef = Lock(*(const WeakRef*)&pUnit->pObject);
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->tInventory;
}
struct Unit;
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970

struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_BeltGridInfo;   // 0x00000001418A6938
struct Inventory
{
    unsigned int signature;               // 0x00
};
Grid* INVENTORY_GetGrid(Inventory* inventory, unsigned long long index, const Info* info);   // 0x000000014023E110

// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition_14030D630
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C

    // On the cursor.
    ItemPosition_14030D630()
    {
        nMode = 4;
        nPage = 0xFF;
        nX = 0;
        nY = 0;
        nBodyLoc = 0;
    }
    // In a slot of the belt.
    explicit ItemPosition_14030D630(unsigned short nSlot)
    {
        nMode = 2;
        nPage = 0xFF;
        nX = nSlot;
        nY = 0;
        nBodyLoc = 0;
    }
};
inline D2UnitStrc* INVENTORY_GetBeltItem(Inventory* pInventory, int nSlot)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 1, (const Info*)&g_BeltGridInfo);
    if (!pGrid)
        return nullptr;
    if (nSlot < 0 || nSlot >= 16)
        return nullptr;
    return pGrid->slots[nSlot];
}
#pragma pack(push, 1)
struct BeltMove_14030D630
{
    int nItemId;                            // 0x00
    unsigned char nFrom;                    // 0x04
    unsigned char nTo;                      // 0x05
};
// A client's word for an item taken out of its belt and the ones above it that fall down.
struct BeltPacket_14030D630
{
    unsigned char nHeader;                  // 0x00
    int nItemId;                            // 0x01
    char unk0x05[9];
    unsigned char nSlot;                    // 0x0E
    BeltMove_14030D630 aMoves[3];           // 0x0F
};
#pragma pack(pop)

// Why pCount is __restrict: nothing else the function reads or writes can overlap the count. The function has one call,
// 0x14030A713 in 0x14030A5B0, and its address is taken nowhere in the image. That call passes separate locals of the caller's own
// stack frame: the count at rbp-0x80 (8 bytes), the ids at rbp-0x78 (0x10 bytes), the places at rbp-0x60 and at
// rbp+0x10 (0x40 bytes each); the packet is a local too, at rbp-0x20. Nobody was given
// the count's address before the call. The player comes to the caller from outside, so it lies outside its frame, and so do the
// inventory and its reference count.
// Reads and checks such a message: the items, where they lie and where they go, and how many.
// 0x000000014030D630
bool sub_000000014030D630(D2UnitStrc* pPlayer, const BeltPacket_14030D630* pPacket, unsigned long long* __restrict pCount, int* pItemIds, ItemPosition_14030D630* pFrom, ItemPosition_14030D630* pTo)
{
    pItemIds[0] = pPacket->nItemId;
    const ItemPosition_14030D630& tFirst = ItemPosition_14030D630(pPacket->nSlot);
    pFrom[0] = tFirst;
    const ItemPosition_14030D630& tCursor = ItemPosition_14030D630();
    pTo[0] = tCursor;
    if (pPacket->nSlot >= 16)
        return false;
    int nFree = pPacket->nSlot % 4;
    while (nFree < pPacket->nSlot)
    {
        if (!INVENTORY_GetBeltItem(GetInventory(pPlayer), nFree))
            break;
        nFree += 4;
    }
    for (int nSlot = nFree; nSlot < 16; nSlot += 4)
    {
        if (nSlot == pPacket->nSlot)
            continue;
        D2UnitStrc* pItem = INVENTORY_GetBeltItem((Inventory*)sub_0000000140236970((Unit*)pPlayer), nSlot);
        if (!pItem)
            continue;
        if (pItem->id != pPacket->aMoves[*pCount].nItemId || nSlot != pPacket->aMoves[*pCount].nFrom || nFree + *pCount * 4 != pPacket->aMoves[*pCount].nTo)
            return false;
        pItemIds[*pCount + 1] = pPacket->aMoves[*pCount].nItemId;
        pFrom[*pCount + 1] = ItemPosition_14030D630(pPacket->aMoves[*pCount].nFrom);
        pTo[*pCount + 1] = ItemPosition_14030D630(pPacket->aMoves[*pCount].nTo);
        ++*pCount;
    }
    for (unsigned long long i = *pCount; i < 3; ++i)
    {
        if (pPacket->aMoves[i].nItemId != -1 || pPacket->aMoves[i].nFrom || pPacket->aMoves[i].nTo)
            return false;
    }
    ++*pCount;
    return true;
}
