// Resets a shared pointer: clears both halves, then drops the strong and weak counts of the old block.
extern "C" long _InterlockedDecrement(long volatile* pnValue);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1404D4910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }

    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct SharedPtr_1404D4910
{
    void* pObject;                          // 0x00
    RefCount_1404D4910* pRep;               // 0x08
};

// 0x00000001404D4910
void sub_00000001404D4910(SharedPtr_1404D4910* pThis)
{
    pThis->pObject = nullptr;
    RefCount_1404D4910* pRep = pThis->pRep;
    pThis->pRep = nullptr;
    if (pRep)
        pRep->Decref();
}
