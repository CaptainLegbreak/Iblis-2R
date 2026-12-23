struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_141135370(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_141135440;
void sub_0000000141135440(Array_141135440* pMember);   // 0x0000000141135440
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase_141135370
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_141135370() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_141135370
{
    char aData[0x18];
    ~Metadata_141135370() { sub_0000000140A7CCF0(this); }
};

struct Message_141135370 : MessageBase_141135370
{
    Metadata_141135370 tMetadata;                 // 0x08
    ~Message_141135370() { pVtbl = g_00000001417CBD98; }
};

struct Field_141135370
{
    char aData[0x10];
    ~Field_141135370() { sub_0000000141135440(reinterpret_cast<Array_141135440*>(this)); }
};

struct Value_141135370 : Message_141135370
{
    
    Field_141135370 tField;                       // 0x28
};

struct Node_141135370
{
    Node_141135370* pNext;                        // 0x00
    Value_141135370 tValue;                       // 0x08
};

struct Table_141135370
{
    unsigned long long nBucketCount;        // 0x00
    Node_141135370** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x0000000141135370
void Table_141135370::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_141135370* pNode = pBuckets[i];
        while (pNode)
        {
            Node_141135370* pNext = pNode->pNext;
            pNode->tValue.~Value_141135370();
            FreeMemory_141135370(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_141135370(pBuckets);
    pBuckets = nullptr;
}
