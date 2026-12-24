#include <atomic>
#include <intrin.h>
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_14078EC40
{
    virtual void Slot0();
    virtual void Release();
    std::atomic<int> nRefs;                 // 0x08
    char aPad0C[4];
    unsigned int nFlags;                    // 0x10
    char aPad14[0x0C];
    std::atomic<Node_14078EC40*> pNext;     // 0x20
};

struct NodeRef_14078EC40
{
    Node_14078EC40* pNode;

    // Takes over a reference that is already counted.
    __forceinline void Attach(Node_14078EC40* pNew)
    {
        Node_14078EC40* pOld = pNode;
        if (pOld && pOld->nRefs-- == 1)
            pOld->Release();
        pNode = pNew;
    }
};

struct Section_14078EC40
{
    char aData[0x28];                       // 0x00

    __forceinline void Enter() { EnterCriticalSection(aData); }
    __forceinline void Leave() { LeaveCriticalSection(aData); }
};
struct Guard_14078EC40
{
    Section_14078EC40* pSection;

    __forceinline Guard_14078EC40(Section_14078EC40& t) : pSection(&t) { pSection->Enter(); }
    __forceinline ~Guard_14078EC40() { pSection->Leave(); }
};

struct Queue_14078EC40
{
    std::atomic<Node_14078EC40*> pTail;     // 0x00
    std::atomic<Node_14078EC40*> pHead;     // 0x08
    std::atomic<int> nCount;                // 0x10
    char aPad14[4];
    Section_14078EC40 tLock;                // 0x18

    __forceinline Node_14078EC40* Unlink(unsigned int nMask)
    {
        Guard_14078EC40 tGuard(tLock);
        Node_14078EC40* pNode = pHead.load(std::memory_order_relaxed);
        if (pNode)
        {
            Node_14078EC40* pPrev = nullptr;
            for (; pNode; pPrev = pNode, pNode = pNode->pNext.load(std::memory_order_relaxed))
            {
                if (!(pNode->nFlags & nMask))
                    break;
            }
            if (pNode)
            {
                if (!pPrev)
                    pHead.store(pNode->pNext.load(std::memory_order_relaxed), std::memory_order_relaxed);
                else
                    pPrev->pNext.store(pNode->pNext.load(std::memory_order_relaxed), std::memory_order_relaxed);
                Node_14078EC40* pLast = pTail.load(std::memory_order_relaxed);
                if (pNode == pLast)
                    pTail.store(pPrev, std::memory_order_relaxed);
            }
        }
        Node_14078EC40* pFirst = pHead.load(std::memory_order_relaxed);
        if (!pFirst)
            pTail.store(pFirst, std::memory_order_relaxed);
        return pNode;
    }
    void PopFirstWithout(NodeRef_14078EC40* pResult, unsigned int nMask);   // 0x000000014078EC40
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

extern unsigned int g_0000000141CFAEF0;   // 0x0000000141CFAEF0
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct ThreadSlot_140E59EF0
{
    unsigned int nThreadId;                 // 0x00
    char aPad04[0x14];
};
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0
extern bool g_0000000141CF8314;   // 0x0000000141CF8314

__forceinline unsigned int GetThreadIndex_1407970E0()
{
    unsigned int nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        ThreadSlot_140E59EF0* pSlots = g_0000000141D3AFD0;
        unsigned int i = 0;
        do
        {
            if (pSlots[i].nThreadId == nThreadId)
                return i;
        } while (++i < 0x80);
    }
    return (unsigned int)g_0000000141C48F60;
}

__forceinline long long Elapsed_1407970E0(unsigned long long nStart)
{
    long long nElapsed = (long long)(__rdtsc() - g_0000000141CFAEF0 - nStart);
    long long nLeast = 1;
    if (nElapsed >= nLeast)
        nLeast = nElapsed;
    return nLeast;
}

struct JobNode_1407970E0 : Node_14078EC40
{
};
struct Pool_1407970E0
{
    char aUnk00[0x28];
    unsigned int* pMasks;                   // 0x28
    unsigned int nMasks;                    // 0x30
    char aPad34[4];
    Queue_14078EC40 tQueue;                 // 0x38
    volatile long nSleepers;                // 0x78
    void* hWake;                            // 0x80
};

struct Runnable_1407970E0
{
    virtual void Slot0();
    virtual void Release();
    virtual void Run(void* pContext);
};

struct Worker_1407970E0
{
    char aUnk00[0x50];
    volatile int nStop;                     // 0x50
    char aPad54[4];
    Pool_1407970E0* pPool;                  // 0x58

    void Loop();
};

// A worker thread's loop: take the first job this thread may run and run it; with none, spin a little longer each
// time, and after ten tries sleep until the pool wakes it.
// 0x00000001407970E0
void Worker_1407970E0::Loop()
{
    Pool_1407970E0* pLocalPool = pPool;
    unsigned int nSpins = 0;
    while (!nStop)
    {
        unsigned int nIndex = GetThreadIndex_1407970E0();
        unsigned int nMask = nIndex >= pLocalPool->nMasks ? 0 : pLocalPool->pMasks[nIndex];
        NodeRef_14078EC40 tJob;
        tJob.pNode = nullptr;
        pLocalPool->tQueue.PopFirstWithout(&tJob, nMask);
        if (Node_14078EC40* pJob = tJob.pNode)
        {
            nSpins = 0;
            ((Runnable_1407970E0*)pJob)->Run(&pPool);
            if (pJob->nRefs-- == 1)
                tJob.pNode->Release();
        }
        else if (nSpins > 10)
        {
            _InterlockedIncrement(&pLocalPool->nSleepers);
            WaitForSingleObject(pLocalPool->hWake, 0xFFFFFFFF);
        }
        else
        {
            ++nSpins;
            unsigned long long nStart = __rdtsc();
            unsigned long long nCycles = nSpins * 200;
            while ((unsigned long long)Elapsed_1407970E0(nStart) < nCycles)
            {
                _mm_pause();
                _mm_pause();
            }
        }
    }
}
