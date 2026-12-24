struct Lock_1412DE4D0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1412DE4D0
{
    Lock_1412DE4D0* pLock;

    LockGuard_1412DE4D0(Lock_1412DE4D0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1412DE4D0()
    {
        pLock->Unlock();
    }
};

struct Guarded_1412DE4D0
{
    char pad0[0x20];   // 0x00
    Lock_1412DE4D0* pLock;   // 0x20
    char pad28[0x18];   // 0x28
    void* pValue;   // 0x40
};

// 0x00000001412DE4D0
void sub_00000001412DE4D0(Guarded_1412DE4D0* pThis, void* pValue)
{
    LockGuard_1412DE4D0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
