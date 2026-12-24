struct Lock_1412ACCE0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1412ACCE0
{
    Lock_1412ACCE0* pLock;

    LockGuard_1412ACCE0(Lock_1412ACCE0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1412ACCE0()
    {
        pLock->Unlock();
    }
};

struct Guarded_1412ACCE0
{
    char pad0[0x10];   // 0x00
    Lock_1412ACCE0* pLock;   // 0x10
    char pad18[0x18];   // 0x18
    void* pValue;   // 0x30
};

// 0x00000001412ACCE0
void sub_00000001412ACCE0(Guarded_1412ACCE0* pThis, void* pValue)
{
    LockGuard_1412ACCE0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
