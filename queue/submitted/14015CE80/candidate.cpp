#include <new>
// 0x14015C400's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14015C400 {
struct Node_14015C400
{
    Node_14015C400* pNext;                    // 0x00
    int nValue;                        // 0x08
    int nId;                           // 0x0C
};

struct Map_14015C400
{
    unsigned long long nBuckets;       // 0x00
    Node_14015C400** ppBuckets;               // 0x08
};

struct Iterator_14015C400
{
    Node_14015C400* pNode;
    Node_14015C400** ppBucket;
    Node_14015C400** ppEnd;

    Iterator_14015C400(Map_14015C400* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            pNode = *ppBucket;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            if (pNode <= (Node_14015C400*)0)
                SkipEmpty();
        }
    }

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }

    void Next()
    {
        if (pNode > (Node_14015C400*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

extern Map_14015C400 g_00000001418FC798;   // 0x00000001418FC798
// iblis: differs the whole map; the other declarations name its first member, the bucket count


// Returns the value of the table entry with the given id, or -1.
// 0x000000014015C400
static __declspec(noinline) int sub_000000014015C400(int nId)
{
    for (Iterator_14015C400 it(&g_00000001418FC798); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->nValue;
    }
    return -1;
}
}
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Unit;
struct D2InventoryStrc
{
    int dwDebugMagicTag;                    // 0x00
    char pad04[0xC];
    Unit* pFirstItem;                       // 0x10
};
struct ItemInvData
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Unit* pNextItem;                        // 0x10
};
struct ItemData
{
    char pad00[0x18];
    int nFileIndex;                         // 0x18
    char pad1C[0x39];
    unsigned char nInvPage;                 // 0x55
    char pad56[0x4A];
    ItemInvData tInvData;                   // 0xA0
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    int nMode;                              // 0x00C
    ItemData* pItemData;                    // 0x010
    char pad018[0x10C];
    unsigned int flags;                     // 0x124
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970

struct Place_14015CE80
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Places_14015CE80
{
    Place_14015CE80* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Places_14015CE80() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Places_14015CE80()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pData);
    }
};
#pragma pack(push, 1)
struct Offer_14015CE80
{
    int nItemId;                            // 0x00
    int nFileIndex;                         // 0x04
    int nClassId;                           // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
    int n10;                                // 0x10
    unsigned char n14;                      // 0x14
    int n15;                                // 0x15

    Offer_14015CE80(int nId, int nFile, int nClass, unsigned short x, unsigned short y, int n) : nItemId(nId), nFileIndex(nFile), nClassId(nClass), nX(x), nY(y), n10(n), n14(0), n15(0) {}
};
#pragma pack(pop)
struct Offers_14015CE80;
void sub_00000001401602D0(Offers_14015CE80* pOffers, unsigned long long nCapacity);   // 0x00000001401602D0
// iblis: differs the array is under the name this unit gives it
struct Offers_14015CE80
{
    Offer_14015CE80* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Add(const int& nId, const int& nFile, const int& nClass, const unsigned short& nX, const unsigned short& nY, const int& n)
    {
        if (nSize == (nCapacity & 0x7FFFFFFFFFFFFFFFull))
            sub_00000001401602D0(this, (nCapacity & 0x7FFFFFFFFFFFFFFFull) + 1);
        new (pData + nSize) Offer_14015CE80(nId, nFile, nClass, nX, nY, n);
        ++nSize;
    }
};
// noalias (non-original): link-time code generation knew that this callee leaves the caller's locals and fields alone.
__declspec(noalias) bool sub_000000014015CA20(Places_14015CE80* pPlaces);   // 0x000000014015CA20
__forceinline int call_14015C400(int a0) { return (int)callee_14015C400::sub_000000014015C400(a0); }
void sub_000000014015C880(Unit* pItem, Offers_14015CE80* pOffers);   // 0x000000014015C880

inline Unit* GetFirstItem(const D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline unsigned char GetInvPage(Unit* pItem)
{
    if (pItem->dwUnitType != 4)
        return 255;
    ItemData* pData = pItem->pItemData;
    if (!pData)
        return 255;
    return pData->nInvPage;
}
inline ItemInvData* GetInvData(Unit* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    ItemData* pData = pItem->pItemData;
    if (!pData)
        return nullptr;
    return &pData->tInvData;
}
inline Unit* GetNextItem(Unit* pItem)
{
    if (!pItem)
        return nullptr;
    if (pItem->dwUnitType != 4)
        return nullptr;
    ItemInvData* pInvData = GetInvData(pItem);
    if (!pInvData)
        return nullptr;
    return pInvData->pNextItem;
}
inline int GetFileIndex(Unit* pItem) { return pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->nFileIndex : 0; }

// Lists the items that the player offers in a trade with the places they get; false when they do not fit.
// 0x000000014015CE80
bool sub_000000014015CE80(Offers_14015CE80* pOffers)
{
    Places_14015CE80 tPlaces;
    if (!sub_000000014015CA20(&tPlaces))
        return false;
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(GetPlayerData(sub_000000014006B290(g_PlayerIndex)));
    Place_14015CE80* pPlace = tPlaces.pData;
    for (Unit* pItem = GetFirstItem(pInventory); pItem; pItem = GetNextItem(pItem))
    {
        if (pItem->nMode || GetInvPage(pItem) != 1)
            continue;
        int nItemId = pItem->id;
        if (pItem->flags & 0x200000)
            nItemId = call_14015C400(nItemId);
        const int nNone = -1;
        const int nClassId = pItem->nClassId;
        const int nFileIndex = GetFileIndex(pItem);
        pOffers->Add(nItemId, nFileIndex, nClassId, pPlace->nX, pPlace->nY, nNone);
        ++pPlace;
        sub_000000014015C880(pItem, pOffers);
    }
    return true;
}
