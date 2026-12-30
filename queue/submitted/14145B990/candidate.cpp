// iblis: std:c++17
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
template<class T> __forceinline T&& Move(T& t) { return static_cast<T&&>(t); }
template <class U> __forceinline void Exchange(U& a, U& b) { U t = a; a = b; b = t; }
template <class T>
struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
    __forceinline void Swap(Shared& t)
    {
        T* const p = t.pObject;
        t.pObject = pObject;
        pObject = p;
        IRefCount* const r = t.pRep;
        t.pRep = pRep;
        pRep = r;
    }
    __forceinline Shared& operator=(Shared&& t)
    {
        Shared tTaken(Move(t));
        Exchange(pObject, tTaken.pObject);
        Exchange(pRep, tTaken.pRep);
        return *this;
    }
};
struct Task_14145B990
{
    char a00[0xa8];
    int nPriority;                          // 0xa8
    unsigned long long nOrder;              // 0xb0
};
typedef Shared<Task_14145B990> TaskPtr;
typedef long long Diff;

// The heap order: a smaller priority sorts lower, and of equal ones the later task does.
struct TaskLess
{
    __forceinline bool operator()(const TaskPtr& a, const TaskPtr& b) const
    {
        const Task_14145B990* const pA = a.pObject;
        const Task_14145B990* const pB = b.pObject;
        if (!pA)
            return pB != nullptr;
        if (!pB)
            return false;
        if (pA->nPriority == pB->nPriority)
            return pA->nOrder > pB->nOrder;
        return pA->nPriority < pB->nPriority;
    }
};
void sub_000000014145BB20(TaskPtr* pFirst, Diff nPosition, Diff nTop, TaskPtr* pValue, const TaskLess& tLess);   // 0x000000014145BB20
// iblis: differs the other caller leaves out the comparator, which the callee never reads; this one passes its own on, in the same stack slot

// Heap: moves the hole at the top down to a leaf, then lifts the value from there.
// 0x000000014145B990
void sub_000000014145B990(TaskPtr* pFirst, Diff nTop, Diff nSize, TaskPtr&& tValue, const TaskLess& tLess)
{
    Diff nPosition = 0;
    Diff nChild = 2;
    for (; nChild < nSize; nChild = 2 * nChild + 2)
    {
        if (TaskLess()(*(pFirst + nChild), *(pFirst + (nChild - 1))))
            --nChild;
        *(pFirst + nPosition) = Move(*(pFirst + nChild));
        nPosition = nChild;
    }
    if (nChild == nSize)
    {
        *(pFirst + nPosition) = Move(*(pFirst + (nChild - 1)));
        nPosition = nChild - 1;
    }
    sub_000000014145BB20(pFirst, nPosition, 0, &tValue, tLess);
}
