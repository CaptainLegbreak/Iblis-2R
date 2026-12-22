// Holds one value; the original keeps the iterator behind one more level of struct.
template <class T> struct OneMember { T v; };
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
extern const char g_00000001417F8720[];   // 0x00000001417F8720
extern const char g_00000001417F8770[];   // 0x00000001417F8770

struct Handler_141330D20
{
    virtual void Destroy(int nFlags);
};
struct Function_141330D20
{
    unsigned long long nWord;

    __forceinline void Clear()
    {
        Handler_141330D20* p = (*reinterpret_cast<const unsigned char*>(&nWord) & 1) ? reinterpret_cast<Handler_141330D20*>(nWord & ~1ULL) : reinterpret_cast<Handler_141330D20*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Thread_141330D20
{
    void* hThread;                          // 0x00
};
struct Node_141330D20
{
    Node_141330D20* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Thread_141330D20* pThread;              // 0x10
    void* pRep;                             // 0x18
};
struct Iterator_141330D20
{
    Node_141330D20* pNode;                  // 0x00
    Node_141330D20** ppBucket;              // 0x08
    Node_141330D20** ppEnd;                 // 0x10

    Iterator_141330D20& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
        return *this;
    }
};
struct Map_141330D20
{
    unsigned long long nBuckets;            // 0x00
    Node_141330D20** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_141330D20 Begin()
    {
        OneMember<Iterator_141330D20> tIt;
        if (!ppBuckets)
        {
            tIt.v.pNode = nullptr;
            tIt.v.ppBucket = ppBuckets + nBuckets;
            tIt.v.ppEnd = ppBuckets + nBuckets;
            return tIt.v;
        }
        tIt.v.pNode = *ppBuckets;
        tIt.v.ppBucket = ppBuckets;
        tIt.v.ppEnd = ppBuckets + nBuckets;
        if (!tIt.v.pNode)
            ++tIt.v;
        return tIt.v;
    }
};

struct Threads_141330D20
{
    const void* pVtbl;                      // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    Function_141330D20 tCallback;           // 0x10
    char pad18[0x20];
    Map_141330D20 tThreads;                 // 0x38
};

// Scalar deleting destructor: closes every thread handle under the lock, destroys the map and the callback, then
// frees the object when bit 0 is set.
// 0x0000000141330D20
Threads_141330D20* sub_0000000141330D20(Threads_141330D20* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417F8720;
    AcquireSRWLockExclusive(&pThis->tLock);
    for (Iterator_141330D20 tIt = pThis->tThreads.Begin(); tIt.pNode; ++tIt)
    {
        Thread_141330D20* pThread = tIt.pNode->pThread;
        if (pThread->hThread)
        {
            CloseHandle(pThread->hThread);
            pThread->hThread = nullptr;
        }
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_0000000140545710(reinterpret_cast<Map_140545710*>(&pThis->tThreads));
    pThis->tCallback.Clear();
    pThis->pVtbl = g_00000001417F8770;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
