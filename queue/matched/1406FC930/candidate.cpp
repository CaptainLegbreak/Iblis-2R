struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct SRWLOCK_1406FC930
{
    void* pLock;                            // 0x00
};
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLOCK_1406FC930* pLock);

struct ArenaEntry_14071E320
{
    char* pData;                            // 0x00
    int nSize;                              // 0x08
    bool bHeap;                             // 0x0C
};
struct Arena_14071E320
{
    char* pBuffer;                          // 0x00
    int nUsed;                              // 0x08
    int nTotal;                             // 0x0C
    int nPeak;                              // 0x10
    int nCapacity;                          // 0x14
    ArenaEntry_14071E320* pEntries;         // 0x18
    int nEntryCount;                        // 0x20
    int nEntryCapacity;                     // 0x24

    void Free(void* pData)
    {
        ArenaEntry_14071E320* const pEntry = pEntries + nEntryCount - 1;
        if (pEntry->bHeap)
            FreeMemory(pData);
        else
            nUsed -= pEntry->nSize;
        nTotal -= pEntry->nSize;
        --nEntryCount;
    }
};
void* sub_000000014071E320(Arena_14071E320* pArena, int nSize);   // 0x000000014071E320

struct IntArray_1406FD840
{
    int* pData;                             // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C
};
void sub_00000001406FD840(IntArray_1406FD840* pThis);   // 0x00000001406FD840

struct Args_1406FC910 { void* pA; void* pB; int nC; int nD; };
void sub_00000001406FC910(Args_1406FC910* pArgs);   // 0x00000001406FC910

typedef void (*Job_1406FC930)(Args_1406FC910* pArgs);
struct IJobs_1406FC930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Add(Job_1406FC930 pfnJob, Args_1406FC910* pArgs);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Wait();
};
struct World_1406FC930
{
    char aUnk0x000[0x88];                   // 0x000
    Arena_14071E320 tArena;                 // 0x088
    char aUnk0x0B0[0x1BC];                  // 0x0B0
    int nMaxJobs;                           // 0x26C
    char aUnk0x270[0x270];                  // 0x270
    IJobs_1406FC930* pJobs;                 // 0x4E0
    char aUnk0x4E8[0x318];                  // 0x4E8
    IntArray_1406FD840 tMoved;              // 0x800
};
template<class T> inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }

// Shares the moved items out over at most 64 jobs, waits for them and empties the list.
// 0x00000001406FC930
void sub_00000001406FC930(World_1406FC930* pWorld)
{
    const int nItems = pWorld->tMoved.nSize;
    if (!nItems)
        return;
    Args_1406FC910* const pArgs = static_cast<Args_1406FC910*>(sub_000000014071E320(&pWorld->tArena, 64 * sizeof(Args_1406FC910)));
    int nBatch = 32;
    if (nItems > nBatch * 64)
        nBatch = (nItems + 63) / 64;
    SRWLOCK_1406FC930 tLock;
    InitializeSRWLock(&tLock);
    int nFirst = 0;
    int nJobs = 0;
    for (; nJobs < 64 && nFirst < nItems; ++nJobs)
    {
        const int nEnd = Min(nFirst + nBatch, nItems);
        Args_1406FC910* const pJob = &pArgs[nJobs];
        pJob->nC = nFirst;
        pJob->nD = nEnd;
        pJob->pA = pWorld;
        pJob->pB = &tLock;
        pWorld->pJobs->Add(sub_00000001406FC910, pJob);
        nFirst = nEnd;
    }
    pWorld->pJobs->Wait();
    pWorld->nMaxJobs = Max(pWorld->nMaxJobs, nJobs);
    pWorld->tArena.Free(pArgs);
    sub_00000001406FD840(&pWorld->tMoved);
}
