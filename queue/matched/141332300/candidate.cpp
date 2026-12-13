struct Lock_141332300
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_141332300
{
    Lock_141332300* pLock;

    LockGuard_141332300(Lock_141332300* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_141332300()
    {
        pLock->Unlock();
    }
};

struct Guarded_141332300
{
    char pad0[0x20];   // 0x00
    Lock_141332300* pLock;   // 0x20
    char pad28[0x10];   // 0x28
    void* pValue;   // 0x38
};

// 0x0000000141332300
void sub_0000000141332300(Guarded_141332300* pThis, void* pValue)
{
    LockGuard_141332300 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
