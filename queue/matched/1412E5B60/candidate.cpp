struct Lock_1412E5B60
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1412E5B60
{
    Lock_1412E5B60* pLock;

    LockGuard_1412E5B60(Lock_1412E5B60* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1412E5B60()
    {
        pLock->Unlock();
    }
};

struct Guarded_1412E5B60
{
    char pad0[0x8];   // 0x00
    Lock_1412E5B60* pLock;   // 0x08
    char pad10[0x90];   // 0x10
    void* pValue;   // 0xA0
};

// 0x00000001412E5B60
void sub_00000001412E5B60(Guarded_1412E5B60* pThis, void* pValue)
{
    LockGuard_1412E5B60 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
