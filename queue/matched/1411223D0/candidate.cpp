// Deletes a hash map of protobuf values: empties every bucket (destroying and freeing each node), zeroes the size,
// frees the bucket array (0x141145FA0) and gives the map itself back to the default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1411223D0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pMember);   // 0x0000000140724520
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct MessageBase_1411223D0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_1411223D0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1411223D0
{
    char aData[0x10];
    ~Metadata_1411223D0() { sub_0000000140A7CCF0(this); }
};

struct Message_1411223D0 : MessageBase_1411223D0
{
    Metadata_1411223D0 tMetadata;                 // 0x08
    ~Message_1411223D0() { pVtbl = g_00000001417CBD98; }
};

struct Field_1411223D0
{
    char aData[0x10];
    ~Field_1411223D0() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};

struct Value_1411223D0 : Message_1411223D0
{
    char unk20[0x28 - 0x20];
    Field_1411223D0 tField;                       // 0x28
};

struct Node_1411223D0
{
    Node_1411223D0* pNext;                        // 0x00
    Value_1411223D0 tValue;                       // 0x08
};

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Table_1411223D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1411223D0** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    void Destroy();   // 0x0000000141145FA0
    void Clear()
    {
        if (pBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1411223D0* pNode = pBuckets[i];
                while (pNode)
                {
                    Node_1411223D0* pNext = pNode->pNext;
                    pNode->tValue.~Value_1411223D0();
                    FreeMemory_1411223D0(pNode);
                    pNode = pNext;
                }
                pBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
    ~Table_1411223D0()
    {
        Clear();
        Destroy();
    }
    void operator delete(void* p) { GetAllocator()->Free(p); }
};

struct Deleter_1411223D0
{
    void operator()(Table_1411223D0* pTable) const;
};

// 0x00000001411223D0
void Deleter_1411223D0::operator()(Table_1411223D0* pTable) const
{
    delete pTable;
}
