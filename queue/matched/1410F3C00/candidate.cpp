struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1410F3C00(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140069CC0;
void sub_0000000140069CC0(Array_140069CC0* pMember);   // 0x0000000140069CC0
extern const void* const g_00000001417CC7D0[];   // 0x00000001417CC7D0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase_1410F3C00
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_1410F3C00() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1410F3C00
{
    char aData[0x18];
    ~Metadata_1410F3C00() { sub_0000000140A7CCF0(this); }
};

struct Message_1410F3C00 : MessageBase_1410F3C00
{
    Metadata_1410F3C00 tMetadata;                 // 0x08
    ~Message_1410F3C00() { pVtbl = (char*)g_00000001417CC7D0; }
};

struct Value_1410F3C00 : Message_1410F3C00
{
    char unk20[8];                                // 0x20
};

struct Node_1410F3C00
{
    Node_1410F3C00* pNext;                        // 0x00
    Value_1410F3C00 tValue;                       // 0x08
};

struct Table_1410F3C00
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410F3C00** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001410F3C00
void Table_1410F3C00::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_1410F3C00* pNode = pBuckets[i];
        while (pNode)
        {
            Node_1410F3C00* pNext = pNode->pNext;
            pNode->tValue.~Value_1410F3C00();
            FreeMemory_1410F3C00(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1410F3C00(pBuckets);
    pBuckets = nullptr;
}
