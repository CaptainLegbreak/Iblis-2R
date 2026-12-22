struct Lock_141374810
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_141374810
{
    Lock_141374810* pLock;

    LockGuard_141374810(Lock_141374810* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_141374810()
    {
        pLock->Unlock();
    }
};

struct Guarded_141374810
{
    char pad0[0x8];   // 0x00
    Lock_141374810* pLock;   // 0x08
    char pad10[0x90];   // 0x10
    void* pValue;   // 0xA0
};

// 0x0000000141374810
void sub_0000000141374810(Guarded_141374810* pThis, void* pValue)
{
    LockGuard_141374810 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
