extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern char g_00000001417CC7D0[];   // 0x00000001417CC7D0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// A generated message held by value in a map node.
struct Message_1410F3C00
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08

    ~Message_1410F3C00()
    {
        pVtbl = g_00000001417CC7D0;
        sub_0000000140A7CCF0(&pMetadata);
        *(const void* volatile*)&pVtbl = g_000000014176C5F0;
        _ReadWriteBarrier();
    }
};

struct Node_1410F3C00
{
    Node_1410F3C00* pNext;                  // 0x00
    Message_1410F3C00 tValue;               // 0x08
};

struct Map_1410F3C00
{
    unsigned long long nBuckets;            // 0x00
    Node_1410F3C00** ppBuckets;             // 0x08
};

// Destroys every node of the map and frees the bucket array.
// 0x00000001410F3C00
void sub_00000001410F3C00(Map_1410F3C00* pThis)
{
    if (!pThis->ppBuckets)
        return;
    for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
    {
        Node_1410F3C00* pNode = pThis->ppBuckets[i];
        while (pNode)
        {
            Node_1410F3C00* pNext = pNode->pNext;
            pNode->tValue.~Message_1410F3C00();
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pNext;
        }
    }
    sub_0000000140BB4BD0()->Free(pThis->ppBuckets);
    pThis->ppBuckets = nullptr;
}
