extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1414F2EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void DecWeak()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct SharedPtr_1414F2EE0
{
    void* pObject;                  // 0x00
    RefCount_1414F2EE0* pRep;       // 0x08

    SharedPtr_1414F2EE0(SharedPtr_1414F2EE0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }

    ~SharedPtr_1414F2EE0()
    {
        if (pRep)
            pRep->DecRef();
    }
};

struct Vector_1414F2EE0
{
    SharedPtr_1414F2EE0* pData;     // 0x00
    unsigned long long nCount;      // 0x08
};

// A bounded priority queue: a heap of shared entries.
struct Queue_1414F2EE0
{
    unsigned int nLimit;            // 0x00, 0: no limit
    unsigned int pad04;
    Vector_1414F2EE0 tHeap;         // 0x08
};

__declspec(noalias) void sub_000000014084BB80(Vector_1414F2EE0* pVector);   // 0x000000014084BB80
// iblis: differs LTCG folded the heap top (0) into the callee, which never reads r8; the unused fifth argument, the comparator, is left out
__declspec(noalias) void sub_00000001414EA150(SharedPtr_1414F2EE0* pFirst, long long nHole, long long nUnused, SharedPtr_1414F2EE0* pValue);   // 0x00000001414EA150

// The standard push_heap on the entries.
inline void PushHeap_1414F2EE0(SharedPtr_1414F2EE0* pFirst, SharedPtr_1414F2EE0* pLast)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        // non-original: the two unused words keep the stack room of the comparator argument that the call no longer passes
        struct Value
        {
            void* aRoom[2];
            SharedPtr_1414F2EE0 tEntry;
            Value(SharedPtr_1414F2EE0&& tOther) : tEntry(static_cast<SharedPtr_1414F2EE0&&>(tOther)) {}
        } tValue(static_cast<SharedPtr_1414F2EE0&&>(*--pLast));
        sub_00000001414EA150(pFirst, nCount - 1, nCount, &tValue.tEntry);
    }
}

// Adds an entry unless the queue is full, keeping the heap order.
// 0x00000001414F2EE0
bool sub_00000001414F2EE0(Queue_1414F2EE0* pThis)
{
    if (pThis->nLimit && pThis->tHeap.nCount >= pThis->nLimit)
        return false;
    Vector_1414F2EE0* pHeap = &pThis->tHeap;
    sub_000000014084BB80(pHeap);
    PushHeap_1414F2EE0(pHeap->pData, pHeap->pData + pHeap->nCount);
    return true;
}
