// iblis: std:c++17
// non-original: a member held in a one-field class; it only changes how the compiler numbers the loads
template<class T> struct Held { T v; Held() = default; __forceinline Held(T x) : v(x) {} __forceinline operator T&() { return v; } __forceinline operator const T&() const { return v; } __forceinline T operator->() const { return v; } };
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct RefCount_140703C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();             // 0x10
    virtual void DeleteThis();          // 0x18
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_140703C50
{
    void* p;
    RefCount_140703C50* pRep;

    void Reset()
    {
        RefCount_140703C50* pOld = pRep;
        p = nullptr;
        pRep = nullptr;
        if (pOld)
            pOld->Release();
    }
};

struct Registry_1405A7200;

typedef void (*Listener_140703C50)(void* pData, Registry_1405A7200* pRegistry, unsigned int nEntity);

struct Delegate_140703C50
{
    Listener_140703C50 pfn;
    void* pData;
};

class Pool_1405A7200
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned long long nPos);   // +0x08

    Held<unsigned int**> ppSparse;                // 0x08
    char pad10[0x20 - 0x10];
    unsigned int* pPackedBegin;             // 0x20
    Held<unsigned int*> pPackedEnd;               // 0x28
    char pad30[0x38 - 0x30];
    Shared_140703C50* pInstances;           // 0x38
    char pad40[0x68 - 0x40];
    Delegate_140703C50* pDestroyBegin;      // 0x68
    Delegate_140703C50* pDestroyEnd;        // 0x70

    unsigned int& SparseRef(unsigned int nEntity)
    {
        return ppSparse[((unsigned long long)nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    Shared_140703C50& Get(unsigned int nEntity)
    {
        return pInstances[SparseRef(nEntity)];
    }
    void Remove(Registry_1405A7200* pRegistry, unsigned int nEntity)
    {
        for (Delegate_140703C50* p = pDestroyBegin, *pEnd = pDestroyEnd; p != pEnd; ++p)
            p->pfn(p->pData, pRegistry, nEntity);
        unsigned int& nRef = SparseRef(nEntity);
        const unsigned int nPos = nRef;
        const unsigned int nLast = pPackedEnd[-1];
        SparseRef(nLast) = nPos;
        pPackedBegin[nPos] = nLast;
        nRef = 0xFFFFF;
        --pPackedEnd;
        SwapAndPop(nPos);
    }
};

struct Registry_1405A7200
{
    Pool_1405A7200& Assure();   // 0x00000001405A7200
};

struct Node_140703C50
{
    unsigned int nEntity;                   // 0x00
    Node_140703C50* pChildren;              // 0x08
    unsigned long long nChildren;           // 0x10
    char pad18[0x20 - 0x18];
};

// Tears down a node tree depth-first: each child first, then the node's component reference is dropped and the
// component is removed from its pool (on_destroy listeners run, then the sparse set swaps the last entity in).
// 0x0000000140703C50
void sub_0000000140703C50(Node_140703C50* pNode, Registry_1405A7200* pRegistry)
{
    for (Node_140703C50* p = pNode->pChildren, *pEnd = p + pNode->nChildren; p != pEnd; ++p)
        sub_0000000140703C50(p, pRegistry);
    unsigned int nEntity = pNode->nEntity;
    pRegistry->Assure().Get(nEntity).Reset();
    nEntity = pNode->nEntity;
    pRegistry->Assure().Remove(pRegistry, nEntity);
}
