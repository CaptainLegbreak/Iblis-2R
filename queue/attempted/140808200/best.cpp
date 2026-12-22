#include <atomic>
#include <intrin.h>
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_1407FFD60
{
    virtual void Slot0();
    virtual void Release();
    std::atomic<int> nRefs;                 // 0x08
    char aPad0C[4];
    unsigned int nFlags;                    // 0x10
    char aPad14[0x0C];
    std::atomic<Node_1407FFD60*> pNext;     // 0x20
};

struct NodeRef_1407FFD60
{
    Node_1407FFD60* pNode;

    // Takes over a reference that is already counted.
    __forceinline void Attach(Node_1407FFD60* pNew)
    {
        Node_1407FFD60* pOld = pNode;
        if (pOld && pOld->nRefs-- == 1)
            pOld->Release();
        pNode = pNew;
    }
};

struct Section_1407FFD60
{
    char aData[0x28];                       // 0x00

    __forceinline void Enter() { EnterCriticalSection(aData); }
    __forceinline void Leave() { LeaveCriticalSection(aData); }
};
struct Guard_1407FFD60
{
    Section_1407FFD60* pSection;

    __forceinline Guard_1407FFD60(Section_1407FFD60& t) : pSection(&t) { pSection->Enter(); }
    __forceinline ~Guard_1407FFD60() { pSection->Leave(); }
};

struct Queue_1407FFD60
{
    std::atomic<Node_1407FFD60*> pTail;     // 0x00
    std::atomic<Node_1407FFD60*> pHead;     // 0x08
    std::atomic<int> nCount;                // 0x10
    char aPad14[4];
    Section_1407FFD60 tLock;                // 0x18

    __forceinline Node_1407FFD60* Unlink(unsigned int nMask)
    {
        Guard_1407FFD60 tGuard(tLock);
        Node_1407FFD60* pNode = pHead.load(std::memory_order_relaxed);
        if (pNode)
        {
            Node_1407FFD60* pPrev = nullptr;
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
                Node_1407FFD60* pLast = pTail.load(std::memory_order_relaxed);
                if (pNode == pLast)
                    pTail.store(pPrev, std::memory_order_relaxed);
            }
        }
        Node_1407FFD60* pFirst = pHead.load(std::memory_order_relaxed);
        if (!pFirst)
            pTail.store(pFirst, std::memory_order_relaxed);
        return pNode;
    }
    void PopFirstWithout(NodeRef_1407FFD60* pResult, unsigned int nMask);   // 0x00000001407FFD60
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

extern unsigned int g_0000000141DEA100;   // 0x0000000141DEA100
extern int g_0000000141D38140;   // 0x0000000141D38140

struct ThreadSlot_140808200
{
    unsigned int nThreadId;                 // 0x00
    char aPad04[0x14];
};
extern ThreadSlot_140808200* g_0000000141E2A280;   // 0x0000000141E2A280
extern bool g_0000000141D70762;   // 0x0000000141D70762

__forceinline unsigned int GetThreadIndex_140808200()
{
    unsigned int nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        ThreadSlot_140808200* pSlots = g_0000000141E2A280;
        unsigned int i = 0;
        do
        {
            if (pSlots[i].nThreadId == nThreadId)
                return i;
        } while (++i < 0x80);
    }
    return (unsigned int)g_0000000141D38140;
}

__forceinline long long Elapsed_140808200(unsigned long long nStart)
{
    long long nElapsed = (long long)(__rdtsc() - g_0000000141DEA100 - nStart);
    long long nLeast = 1;
    if (nElapsed >= nLeast)
        nLeast = nElapsed;
    return nLeast;
}

struct JobNode_140808200 : Node_1407FFD60
{
};
struct Pool_140808200
{
    char aUnk00[0x28];
    unsigned int* pMasks;                   // 0x28
    unsigned int nMasks;                    // 0x30
    char aPad34[4];
    Queue_1407FFD60 tQueue;                 // 0x38
    volatile long nSleepers;                // 0x78
    void* hWake;                            // 0x80
};

struct Runnable_140808200
{
    virtual void Slot0();
    virtual void Release();
    virtual void Run(void* pContext);
};

struct Worker_140808200
{
    char aUnk00[0x50];
    volatile int nStop;                     // 0x50
    char aPad54[4];
    Pool_140808200* pPool;                  // 0x58

    void Loop();
};

// A worker thread's loop: take the first job this thread may run and run it; with none, spin a little longer each
// time, and after ten tries sleep until the pool wakes it.
// 0x0000000140808200
void Worker_140808200::Loop()
{
    Pool_140808200* pLocalPool = pPool;
    unsigned int nSpins = 0;
    while (!nStop)
    {
        unsigned int nIndex = GetThreadIndex_140808200();
        unsigned int nMask = nIndex >= pLocalPool->nMasks ? 0 : pLocalPool->pMasks[nIndex];
        NodeRef_1407FFD60 tJob;
        tJob.pNode = nullptr;
        pLocalPool->tQueue.PopFirstWithout(&tJob, nMask);
        if (Node_1407FFD60* pJob = tJob.pNode)
        {
            nSpins = 0;
            ((Runnable_140808200*)pJob)->Run(&pPool);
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
            while ((unsigned long long)Elapsed_140808200(nStart) < nCycles)
            {
                _mm_pause();
                _mm_pause();
            }
        }
    }
}
