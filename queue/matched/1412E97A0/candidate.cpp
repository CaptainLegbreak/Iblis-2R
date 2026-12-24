struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


struct String_140C2E2D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10

    ~String_140C2E2D0()
    {
        if (nCapacity >= 0)
        {
            const char* pOwned = pData;
            sub_0000000140B3AC60()->Free(const_cast<char*>(pOwned));
        }
    }
};

struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
    char aKeyInline[0x18];                  // 0x20
    String_140C2E2D0 tValue;                // 0x38
    char aValueInline[0x10];                // 0x50
};

unsigned long long sub_000000014005F960(const void* pData, unsigned long long nSize);   // 0x000000014005F960
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Map_1412E97A0
{
    void* p00;
    void* p08;
    unsigned long long nBucketCount;        // 0x10
    Node_140C2E2D0** ppBuckets;             // 0x18
    unsigned long long nSize;               // 0x20

    void Erase(const String_140C2E2D0* pKey);
};

// Removes the entry for the key, if there is one: frees its value, its key and the node.
// 0x00000001412E97A0
void Map_1412E97A0::Erase(const String_140C2E2D0* pKey)
{
    Node_140C2E2D0** ppTable = ppBuckets;
    if (!ppTable)
        return;
    unsigned long long nHash = sub_000000014005F960(pKey->pData, pKey->nSize);
    unsigned long long nIndex = (nBucketCount - 1) & nHash;
    Node_140C2E2D0** ppLink = sub_0000000140064A60(nHash, &ppTable[nIndex], pKey);
    Node_140C2E2D0* pNode = *ppLink;
    if (!pNode)
        return;
    Node_140C2E2D0* pNext = pNode->pNext;
    pNode->~Node_140C2E2D0();
    sub_0000000140B3AC60()->Free(pNode);
    *ppLink = pNext;
    --nSize;
}
