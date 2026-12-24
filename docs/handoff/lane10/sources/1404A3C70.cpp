struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                     // +0x00
    unsigned int nKey;                                 // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                   // +0x00
    UIntHashNode_14007C1C0** ppBuckets;                // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};
void sub_0000000140086C30(UIntHashTable_14007C1C0* pMap, unsigned long long nRequested);   // 0x0000000140086C30
#include <new>
struct Text_1404A20B0
{
    const unsigned char* pBegin;                       // +0x00
    const unsigned char* pEnd;                         // +0x08
};
struct Queues_1404A20B0
{
    void Add(int nValue, const Text_1404A20B0* pText);   // 0x00000001404A20B0
};

struct Value_1404A3C70
{
    unsigned long long nCount;                         // +0x00

    Value_1404A3C70() : nCount(0) {}
};
struct Node_1404A3C70 : UIntHashNode_14007C1C0
{
    Value_1404A3C70 tValue;                            // +0x10
};

inline unsigned long long Hash_1404A3C70(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1404A3C70 : UIntHashTable_14007C1C0
{
    // The value for the key; a new key gets an empty one at the front of its bucket.
    unsigned long long& operator[](const unsigned int& nKeyRef)
    {
        if (!ppBuckets)
            sub_0000000140086C30(this, nBucketCount);
        UIntHashNode_14007C1C0** const ppBucket = &ppBuckets[Hash_1404A3C70(nKeyRef) & (nBucketCount - 1)];
        UIntHashNode_14007C1C0** ppSlot = ppBucket;
        for (UIntHashNode_14007C1C0* pCur = *ppSlot; pCur; pCur = *ppSlot)
        {
            if (nKeyRef == pCur->nKey)
                break;
            ppSlot = &pCur->pNext;
        }
        Node_1404A3C70* pNode = static_cast<Node_1404A3C70*>(*ppSlot);
        if (!pNode)
        {
            pNode = static_cast<Node_1404A3C70*>(sub_0000000140B3AC60()->Allocate(sizeof(Node_1404A3C70), 0x10));
            pNode->pNext = *ppBucket;
            pNode->nKey = nKeyRef;
            new (&pNode->tValue) Value_1404A3C70();
            *ppBucket = pNode;
            ++nSize;
            if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
                sub_0000000140086C30(this, nBucketCount * 2);
        }
        return pNode->tValue.nCount;
    }
};

struct Host_1404A3C70
{
    char _unk0x00000[0x20038];
    int nState;                                        // +0x20038
    char _unk0x2003C[0x403C0 - 0x2003C];
    Map_1404A3C70 tAnswers;                        // +0x403C0

    void Ask(int nPeer);
};

// Asks the first peer for an answer: notes that one is due and queues the one-byte packet.
// 0x1404A3C70
void Host_1404A3C70::Ask(int nPeer)
{
    if (nState != 2 || nPeer)
        return;
    tAnswers[nPeer] = 1;
    const unsigned char nPacket = 0x70;
    const Text_1404A20B0 tText = { &nPacket, &nPacket + 1 };
    reinterpret_cast<Queues_1404A20B0*>(this)->Add(0, &tText);
}
