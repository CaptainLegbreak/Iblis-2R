struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1410B0D30(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1410B0E00;
void sub_00000001410B0E00(void* pObject);   // 0x00000001410B0E00
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase_1410B0D30
{
    const void* pVtbl;                      // 0x00
    ~MessageBase_1410B0D30() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_1410B0D30
{
    char aData[0x18];
    ~Metadata_1410B0D30() { sub_0000000140A02FE0(this); }
};

struct Message_1410B0D30 : MessageBase_1410B0D30
{
    Metadata_1410B0D30 tMetadata;                 // 0x08
    ~Message_1410B0D30() { pVtbl = g_00000001416DE3E8; }
};

struct Field_1410B0D30
{
    char aData[0x10];
    ~Field_1410B0D30() { sub_00000001410B0E00((void*)(reinterpret_cast<Array_1410B0E00*>(this))); }
};

struct Value_1410B0D30 : Message_1410B0D30
{
    
    Field_1410B0D30 tField;                       // 0x28
};

struct Node_1410B0D30
{
    Node_1410B0D30* pNext;                        // 0x00
    Value_1410B0D30 tValue;                       // 0x08
};

struct Table_1410B0D30
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410B0D30** pBuckets;                    // 0x08

    void Destroy();
};

// Destroys every node in every bucket, then frees the bucket array.
// 0x00000001410B0D30
void Table_1410B0D30::Destroy()
{
    if (!pBuckets)
        return;
    for (unsigned long long i = 0; i < nBucketCount; ++i)
    {
        Node_1410B0D30* pNode = pBuckets[i];
        while (pNode)
        {
            Node_1410B0D30* pNext = pNode->pNext;
            pNode->tValue.~Value_1410B0D30();
            FreeMemory_1410B0D30(pNode);
            pNode = pNext;
        }
    }
    FreeMemory_1410B0D30(pBuckets);
    pBuckets = nullptr;
}
