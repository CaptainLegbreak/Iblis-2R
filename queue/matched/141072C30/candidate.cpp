struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_141072C30(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Message_1411A2640;
void sub_00000001411A2640(Message_1411A2640* pMember);   // 0x00000001411A2640
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_141072C30
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_141072C30() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_141072C30
{
    char aData[0x18];
    ~Metadata_141072C30() { sub_0000000140A02FE0(this); }
};

struct Message_141072C30 : MessageBase_141072C30
{
    Metadata_141072C30 tMetadata;                 // 0x08
    ~Message_141072C30() { pVtbl = g_00000001416F3A18; }
};

struct Field_141072C30
{
    char aData[0x10];
    ~Field_141072C30() { sub_00000001411A2640(reinterpret_cast<Message_1411A2640*>(this)); }
};

struct Value_141072C30 : Message_141072C30
{
    char unk20[0x28 - 0x20];
    Field_141072C30 tField;                       // 0x28
};

struct Node_141072C30
{
    Node_141072C30* pNext;                        // 0x00
    Value_141072C30 tValue;                       // 0x08
};

struct Table_141072C30
{
    unsigned long long nBucketCount;        // 0x00
    Node_141072C30** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141072C30
void Table_141072C30::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_141072C30* pNode = pBuckets[i];
        while (pNode)
        {
            Node_141072C30* pNext = pNode->pNext;
            pNode->tValue.~Value_141072C30();
            FreeMemory_141072C30(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141072C30(pBuckets);
    pBuckets = nullptr;
}
