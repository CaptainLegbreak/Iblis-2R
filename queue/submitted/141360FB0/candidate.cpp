struct Lock_141360FB0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_141360FB0
{
    Lock_141360FB0* pLock;

    LockGuard_141360FB0(Lock_141360FB0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_141360FB0()
    {
        pLock->Unlock();
    }
};

struct Guarded_141360FB0
{
    char pad0[0x20];   // 0x00
    Lock_141360FB0* pLock;   // 0x20
    char pad28[0x28];   // 0x28
    void* pValue;   // 0x50
};

// 0x0000000141360FB0
void sub_0000000141360FB0(Guarded_141360FB0* pThis, void* pValue)
{
    LockGuard_141360FB0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
