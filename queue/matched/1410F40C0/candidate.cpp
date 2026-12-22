struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1410F40C0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase_1410F40C0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_1410F40C0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1410F40C0
{
    char aData[0x18];
    ~Metadata_1410F40C0() { sub_0000000140A7CCF0(this); }
};

struct Message_1410F40C0 : MessageBase_1410F40C0
{
    Metadata_1410F40C0 tMetadata;                 // 0x08
    ~Message_1410F40C0() { pVtbl = g_00000001417D2E00; }
};

struct Value_1410F40C0 : Message_1410F40C0
{
    char unk20[0x28 - 0x20];
    Message_1410F40C0 tField;                       // 0x28
};

struct Node_1410F40C0
{
    Node_1410F40C0* pNext;                        // 0x00
    Value_1410F40C0 tValue;                       // 0x08
};

struct Table_1410F40C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410F40C0** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001410F40C0
void Table_1410F40C0::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_1410F40C0* pNode = pBuckets[i];
        while (pNode)
        {
            Node_1410F40C0* pNext = pNode->pNext;
            pNode->tValue.~Value_1410F40C0();
            FreeMemory_1410F40C0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1410F40C0(pBuckets);
    pBuckets = nullptr;
}
