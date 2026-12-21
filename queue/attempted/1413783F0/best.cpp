struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


struct String_140CA9E50
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10

    ~String_140CA9E50()
    {
        if (nCapacity >= 0)
        {
            const char* pOwned = pData;
            sub_0000000140BB4BD0()->Free(const_cast<char*>(pOwned));
        }
    }
};

struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
    char aKeyInline[0x18];                  // 0x20
    String_140CA9E50 tValue;                // 0x38
    char aValueInline[0x10];                // 0x50
};

unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Map_1413783F0
{
    void* p00;
    void* p08;
    unsigned long long nBucketCount;        // 0x10
    Node_140CA9E50** ppBuckets;             // 0x18
    unsigned long long nSize;               // 0x20

    void Erase(const String_140CA9E50* pKey);
};

// Removes the entry for the key, if there is one: frees its value, its key and the node.
// 0x00000001413783F0
void Map_1413783F0::Erase(const String_140CA9E50* pKey)
{
    Node_140CA9E50** ppTable = ppBuckets;
    if (!ppTable)
        return;
    unsigned long long nHash = sub_0000000140064860(pKey->pData, pKey->nSize);
    unsigned long long nIndex = (nBucketCount - 1) & nHash;
    Node_140CA9E50** ppLink = sub_0000000140069FB0(nHash, &ppTable[nIndex], pKey);
    Node_140CA9E50* pNode = *ppLink;
    if (!pNode)
        return;
    Node_140CA9E50* pNext = pNode->pNext;
    pNode->~Node_140CA9E50();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --nSize;
}
