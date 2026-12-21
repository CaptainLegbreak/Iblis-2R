// 0x0000000141145FA0  frees every node of a chained hash table whose entries pair a generated message key with an
// array value, then frees the bucket array.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void*); // 0x0000000140A7CCF0

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0

struct Key_141145FA0
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned long long n10;     // 0x10
    unsigned long long n18;     // 0x18
};

struct Node_141145FA0
{
    Node_141145FA0* pNext;      // 0x00
    Key_141145FA0 tKey;         // 0x08
    char aValue[0x20];          // 0x28
};

struct HashTable_141145FA0
{
    unsigned long long nBuckets;    // 0x00
    Node_141145FA0** ppBuckets;     // 0x08

    void Destroy();
};

// 0x0000000141145FA0
void HashTable_141145FA0::Destroy()
{
    Node_141145FA0** ppTable = ppBuckets;
    if (!ppTable)
        return;
    for (unsigned long long i = 0; i < nBuckets; ++i)
    {
        Node_141145FA0* pNode = ppTable[i];
        while (pNode)
        {
                Node_141145FA0* pNext = pNode->pNext;
                sub_0000000140724520((Array_140724520*)pNode->aValue);
                pNode->tKey.pVtbl = g_00000001417CBD98;
                sub_0000000140A7CCF0(&pNode->tKey.pMetadata);
                pNode->tKey.pVtbl = g_000000014176C5F0;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
        }
        ppTable = ppBuckets;
    }
    sub_0000000140BB4BD0()->Free(ppBuckets);
    ppBuckets = nullptr;
}
