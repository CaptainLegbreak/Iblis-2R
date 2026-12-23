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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1401405B0;
typedef void* (*AllocFn_1401405B0)(Allocator_1401405B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1401405B0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1401405B0 pfnAlloc;             // 0x08
};
struct Allocator_1401405B0
{
    AllocatorVtbl_1401405B0* pVtbl;         // 0x00
};

struct Node_1401405B0
{
    Node_1401405B0* pNext;                  // +0x00
    unsigned char nKey;                             // +0x08
};
struct Table_1401405B0
{
    unsigned long long nBucketCount;                // +0x00
    Node_1401405B0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Hash_1405BBDA0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct HashSet_1401405B0 : Table_1401405B0
{
    struct InsertResult_1401405B0 sub_00000001401405B0(const unsigned char& nKeyRef);   // 0x00000001401405B0
};
struct Iterator_1401405B0
{
    Iterator_1401405B0(Node_1401405B0* pN, Node_1401405B0** ppB, Node_1401405B0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_1401405B0* pNode;                  // 0x00
    Node_1401405B0** ppBucket;              // 0x08
    Node_1401405B0** ppEnd;                 // 0x10
};
struct InsertResult_1401405B0
{
    InsertResult_1401405B0(const Iterator_1401405B0& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1401405B0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_1401405B0(unsigned char nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Entry_140D25C70
{
    unsigned char nId;                      // 0x00
    char unk0x01[0x7];
    bool bFirst;                            // 0x08
};
struct Record_140D25C70
{
    char unk0x00[0x8];
    bool bFirst;                            // 0x08
    char unk0x09[0x3];
};
struct DataTables_1400AB780
{
    char unk0x0000[0x1320];
    Record_140D25C70* pRecords;             // 0x1320
    int nRecords;                           // 0x1328
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
// iblis: differs this unit names the members it uses, at other offsets than the first user
struct Settings_140D25C70
{
    char unk0x00[0x58];
    HashSet_1401405B0 tFirst;               // 0x58
    char unk0x78[0x48];
    HashSet_1401405B0 tSecond;              // 0xC0
};
struct Object_140D25C70
{
    char unk0x00[0x10];
    Entry_140D25C70* pEntry;                // 0x10
    char unk0x18[0x20];
    Settings_140D25C70* pSettings;          // 0x38
};

static __forceinline Record_140D25C70* GetRecord(int nId)
{
    if (nId == 0 || nId > g_0000000141E14C70->nRecords)
        return nullptr;
    return &g_0000000141E14C70->pRecords[nId];
}
static __forceinline void Erase(HashSet_1401405B0* pSet, unsigned char nKey)
{
    // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (!pSet->ppBuckets)
        return;
    Node_1401405B0** ppSlot = &pSet->ppBuckets[Hash_1401405B0(nKey) & (pSet->nBucketCount - 1)];
    for (Node_1401405B0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_1401405B0* pFound = *ppSlot;
    if (pFound)
    {
        Node_1401405B0* pNext = pFound->pNext;
        sub_0000000140BB4BD0()->Free(pFound);
        *ppSlot = pNext;
        --pSet->nSize;
    }
}

// 0x0000000140D25C70
void sub_0000000140D25C70(Object_140D25C70* pObject, bool bOn, long long u2_, long long u3_)
{
    Settings_140D25C70*& pSettings = *(Settings_140D25C70**)&u3_; pSettings = pObject->pSettings;
    if (!pSettings)
        return;
    Entry_140D25C70* pEntry = pObject->pEntry;
    if (!pEntry)
        return;
    if (bOn)
    {
        const unsigned char nId = pEntry->nId;
        if (pEntry->bFirst)
        {
            Record_140D25C70* pRecord = GetRecord(nId);
            if (pRecord && pRecord->bFirst)
                pSettings->tFirst.sub_00000001401405B0(nId);
        }
        else
        {
            Record_140D25C70* pRecord = GetRecord(nId);
            if (!pRecord || !pRecord->bFirst)
                pSettings->tSecond.sub_00000001401405B0(nId);
        }
    }
    else
    {
        Erase(pEntry->bFirst ? &pSettings->tFirst : &pSettings->tSecond, pEntry->nId);
    }
}
