// Tears down a lock-guarded node store: frees the chain hanging off the embedded head node and every bucket's chain,
// frees the bucket array, destroys the head node and deletes the critical section at the front of the object.
typedef struct _RTL_CRITICAL_SECTION { char pad[0x28]; } CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Node_140F45720
{
    Node_140F45720* pNext;
};
void sub_0000000140F46F50(Node_140F45720* pNode);   // 0x0000000140F46F50

inline void Free_140F45720(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

inline void FreeChain_140F45720(Node_140F45720* pNode)
{
    while (pNode)
    {
        Node_140F45720* pNext = pNode->pNext;
        sub_0000000140F46F50(pNode);
        Free_140F45720(pNode);
        pNode = pNext;
    }
}

struct Buckets_140F45720
{
    Node_140F45720** ppData;
    unsigned int nCount;
    Node_140F45720** begin() const { return ppData; }
    Node_140F45720** end() const { return ppData + nCount; }
    // Frees the bucket array (the caller resets the count first).
    void Free()
    {
        if (ppData)
        {
            Free_140F45720(ppData);
            ppData = nullptr;
        }
    }
};

struct Store_140F45720
{
    CRITICAL_SECTION tLock;                     // 0x00
    Node_140F45720 tHead;                       // 0x28
    char pad0x30[0xBC0];
    Buckets_140F45720 tBuckets;                 // 0xBF0
};

// 0x0000000140F45720
void sub_0000000140F45720(Store_140F45720* pStore)
{
    FreeChain_140F45720(pStore->tHead.pNext);
    pStore->tHead.pNext = nullptr;
    for (Node_140F45720* pChain : pStore->tBuckets)
        FreeChain_140F45720(pChain);
    pStore->tBuckets.nCount = 0;
    pStore->tBuckets.Free();
    sub_0000000140F46F50(&pStore->tHead);
    DeleteCriticalSection(&pStore->tLock);
}
