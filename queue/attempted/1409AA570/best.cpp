struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Hash_14054D2D0;
bool sub_00000001409AB750(Hash_14054D2D0* pHash);   // 0x00000001409AB750

struct Coords_1409AA570
{
    short aValues[5];
};

struct Source_1409AA570
{
    char pad00[0x18];
    Coords_1409AA570 tCoords;               // 0x18
    unsigned char nKind;                    // 0x22
    char pad23[0x15];
    void* pOwner;                           // 0x38
};

struct InnerMap_1409AA570
{
    unsigned long long nBucketCount = 8;    // 0x00
    void** ppBuckets = nullptr;             // 0x08
    unsigned long long nSize = 0;           // 0x10
    float fMaxLoadFactor = 1.0f;            // 0x18
};

struct EntryData_1409AA570
{
    unsigned char nSlot;                    // 0x00
    unsigned char bDone;                    // 0x01
    Coords_1409AA570 tCoords;               // 0x02
    char pad0C[0x1B8 - 0x0C];
};

struct Entry_1409AA570
{
    unsigned char nKind{};                  // 0x00
    void* pOwner{};                         // 0x08
    EntryData_1409AA570 tData{};            // 0x10
    InnerMap_1409AA570 tMap{};              // 0x1C8
};

struct EntryNode_1409AA570
{
    EntryNode_1409AA570* pNext;             // 0x00
    Source_1409AA570* pKey;                 // 0x08
    Entry_1409AA570 tValue;                 // 0x10
};

struct EntryMap_1409AA570
{
    unsigned long long nBucketCount;        // 0x00
    EntryNode_1409AA570** ppBuckets;        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    char pad1C[0x30 - 0x1C];

    Entry_1409AA570& operator[](Source_1409AA570* pKey);
};

struct BlzIntHashTable;
void sub_00000001409AB7D0_Rehash(EntryMap_1409AA570* pMap, unsigned long long nRequested);   // 0x00000001409AB7D0

#include <new>

static __forceinline unsigned long long HashKey_1409AA570(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline Entry_1409AA570& EntryMap_1409AA570::operator[](Source_1409AA570* pKey)
{
    if (!ppBuckets)
        sub_00000001409AB7D0_Rehash(this, nBucketCount);
    unsigned long long nHash = HashKey_1409AA570((unsigned long long)pKey);
    EntryNode_1409AA570** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    EntryNode_1409AA570** ppSlot = ppBucket;
    for (EntryNode_1409AA570* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (pKey == pNode->pKey)
            break;
        ppSlot = &pNode->pNext;
    }
    EntryNode_1409AA570* pNode = *ppSlot;
    if (!pNode)
    {
        pNode = (EntryNode_1409AA570*)sub_0000000140B3AC60()->Allocate(sizeof(EntryNode_1409AA570), 0x10);
        pNode->pNext = *ppBucket;
        pNode->pKey = pKey;
        new (&pNode->tValue) Entry_1409AA570();
        *ppBucket = pNode;
        ++nSize;
        sub_00000001409AB750((Hash_14054D2D0*)this);
    }
    return pNode->tValue;
}

struct Tracker_1409AA570
{
    char pad00[0xD0];
    EntryMap_1409AA570 aMaps[1];            // 0xD0

    void Add(Source_1409AA570* pSource, unsigned char nSlot);
};

// Records a source in the slot's map, keeping its kind, owner and coordinates.
// 0x00000001409AA570
void Tracker_1409AA570::Add(Source_1409AA570* pSource, unsigned char nSlot)
{
    Entry_1409AA570& tEntry = aMaps[nSlot][pSource];
    tEntry.pOwner = pSource->pOwner;
    tEntry.tData.nSlot = nSlot;
    tEntry.nKind = pSource->nKind;
    tEntry.tData.tCoords = pSource->tCoords;
    tEntry.tData.bDone = 0;
}
