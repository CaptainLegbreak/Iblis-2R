#include <intrin.h>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1413301A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Thread_1413301A0
{
    void* hThread;                          // 0x00

    void Join()
    {
        WaitForSingleObject(hThread, 0xFFFFFFFF);
        CloseHandle(hThread);
        hThread = nullptr;
    }
};

struct SharedThread_1413301A0
{
    Thread_1413301A0* p;                    // 0x00
    RefCount_1413301A0* pRep;               // 0x08

    __forceinline ~SharedThread_1413301A0()
    {
        RefCount_1413301A0* const pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            nWeaks -= 1;
            if (!nWeaks)
                pOld->DeleteThis();
        }
    }
};

struct Node_1413301A0
{
    Node_1413301A0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    SharedThread_1413301A0 tValue;          // 0x10
};

struct Map_1413301A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413301A0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    static unsigned long long Hash(unsigned long long x)
    {
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return x;
    }
    __forceinline static Node_1413301A0** FindLink(Node_1413301A0** ppLink, unsigned long long nKey)
    {
        for (Node_1413301A0* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    struct Iterator
    {
        Node_1413301A0* pNode;
        Node_1413301A0** ppBucket;
        Node_1413301A0** ppEnd;
    };
    __forceinline Iterator Find(const unsigned long long& nKey)
    {
        Iterator tResult;
        if (!ppBuckets)
        {
            tResult.pNode = nullptr;
            tResult.ppBucket = ppBuckets + nBuckets;
            tResult.ppEnd = ppBuckets + nBuckets;
            return tResult;
        }
        Node_1413301A0** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        Node_1413301A0* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        tResult.pNode = pNode;
        tResult.ppBucket = ppBucket;
        tResult.ppEnd = ppBuckets + nBuckets;
        return tResult;
    }
    __forceinline void Erase(Node_1413301A0** ppBucket, Node_1413301A0* pWhere)
    {
        Node_1413301A0** ppLink = ppBucket;
        for (Node_1413301A0* pNode = *ppLink; pNode;)
        {
            Node_1413301A0* pNext = pNode->pNext;
            if (pNode == pWhere)
            {
                pNode->tValue.~SharedThread_1413301A0();
                sub_0000000140BB4BD0()->Free(pNode);
                *ppLink = pNext;
                --nCount;
                return;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};

struct Threads_1413301A0
{
    char pad00[8];
    _RTL_SRWLOCK tLock;                     // 0x08
    char pad10[0x28];
    Map_1413301A0 tThreads;                 // 0x38

    void sub_00000001413301A0(unsigned long long nKey);
};

// Under the lock: joins the thread kept for the key, then erases its entry.
// 0x00000001413301A0
void Threads_1413301A0::sub_00000001413301A0(unsigned long long nKey)
{
    AcquireSRWLockExclusive(&tLock);
    Map_1413301A0::Iterator tIt = tThreads.Find(nKey);
    if (tIt.pNode)
    {
        tIt.pNode->tValue.p->Join();
        tThreads.Erase(tIt.ppBucket, tIt.pNode);
    }
    ReleaseSRWLockExclusive(&tLock);
}
