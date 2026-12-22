struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_141145FA0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pMember);   // 0x0000000140724520
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase_141145FA0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_141145FA0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_141145FA0
{
    char aData[0x10];
    ~Metadata_141145FA0() { sub_0000000140A7CCF0(this); }
};

struct Message_141145FA0 : MessageBase_141145FA0
{
    Metadata_141145FA0 tMetadata;                 // 0x08
    ~Message_141145FA0() { pVtbl = g_00000001417CBD98; }
};

struct Field_141145FA0
{
    char aData[0x10];
    ~Field_141145FA0() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};

struct Value_141145FA0 : Message_141145FA0
{
    char unk20[0x28 - 0x20];
    Field_141145FA0 tField;                       // 0x28
};

struct Node_141145FA0
{
    Node_141145FA0* pNext;                        // 0x00
    Value_141145FA0 tValue;                       // 0x08
};

struct Table_141145FA0
{
    unsigned long long nBucketCount;        // 0x00
    Node_141145FA0** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141145FA0
void Table_141145FA0::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_141145FA0* pNode = pBuckets[i];
        while (pNode)
        {
            Node_141145FA0* pNext = pNode->pNext;
            pNode->tValue.~Value_141145FA0();
            FreeMemory_141145FA0(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141145FA0(pBuckets);
    pBuckets = nullptr;
}
