struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1410C1960(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pMember);   // 0x00000001406B4820
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_1410C1960
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_1410C1960() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_1410C1960
{
    char aData[0x10];
    ~Metadata_1410C1960() { sub_0000000140A02FE0(this); }
};

struct Message_1410C1960 : MessageBase_1410C1960
{
    Metadata_1410C1960 tMetadata;                 // 0x08
    ~Message_1410C1960() { pVtbl = g_00000001416DE3E8; }
};

struct Field_1410C1960
{
    char aData[0x10];
    ~Field_1410C1960() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};

struct Value_1410C1960 : Message_1410C1960
{
    char unk20[0x28 - 0x20];
    Field_1410C1960 tField;                       // 0x28
};

struct Node_1410C1960
{
    Node_1410C1960* pNext;                        // 0x00
    Value_1410C1960 tValue;                       // 0x08
};

struct Table_1410C1960
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410C1960** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001410C1960
void Table_1410C1960::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_1410C1960* pNode = pBuckets[i];
        while (pNode)
        {
            Node_1410C1960* pNext = pNode->pNext;
            pNode->tValue.~Value_1410C1960();
            FreeMemory_1410C1960(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1410C1960(pBuckets);
    pBuckets = nullptr;
}
