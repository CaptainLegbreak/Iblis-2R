// Tears down a lock-guarded node store: frees the chain hanging off the embedded head node and every bucket's chain,
// frees the bucket array, destroys the head node and deletes the critical section at the front of the object.
typedef struct _RTL_CRITICAL_SECTION { char pad[0x28]; } CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Pool_140EF6B20
{
    ~Pool_140EF6B20();   // 0x0000000140EF6B20
    Pool_140EF6B20* pNext;
};

inline void Free_140EF5DA0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

inline void FreeChain_140EF5DA0(Pool_140EF6B20* pNode)
{
    while (pNode)
    {
        Pool_140EF6B20* pNext = pNode->pNext;
        pNode->~Pool_140EF6B20();
        Free_140EF5DA0(pNode);
        pNode = pNext;
    }
}

struct Buckets_140EF5DA0
{
    Pool_140EF6B20** ppData;
    unsigned int nCount;
    Pool_140EF6B20** begin() const { return ppData; }
    Pool_140EF6B20** end() const { return ppData + nCount; }
    // Frees the bucket array (the caller resets the count first).
    void Free()
    {
        if (ppData)
        {
            Free_140EF5DA0(ppData);
            ppData = nullptr;
        }
    }
};

struct Store_140EF5DA0
{
    CRITICAL_SECTION tLock;                     // 0x00
    Pool_140EF6B20 tHead;                       // 0x28
    char pad0x30[0x2870];
    Buckets_140EF5DA0 tBuckets;                 // 0x28A0
};

// 0x0000000140EF5DA0
void sub_0000000140EF5DA0(Store_140EF5DA0* pStore)
{
    FreeChain_140EF5DA0(pStore->tHead.pNext);
    pStore->tHead.pNext = nullptr;
    for (Pool_140EF6B20* pChain : pStore->tBuckets)
        FreeChain_140EF5DA0(pChain);
    pStore->tBuckets.nCount = 0;
    pStore->tBuckets.Free();
    (&pStore->tHead)->~Pool_140EF6B20();
    DeleteCriticalSection(&pStore->tLock);
}
