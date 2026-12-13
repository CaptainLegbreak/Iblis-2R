struct Lock_141368C40
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_141368C40
{
    Lock_141368C40* pLock;

    LockGuard_141368C40(Lock_141368C40* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_141368C40()
    {
        pLock->Unlock();
    }
};

struct Guarded_141368C40
{
    char pad0[0x8];   // 0x00
    Lock_141368C40* pLock;   // 0x08
    char pad10[0x18];   // 0x10
    void* pValue;   // 0x28
};

// 0x0000000141368C40
void sub_0000000141368C40(Guarded_141368C40* pThis, void* pValue)
{
    LockGuard_141368C40 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
