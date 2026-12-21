struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_140CA0970
{
    Node_140CA0970* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

// A chained hash set of 64-bit keys (fmix64 hash, power-of-two bucket count).
struct Set_140CA0970
{
    unsigned long long nBuckets;            // 0x00
    Node_140CA0970** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    void Erase(unsigned long long nKey)
    {
        if (!ppBuckets)
            return;
        Node_140CA0970** ppLink = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140CA0970* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        Node_140CA0970* pFound = *ppLink;
        if (pFound)
        {
            Node_140CA0970* pNext = pFound->pNext;
            sub_0000000140BB4BD0()->Free(pFound);
            *ppLink = pNext;
            --nSize;
        }
    }
};

extern Set_140CA0970 g_0000000141D226E8;   // 0x0000000141D226E8

struct Object_140CA0970
{
    char unk0x00[0x10];
    unsigned long long nKey;                // 0x10

    void Unregister();
};

// Takes the object's key out of the global set.
// 0x0000000140CA0970
void Object_140CA0970::Unregister()
{
    g_0000000141D226E8.Erase(nKey);
}
