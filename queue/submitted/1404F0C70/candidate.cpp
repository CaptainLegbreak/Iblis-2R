// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct UIntHashTable_14008B260;
void sub_0000000140097280(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280

struct Text_1404EF0B0
{
    const unsigned char* pBegin;            // 0x00
    const unsigned char* pEnd;              // 0x08
};
struct Queues_1404EF0B0
{
    void Add(int nValue, const Text_1404EF0B0* pText);   // 0x00000001404EF0B0
};
struct Node_1404F0C70
{
    Node_1404F0C70* pNext;                  // 0x00
    int nKey;                               // 0x08
    unsigned long long nValue;              // 0x10
};
// A chained hash map with a power-of-two bucket count.
struct Map_1404F0C70
{
    unsigned long long nBuckets;            // 0x00
    Node_1404F0C70** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct Owner_1404F0C70
{
    char unk0x00000[0x20038];
    int nState;                             // 0x20038
    char unk0x2003C[0x403C0 - 0x2003C];
    Map_1404F0C70 tMap;                     // 0x403C0
};
__forceinline Node_1404F0C70** FindLink_1404F0C70(Node_1404F0C70** ppLink, int nKey)
{
    Node_1404F0C70* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}
struct AllocatorVtbl_1404F0C70
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
__forceinline unsigned long long& Index_1404F0C70(Map_1404F0C70* pMap, const int& nKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140097280(reinterpret_cast<UIntHashTable_14008B260*>(pMap), pMap->nBuckets);
    Node_1404F0C70** ppBucket = &pMap->ppBuckets[0];
    Node_1404F0C70* pNode = *FindLink_1404F0C70(ppBucket, nKey);
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pNode = static_cast<Node_1404F0C70*>(pAllocator->Allocate(sizeof(Node_1404F0C70), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        if (float(pMap->nSize) / float(pMap->nBuckets) > pMap->fMaxLoadFactor)
            sub_0000000140097280(reinterpret_cast<UIntHashTable_14008B260*>(pMap), pMap->nBuckets * 2);
    }
    return pNode->nValue;
}

__forceinline void SendByte_1404F0C70(Owner_1404F0C70* pOwner, unsigned char nPacket)
{
    Text_1404EF0B0 tText = { &nPacket, &nPacket + sizeof(nPacket) };
    reinterpret_cast<Queues_1404EF0B0*>(pOwner)->Add(0, &tText);
}

// In state 2, and only for the first one: marks it in the map and queues the one-byte packet 0x70 for it.
// 0x00000001404F0C70
void sub_00000001404F0C70(Owner_1404F0C70* pOwner, int nIndex)
{
    if (pOwner->nState != 2 || nIndex != 0)
        return;
    Index_1404F0C70(&pOwner->tMap, 0) = 1;
    SendByte_1404F0C70(pOwner, 0x70);
}
