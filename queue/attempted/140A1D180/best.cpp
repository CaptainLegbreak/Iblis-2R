struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Hash_1405BBDA0;
bool sub_0000000140A1E360(Hash_1405BBDA0* pHash);   // 0x0000000140A1E360

struct Coords_140A1D180
{
    short aValues[5];
};

struct Source_140A1D180
{
    char pad00[0x18];
    Coords_140A1D180 tCoords;               // 0x18
    unsigned char nKind;                    // 0x22
    char pad23[0x15];
    void* pOwner;                           // 0x38
};

struct InnerMap_140A1D180
{
    unsigned long long nBucketCount = 8;    // 0x00
    void** ppBuckets = nullptr;             // 0x08
    unsigned long long nSize = 0;           // 0x10
    float fMaxLoadFactor = 1.0f;            // 0x18
};

struct EntryData_140A1D180
{
    unsigned char nSlot;                    // 0x00
    unsigned char bDone;                    // 0x01
    Coords_140A1D180 tCoords;               // 0x02
    char pad0C[0x1B8 - 0x0C];
};

struct Entry_140A1D180
{
    unsigned char nKind{};                  // 0x00
    void* pOwner{};                         // 0x08
    EntryData_140A1D180 tData{};            // 0x10
    InnerMap_140A1D180 tMap{};              // 0x1C8
};

struct EntryNode_140A1D180
{
    EntryNode_140A1D180* pNext;             // 0x00
    Source_140A1D180* pKey;                 // 0x08
    Entry_140A1D180 tValue;                 // 0x10
};

struct EntryMap_140A1D180
{
    unsigned long long nBucketCount;        // 0x00
    EntryNode_140A1D180** ppBuckets;        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    char pad1C[0x30 - 0x1C];

    Entry_140A1D180& operator[](Source_140A1D180* pKey);
};

struct BlzIntHashTable;
void sub_0000000140A1E3E0_Rehash(EntryMap_140A1D180* pMap, unsigned long long nRequested);   // 0x0000000140A1E3E0

#include <new>

static __forceinline unsigned long long HashKey_140A1D180(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

inline Entry_140A1D180& EntryMap_140A1D180::operator[](Source_140A1D180* pKey)
{
    if (!ppBuckets)
        sub_0000000140A1E3E0_Rehash(this, nBucketCount);
    unsigned long long nHash = HashKey_140A1D180((unsigned long long)pKey);
    EntryNode_140A1D180** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    EntryNode_140A1D180** ppSlot = ppBucket;
    for (EntryNode_140A1D180* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (pKey == pNode->pKey)
            break;
        ppSlot = &pNode->pNext;
    }
    EntryNode_140A1D180* pNode = *ppSlot;
    if (!pNode)
    {
        pNode = (EntryNode_140A1D180*)sub_0000000140BB4BD0()->Allocate(sizeof(EntryNode_140A1D180), 0x10);
        pNode->pNext = *ppBucket;
        pNode->pKey = pKey;
        new (&pNode->tValue) Entry_140A1D180();
        *ppBucket = pNode;
        ++nSize;
        sub_0000000140A1E360((Hash_1405BBDA0*)this);
    }
    return pNode->tValue;
}

struct Tracker_140A1D180
{
    char pad00[0xD0];
    EntryMap_140A1D180 aMaps[1];            // 0xD0

    void Add(Source_140A1D180* pSource, unsigned char nSlot);
};

// Records a source in the slot's map, keeping its kind, owner and coordinates.
// 0x0000000140A1D180
void Tracker_140A1D180::Add(Source_140A1D180* pSource, unsigned char nSlot)
{
    Entry_140A1D180& tEntry = aMaps[nSlot][pSource];
    tEntry.pOwner = pSource->pOwner;
    tEntry.tData.nSlot = nSlot;
    tEntry.nKind = pSource->nKind;
    tEntry.tData.tCoords = pSource->tCoords;
    tEntry.tData.bDone = 0;
}
