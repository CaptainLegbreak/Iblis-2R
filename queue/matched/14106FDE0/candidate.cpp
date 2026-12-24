struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_14106FDE0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416E5810[];   // 0x00000001416E5810
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_14106FDE0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_14106FDE0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_14106FDE0
{
    char aData[0x18];
    ~Metadata_14106FDE0() { sub_0000000140A02FE0(this); }
};

struct Message_14106FDE0 : MessageBase_14106FDE0
{
    Metadata_14106FDE0 tMetadata;                 // 0x08
    ~Message_14106FDE0() { pVtbl = g_00000001416E5810; }
};

struct Value_14106FDE0 : Message_14106FDE0
{
    char unk20[0x28 - 0x20];
    Message_14106FDE0 tField;                       // 0x28
};

struct Node_14106FDE0
{
    Node_14106FDE0* pNext;                        // 0x00
    Value_14106FDE0 tValue;                       // 0x08
};

struct Table_14106FDE0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14106FDE0** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014106FDE0
void Table_14106FDE0::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_14106FDE0* pNode = pBuckets[i];
        while (pNode)
        {
            Node_14106FDE0* pNext = pNode->pNext;
            pNode->tValue.~Value_14106FDE0();
            FreeMemory_14106FDE0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14106FDE0(pBuckets);
    pBuckets = nullptr;
}
