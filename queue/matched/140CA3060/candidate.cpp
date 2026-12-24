// Turns a setting on or off for the current entry: on adds its number to the set of its kind (after checking the table
// allows it there), off removes it.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_14011B190;
typedef void* (*AllocFn_14011B190)(Allocator_14011B190* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14011B190
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14011B190 pfnAlloc;             // 0x08
};
struct Allocator_14011B190
{
    AllocatorVtbl_14011B190* pVtbl;         // 0x00
};

struct Node_14011B190
{
    Node_14011B190* pNext;                  // +0x00
    unsigned char nKey;                             // +0x08
};
struct Table_14011B190
{
    unsigned long long nBucketCount;                // +0x00
    Node_14011B190** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Hash_14054D2D0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct HashSet_14011B190 : Table_14011B190
{
    struct InsertResult_14011B190 sub_000000014011B190(const unsigned char& nKeyRef);   // 0x000000014011B190
};
struct Iterator_14011B190
{
    Iterator_14011B190(Node_14011B190* pN, Node_14011B190** ppB, Node_14011B190** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_14011B190* pNode;                  // 0x00
    Node_14011B190** ppBucket;              // 0x08
    Node_14011B190** ppEnd;                 // 0x10
};
struct InsertResult_14011B190
{
    InsertResult_14011B190(const Iterator_14011B190& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14011B190 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_14011B190(unsigned char nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Entry_140CA3060
{
    unsigned char nId;                      // 0x00
    char unk0x01[0x7];
    bool bFirst;                            // 0x08
};
struct Record_140CA3060
{
    char unk0x00[0x8];
    bool bFirst;                            // 0x08
    char unk0x09[0x3];
};
struct DataTables_14009AA00
{
    char unk0x0000[0x1300];
    Record_140CA3060* pRecords;             // 0x1320
    int nRecords;                           // 0x1328
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
struct Settings_140CA3060
{
    char unk0x00[0x58];
    HashSet_14011B190 tFirst;               // 0x58
    char unk0x78[0x48];
    HashSet_14011B190 tSecond;              // 0xC0
};
struct Object_140CA3060
{
    char unk0x00[0x10];
    Entry_140CA3060* pEntry;                // 0x10
    char unk0x18[0x20];
    Settings_140CA3060* pSettings;          // 0x38
};

static __forceinline Record_140CA3060* GetRecord(int nId)
{
    if (nId == 0 || nId > g_0000000141D259F0->nRecords)
        return nullptr;
    return &g_0000000141D259F0->pRecords[nId];
}
static __forceinline void Erase(HashSet_14011B190* pSet, unsigned char nKey)
{
    // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (!pSet->ppBuckets)
        return;
    Node_14011B190** ppSlot = &pSet->ppBuckets[Hash_14011B190(nKey) & (pSet->nBucketCount - 1)];
    for (Node_14011B190* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_14011B190* pFound = *ppSlot;
    if (pFound)
    {
        Node_14011B190* pNext = pFound->pNext;
        sub_0000000140B3AC60()->Free(pFound);
        *ppSlot = pNext;
        --pSet->nSize;
    }
}

// 0x0000000140CA3060
void sub_0000000140CA3060(Object_140CA3060* pObject, bool bOn, long long u2_, long long u3_)
{
    Settings_140CA3060*& pSettings = *(Settings_140CA3060**)&u3_; pSettings = pObject->pSettings;
    if (!pSettings)
        return;
    Entry_140CA3060* pEntry = pObject->pEntry;
    if (!pEntry)
        return;
    if (bOn)
    {
        const unsigned char nId = pEntry->nId;
        if (pEntry->bFirst)
        {
            Record_140CA3060* pRecord = GetRecord(nId);
            if (pRecord && pRecord->bFirst)
                pSettings->tFirst.sub_000000014011B190(nId);
        }
        else
        {
            Record_140CA3060* pRecord = GetRecord(nId);
            if (!pRecord || !pRecord->bFirst)
                pSettings->tSecond.sub_000000014011B190(nId);
        }
    }
    else
    {
        Erase(pEntry->bFirst ? &pSettings->tFirst : &pSettings->tSecond, pEntry->nId);
    }
}
