// Tears down a lock-guarded node store: frees the chain hanging off the embedded head node and every bucket's chain,
// frees the bucket array, destroys the head node and deletes the critical section at the front of the object.
typedef struct _RTL_CRITICAL_SECTION { char pad[0x28]; } CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Pool_140F46350
{
    ~Pool_140F46350();   // 0x0000000140F46350
    Pool_140F46350* pNext;
};

inline void Free_140F449D0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

inline void FreeChain_140F449D0(Pool_140F46350* pNode)
{
    while (pNode)
    {
        Pool_140F46350* pNext = pNode->pNext;
        pNode->~Pool_140F46350();
        Free_140F449D0(pNode);
        pNode = pNext;
    }
}

struct Buckets_140F449D0
{
    Pool_140F46350** ppData;
    unsigned int nCount;
    Pool_140F46350** begin() const { return ppData; }
    Pool_140F46350** end() const { return ppData + nCount; }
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
    Pool_140F46350 tHead;                       // 0x28
    char pad0x30[0x38B0];
    Buckets_140F449D0 tBuckets;                 // 0x38E0
};

// 0x0000000140F449D0
void sub_0000000140F449D0(Store_140F449D0* pStore)
{
    FreeChain_140F449D0(pStore->tHead.pNext);
    pStore->tHead.pNext = nullptr;
    for (Pool_140F46350* pChain : pStore->tBuckets)
        FreeChain_140F449D0(pChain);
    pStore->tBuckets.nCount = 0;
    pStore->tBuckets.Free();
    (&pStore->tHead)->~Pool_140F46350();
    DeleteCriticalSection(&pStore->tLock);
}
