extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_1414E9B70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Decwref()
    {
        long nOldWeaks = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nOldWeaks - 1 == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};

// A shared pointer (object, control block), as std::shared_ptr lays it out.
struct Shared_1414E9B70
{
    void* pObject;                          // 0x00
    RefCount_1414E9B70* pRep;               // 0x08

    Shared_1414E9B70(Shared_1414E9B70&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    Shared_1414E9B70& operator=(Shared_1414E9B70&& tOther)
    {
        RefCount_1414E9B70* pNewRep = tOther.pRep;
        tOther.pRep = nullptr;
        void* pNewObject = tOther.pObject;
        tOther.pObject = nullptr;
        RefCount_1414E9B70* pOldRep = pRep;
        pObject = pNewObject;
        pRep = pNewRep;
        if (pOldRep)
            pOldRep->Decref();
        return *this;
    }
    ~Shared_1414E9B70()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1414E9B70* pCount = pRep;
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

struct Less_1414E9B70
{
    bool bUnused;
};

void sub_00000001414E9FC0(Shared_1414E9B70* pFirst, long long nHole, long long nBottom, Shared_1414E9B70&& tValue, Less_1414E9B70 tLess);   // 0x00000001414E9FC0

// A priority queue of shared pointers on a vector, with its comparator after the vector.
struct Queue_1414E9B70
{
    Shared_1414E9B70* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    Less_1414E9B70 tLess;                   // 0x18
};

// Pops the top: moves the last element out, puts the top in its place, sifts the moved value down from the root,
// then drops the last slot.
// 0x00000001414E9B70
void sub_00000001414E9B70(Queue_1414E9B70* pQueue)
{
    Shared_1414E9B70* pFirst = pQueue->pData;
    unsigned long long nBytes = pQueue->nSize * sizeof(Shared_1414E9B70);
    Shared_1414E9B70* pLast = (Shared_1414E9B70*)((char*)pFirst + nBytes);
    Less_1414E9B70 tLess = pQueue->tLess;
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        --pLast;
        Shared_1414E9B70 tValue(static_cast<Shared_1414E9B70&&>(*pLast));
        *pLast = static_cast<Shared_1414E9B70&&>(*pFirst);
        sub_00000001414E9FC0(pFirst, 0, nCount - 1, static_cast<Shared_1414E9B70&&>(tValue), tLess);
    }
    --pQueue->nSize;
    Shared_1414E9B70* pBack = (Shared_1414E9B70*)((char*)pQueue->pData + pQueue->nSize * sizeof(Shared_1414E9B70));
    RefCount_1414E9B70* pRep = pBack->pRep;
    if (pRep)
        pRep->Decref();
}
