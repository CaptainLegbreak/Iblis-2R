struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_141136D90(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase_141136D90
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_141136D90() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_141136D90
{
    char aData[0x18];
    ~Metadata_141136D90() { sub_0000000140A7CCF0(this); }
};

struct Message_141136D90 : MessageBase_141136D90
{
    Metadata_141136D90 tMetadata;                 // 0x08
    ~Message_141136D90() { pVtbl = g_00000001417CBD98; }
};

struct Value_141136D90 : Message_141136D90
{
    Message_141136D90 tField;                       // 0x28
};

struct Node_141136D90
{
    Node_141136D90* pNext;                        // 0x00
    Value_141136D90 tValue;                       // 0x08
};

struct Table_141136D90
{
    unsigned long long nBucketCount;        // 0x00
    Node_141136D90** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141136D90
void Table_141136D90::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_141136D90* pNode = pBuckets[i];
        while (pNode)
        {
            Node_141136D90* pNext = pNode->pNext;
            pNode->tValue.~Value_141136D90();
            FreeMemory_141136D90(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141136D90(pBuckets);
    pBuckets = nullptr;
}
