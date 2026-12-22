struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_140C24270
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct String_140CA9E50
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_140035890(const String_140CA9E50& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    String_140035890(const String_140035890& t);
};
struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220
struct Object_140C24270
{
    char unk0x00[0x20];
    unsigned long long nId;                     // 0x20
};

struct Node_140C24270
{
    Node_140C24270* pNext;                             // 0x00
    unsigned long long nKey;                                   // 0x08
    Object_140C24270* pObject;                                     // 0x10
};
// A chained hash map with a power-of-two bucket count.
struct Map_140C24270
{
    unsigned long long nBuckets;                // 0x00
    Node_140C24270** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
static inline unsigned long long Hash_140C24270(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
static __forceinline Node_140C24270** FindLink_140C24270(Node_140C24270** ppLink, unsigned long long nKey)
{
    Node_140C24270* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}
void sub_0000000140C31810(Object_140C24270* pObject, String_140035890 sName);   // 0x0000000140C31810

struct Owner_140C24270
{
    char unk0x0000[0xEED8];
    Map_140C24270 tObjects;                            // 0xEED8
};

// Starts an object under a name and keeps it in the map under its id.
// 0x0000000140C24270
void sub_0000000140C24270(Owner_140C24270* pOwner, Object_140C24270* pObject, const String_140CA9E50* pName)
{
    sub_0000000140C31810(pObject, String_140035890(*pName));
    unsigned long long nIdLocal = pObject->nId;
    unsigned long long& nId = nIdLocal;
    Map_140C24270* pMap = &pOwner->tObjects;
    if (!pMap->ppBuckets)
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(pMap), pMap->nBuckets);
    Node_140C24270** ppBucket = &pMap->ppBuckets[Hash_140C24270(nId) & (pMap->nBuckets - 1)];
    Node_140C24270* pNode = *FindLink_140C24270(ppBucket, nId);
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_140C24270**>(pAllocator))->pfnAllocate;
        pNode = static_cast<Node_140C24270*>(pfnAllocate(pAllocator, sizeof(Node_140C24270), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = nId;
        pNode->pObject = nullptr;
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(pMap), pMap->nBuckets * 2);
    }
    pNode->pObject = pObject;
}
