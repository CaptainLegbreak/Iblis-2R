extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1412BFEC0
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

struct SharedPtr_1412BFEC0
{
    void* pObject;
    RefCount_1412BFEC0* pRep;

    SharedPtr_1412BFEC0() : pObject(0), pRep(0) {}

    ~SharedPtr_1412BFEC0()
    {
        if (pRep)
            pRep->Decref();
    }
};

struct Queue_1412BFEC0;
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) bool sub_00000001412C00F0(Queue_1412BFEC0* pThis, SharedPtr_1412BFEC0* pOut);   // 0x00000001412C00F0

// Pops entries until the queue is empty, dropping each one.
// 0x00000001412BFEC0
void sub_00000001412BFEC0(Queue_1412BFEC0* pThis)
{
    SharedPtr_1412BFEC0 tEntry;
    while (sub_00000001412C00F0(pThis, &tEntry))
    {
    }
}
