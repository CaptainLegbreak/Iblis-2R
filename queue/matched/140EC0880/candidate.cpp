// Tears down a lock-guarded node store: frees the chain hanging off the embedded head node and every bucket's chain,
// frees the bucket array, destroys the head node and deletes the critical section at the front of the object.
typedef struct _RTL_CRITICAL_SECTION { char pad[0x28]; } CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Pool_140EC21F0
{
    ~Pool_140EC21F0();   // 0x0000000140EC21F0
    Pool_140EC21F0* pNext;
};

inline void Free_140EC0880(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

inline void FreeChain_140EC0880(Pool_140EC21F0* pNode)
{
    while (pNode)
    {
        Pool_140EC21F0* pNext = pNode->pNext;
        pNode->~Pool_140EC21F0();
        Free_140EC0880(pNode);
        pNode = pNext;
    }
}

struct Buckets_140EC0880
{
    Pool_140EC21F0** ppData;
    unsigned int nCount;
    Pool_140EC21F0** begin() const { return ppData; }
    Pool_140EC21F0** end() const { return ppData + nCount; }
    // Frees the bucket array (the caller resets the count first).
    void Free()
    {
        if (ppData)
        {
            Free_140EC0880(ppData);
            ppData = nullptr;
        }
    }
};

struct Store_140EC0880
{
    CRITICAL_SECTION tLock;                     // 0x00
    Pool_140EC21F0 tHead;                       // 0x28
    char pad0x30[0x54B0];
    Buckets_140EC0880 tBuckets;                 // 0x54E0
};

// 0x0000000140EC0880
void sub_0000000140EC0880(Store_140EC0880* pStore)
{
    FreeChain_140EC0880(pStore->tHead.pNext);
    pStore->tHead.pNext = nullptr;
    for (Pool_140EC21F0* pChain : pStore->tBuckets)
        FreeChain_140EC0880(pChain);
    pStore->tBuckets.nCount = 0;
    pStore->tBuckets.Free();
    (&pStore->tHead)->~Pool_140EC21F0();
    DeleteCriticalSection(&pStore->tLock);
}
