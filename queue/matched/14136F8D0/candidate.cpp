struct Lock_14136F8D0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_14136F8D0
{
    Lock_14136F8D0* pLock;

    LockGuard_14136F8D0(Lock_14136F8D0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_14136F8D0()
    {
        pLock->Unlock();
    }
};

struct Guarded_14136F8D0
{
    char pad0[0x28];   // 0x00
    Lock_14136F8D0* pLock;   // 0x28
    char pad30[0x8];   // 0x30
    void* pValue;   // 0x38
};

// 0x000000014136F8D0
void sub_000000014136F8D0(Guarded_14136F8D0* pThis, void* pValue)
{
    LockGuard_14136F8D0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
