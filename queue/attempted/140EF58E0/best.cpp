typedef struct _RTL_CRITICAL_SECTION_140EF58E0
{
    char aData[0x28];
} CRITICAL_SECTION_140EF58E0;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION_140EF58E0* lpCriticalSection);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140EF58E0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Node_140EF58E0
{
    Node_140EF58E0* pNext;                       // 0x00
    ~Node_140EF58E0();                           // 0x0000000140EF64C0
};

struct Lock_140EF58E0
{
    CRITICAL_SECTION_140EF58E0 tSection;         // 0x00
    ~Lock_140EF58E0() { DeleteCriticalSection(&tSection); }
};

__forceinline void FreeChain_140EF58E0(Node_140EF58E0* pNode)
{
    while (pNode)
    {
        Node_140EF58E0* pNext = pNode->pNext;
        pNode->~Node_140EF58E0();
        Free_140EF58E0(pNode);
        pNode = pNext;
    }
}

// A lock-guarded node pool: a free list at 0x28 and a bucket array.
struct Pool_140EF58E0
{
    Lock_140EF58E0 tLock;                        // 0x00
    Node_140EF58E0 tHead;                        // 0x28
    char aUnknown30[0x210];
    Node_140EF58E0** ppBuckets;                  // 0x240
    unsigned int nBuckets;                  // 0x248

    ~Pool_140EF58E0()
    {
        FreeChain_140EF58E0(tHead.pNext);
        tHead.pNext = nullptr;
        for (Node_140EF58E0** ppBucket = ppBuckets; ppBucket != ppBuckets + nBuckets; ++ppBucket)
            FreeChain_140EF58E0(*ppBucket);
        nBuckets = 0;
        if (ppBuckets)
        {
            Free_140EF58E0(ppBuckets);
            ppBuckets = nullptr;
        }
    }
};

// The pool's destructor: frees every node on the free list and in the buckets, then the bucket array, then the lock.
// 0x0000000140EF58E0
void sub_0000000140EF58E0(Pool_140EF58E0* pThis)
{
    pThis->~Pool_140EF58E0();
}

