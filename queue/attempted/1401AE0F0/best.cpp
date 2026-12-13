// Drops a shared reference: when the last use goes the object is destroyed, and when the last weak reference goes
// the control block deletes itself.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1401AE0F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;       // 0x08
    volatile long nWeaks;      // 0x0C

    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }

    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
};

struct Shared_1401AE0F0
{
    void* pObject;                 // 0x00
    RefCount_1401AE0F0* pRep;      // 0x08
};

// 0x00000001401AE0F0
void sub_00000001401AE0F0(void* pObject)
{
    RefCount_1401AE0F0* pRep = ((Shared_1401AE0F0*)pObject)->pRep;
    if (pRep)
        pRep->Decref();
}
