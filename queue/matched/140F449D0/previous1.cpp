// Tears down a lock-guarded node store: frees the chain hanging off the embedded head node and every bucket's chain,
// frees the bucket array, destroys the head node and deletes the critical section at the front of the object.
typedef struct _RTL_CRITICAL_SECTION { char pad[0x28]; } CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Node_140F449D0
{
    Node_140F449D0* pNext;
};
void sub_0000000140F46350(Node_140F449D0* pNode);   // 0x0000000140F46350

inline void Free_140F449D0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

inline void FreeChain_140F449D0(Node_140F449D0* pNode)
{
    while (pNode)
    {
        Node_140F449D0* pNext = pNode->pNext;
        sub_0000000140F46350(pNode);
        Free_140F449D0(pNode);
        pNode = pNext;
    }
}

struct Buckets_140F449D0
{
    Node_140F449D0** ppData;
    unsigned int nCount;
    Node_140F449D0** begin() const { return ppData; }
    Node_140F449D0** end() const { return ppData + nCount; }
    // Frees the bucket array (the caller resets the count first).
    void Free()
    {
        if (ppData)
        {
            Free_140F449D0(ppData);
            ppData = nullptr;
        }
    }
};

struct Store_140F449D0
{
    CRITICAL_SECTION tLock;                     // 0x00
    Node_140F449D0 tHead;                       // 0x28
    char pad0x30[0x38B0];
    Buckets_140F449D0 tBuckets;                 // 0x38E0
};

// 0x0000000140F449D0
void sub_0000000140F449D0(Store_140F449D0* pStore)
{
    FreeChain_140F449D0(pStore->tHead.pNext);
    pStore->tHead.pNext = nullptr;
    for (Node_140F449D0* pChain : pStore->tBuckets)
        FreeChain_140F449D0(pChain);
    pStore->tBuckets.nCount = 0;
    pStore->tBuckets.Free();
    sub_0000000140F46350(&pStore->tHead);
    DeleteCriticalSection(&pStore->tLock);
}
