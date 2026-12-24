// Deletes a hash map of protobuf values: empties every bucket (destroying and freeing each node), zeroes the size,
// frees the bucket array (0x1410C1960) and gives the map itself back to the default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_14109DCA0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pMember);   // 0x00000001406B4820
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_14109DCA0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_14109DCA0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_14109DCA0
{
    char aData[0x10];
    ~Metadata_14109DCA0() { sub_0000000140A02FE0(this); }
};

struct Message_14109DCA0 : MessageBase_14109DCA0
{
    Metadata_14109DCA0 tMetadata;                 // 0x08
    ~Message_14109DCA0() { pVtbl = g_00000001416DE3E8; }
};

struct Field_14109DCA0
{
    char aData[0x10];
    ~Field_14109DCA0() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};

struct Value_14109DCA0 : Message_14109DCA0
{
    char unk20[0x28 - 0x20];
    Field_14109DCA0 tField;                       // 0x28
};

struct Node_14109DCA0
{
    Node_14109DCA0* pNext;                        // 0x00
    Value_14109DCA0 tValue;                       // 0x08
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Table_14109DCA0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14109DCA0** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    void Destroy();   // 0x00000001410C1960
    void Clear()
    {
        if (pBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_14109DCA0* pNode = pBuckets[i];
                while (pNode)
                {
                    Node_14109DCA0* pNext = pNode->pNext;
                    pNode->tValue.~Value_14109DCA0();
                    FreeMemory_14109DCA0(pNode);
                    pNode = pNext;
                }
                pBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
    ~Table_14109DCA0()
    {
        Clear();
        Destroy();
    }
    void operator delete(void* p) { GetAllocator()->Free(p); }
};

struct Deleter_14109DCA0
{
    void operator()(Table_14109DCA0* pTable) const;
};

// 0x000000014109DCA0
void Deleter_14109DCA0::operator()(Table_14109DCA0* pTable) const
{
    delete pTable;
}
