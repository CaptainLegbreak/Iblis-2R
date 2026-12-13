struct Lock_14136CEF0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_14136CEF0
{
    Lock_14136CEF0* pLock;

    LockGuard_14136CEF0(Lock_14136CEF0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_14136CEF0()
    {
        pLock->Unlock();
    }
};

struct Guarded_14136CEF0
{
    char pad0[0x20];   // 0x00
    Lock_14136CEF0* pLock;   // 0x20
    char pad28[0x18];   // 0x28
    void* pValue;   // 0x40
};

// 0x000000014136CEF0
void sub_000000014136CEF0(Guarded_14136CEF0* pThis, void* pValue)
{
    LockGuard_14136CEF0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
