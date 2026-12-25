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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
extern const char g_000000014170B0E8[];   // 0x000000014170B0E8
extern const char g_000000014170B1A0[];   // 0x000000014170B1A0

struct D2FileTimeStrc
{
    unsigned long dwLowDateTime;            // 0x00
    unsigned long dwHighDateTime;           // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Handler_1412AA270
{
    virtual void Destroy(int nFlags);
};
struct Function_1412AA270
{
    unsigned long long nWord;

    __forceinline void Clear()
    {
        Handler_1412AA270* p = (*reinterpret_cast<const unsigned char*>(&nWord) & 1) ? reinterpret_cast<Handler_1412AA270*>(nWord & ~1ULL) : reinterpret_cast<Handler_1412AA270*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Thread_1412AA270
{
    void* hThread;                          // 0x00
};
struct Node_1412AA270
{
    Node_1412AA270* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Thread_1412AA270* pThread;              // 0x10
    void* pRep;                             // 0x18
};
struct Iterator_1412AA270
{
    Node_1412AA270* pNode;                  // 0x00
    Node_1412AA270** ppBucket;              // 0x08
    Node_1412AA270** ppEnd;                 // 0x10

    Iterator_1412AA270& operator++()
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
struct Map_1412AA270
{
    unsigned long long nBuckets;            // 0x00
    Node_1412AA270** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1412AA270 Begin()
    {
        OneMember<Iterator_1412AA270> tIt;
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

struct Threads_1412AA270
{
    const void* pVtbl;                      // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    Function_1412AA270 tCallback;           // 0x10
    char pad18[0x20];
    Map_1412AA270 tThreads;                 // 0x38
};

// Scalar deleting destructor: closes every thread handle under the lock (the two times around it are read
// and not used), destroys the map and the callback, then
// frees the object when bit 0 is set.
// 0x00000001412AA270
Threads_1412AA270* sub_00000001412AA270(Threads_1412AA270* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014170B0E8;
    AcquireSRWLockExclusive(&pThis->tLock);
    D2FileTimeStrc tStart;
    g_0000000141C2D868(&tStart);
    for (Iterator_1412AA270 tIt = pThis->tThreads.Begin(); tIt.pNode; ++tIt)
    {
        Thread_1412AA270* pThread = tIt.pNode->pThread;
        if (pThread->hThread)
        {
            CloseHandle(pThread->hThread);
            pThread->hThread = nullptr;
        }
    }
    D2FileTimeStrc tEnd;
    g_0000000141C2D868(&tEnd);
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(&pThis->tThreads));
    pThis->tCallback.Clear();
    pThis->pVtbl = g_000000014170B1A0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
