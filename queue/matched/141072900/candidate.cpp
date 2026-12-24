struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_141072900(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pMember);   // 0x0000000140064770
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_141072900
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_141072900() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_141072900
{
    char aData[0x18];
    ~Metadata_141072900() { sub_0000000140A02FE0(this); }
};

struct Message_141072900 : MessageBase_141072900
{
    Metadata_141072900 tMetadata;                 // 0x08
    ~Message_141072900() { pVtbl = g_00000001416F3A18; }
};

struct Field_141072900
{
    char aData[0x10];
    ~Field_141072900() { sub_0000000140064770(reinterpret_cast<Array_140064770*>(this)); }
};

struct Value_141072900 : Message_141072900
{
    char unk20[0x28 - 0x20];
    Field_141072900 tField;                       // 0x28
};

struct Node_141072900
{
    Node_141072900* pNext;                        // 0x00
    Value_141072900 tValue;                       // 0x08
};

struct Table_141072900
{
    unsigned long long nBucketCount;        // 0x00
    Node_141072900** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141072900
void Table_141072900::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_141072900* pNode = pBuckets[i];
        while (pNode)
        {
            Node_141072900* pNext = pNode->pNext;
            pNode->tValue.~Value_141072900();
            FreeMemory_141072900(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141072900(pBuckets);
    pBuckets = nullptr;
}
