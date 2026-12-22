extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141346BB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void Decwref()
    {
        long nWeaksLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nWeaksLeft - 1 == 0)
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

struct SharedPtr_141346BB0
{
    void* pObject;
    RefCount_141346BB0* pRep;

    SharedPtr_141346BB0() : pObject(0), pRep(0) {}

    ~SharedPtr_141346BB0()
    {
        if (pRep)
            pRep->Decref();
    }
};

struct Queue_141346BB0;
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) bool sub_0000000141346DE0(Queue_141346BB0* pThis, SharedPtr_141346BB0* pOut);   // 0x0000000141346DE0

// Pops entries until the queue is empty, dropping each one.
// 0x0000000141346BB0
void sub_0000000141346BB0(Queue_141346BB0* pThis)
{
    SharedPtr_141346BB0 tEntry;
    while (sub_0000000141346DE0(pThis, &tEntry))
    {
    }
}
