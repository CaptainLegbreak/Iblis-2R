struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_140BA95A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct String_140C2E2D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_1400357E0(const String_140C2E2D0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    String_1400357E0(const String_1400357E0& t);
};
struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330
struct Object_140BA95A0
{
    char unk0x00[0x20];
    unsigned long long nId;                     // 0x20
};

struct Node_140BA95A0
{
    Node_140BA95A0* pNext;                             // 0x00
    unsigned long long nKey;                                   // 0x08
    Object_140BA95A0* pObject;                                     // 0x10
};
// A chained hash map with a power-of-two bucket count.
struct Map_140BA95A0
{
    unsigned long long nBuckets;                // 0x00
    Node_140BA95A0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
static inline unsigned long long Hash_140BA95A0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
static __forceinline Node_140BA95A0** FindLink_140BA95A0(Node_140BA95A0** ppLink, unsigned long long nKey)
{
    Node_140BA95A0* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}
void sub_0000000140BB68A0(Object_140BA95A0* pObject, String_1400357E0 sName);   // 0x0000000140BB68A0

struct Owner_140BA95A0
{
    char unk0x0000[0xEED8];
    Map_140BA95A0 tObjects;                            // 0xEED8
};

// Starts an object under a name and keeps it in the map under its id.
// 0x0000000140BA95A0
void sub_0000000140BA95A0(Owner_140BA95A0* pOwner, Object_140BA95A0* pObject, const String_140C2E2D0* pName)
{
    sub_0000000140BB68A0(pObject, String_1400357E0(*pName));
    unsigned long long nIdLocal = pObject->nId;
    unsigned long long& nId = nIdLocal;
    Map_140BA95A0* pMap = &pOwner->tObjects;
    if (!pMap->ppBuckets)
        sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(pMap), pMap->nBuckets);
    Node_140BA95A0** ppBucket = &pMap->ppBuckets[Hash_140BA95A0(nId) & (pMap->nBuckets - 1)];
    Node_140BA95A0* pNode = *FindLink_140BA95A0(ppBucket, nId);
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_140BA95A0**>(pAllocator))->pfnAllocate;
        pNode = static_cast<Node_140BA95A0*>(pfnAllocate(pAllocator, sizeof(Node_140BA95A0), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = nId;
        pNode->pObject = nullptr;
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(pMap), pMap->nBuckets * 2);
    }
    pNode->pObject = pObject;
}
