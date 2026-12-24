struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_14106F920(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pMember);   // 0x0000000140064770
extern const void* const g_00000001416DF148[];   // 0x00000001416DF148
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_14106F920
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_14106F920() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_14106F920
{
    char aData[0x18];
    ~Metadata_14106F920() { sub_0000000140A02FE0(this); }
};

struct Message_14106F920 : MessageBase_14106F920
{
    Metadata_14106F920 tMetadata;                 // 0x08
    ~Message_14106F920() { pVtbl = (char*)g_00000001416DF148; }
};

struct Value_14106F920 : Message_14106F920
{
    char unk20[8];                                // 0x20
};

struct Node_14106F920
{
    Node_14106F920* pNext;                        // 0x00
    Value_14106F920 tValue;                       // 0x08
};

struct Table_14106F920
{
    unsigned long long nBucketCount;        // 0x00
    Node_14106F920** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x000000014106F920
void Table_14106F920::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_14106F920* pNode = pBuckets[i];
        while (pNode)
        {
            Node_14106F920* pNext = pNode->pNext;
            pNode->tValue.~Value_14106F920();
            FreeMemory_14106F920(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_14106F920(pBuckets);
    pBuckets = nullptr;
}
