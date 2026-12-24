struct Lock_1412E0BD0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1412E0BD0
{
    Lock_1412E0BD0* pLock;

    LockGuard_1412E0BD0(Lock_1412E0BD0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1412E0BD0()
    {
        pLock->Unlock();
    }
};

struct Guarded_1412E0BD0
{
    char pad0[0x28];   // 0x00
    Lock_1412E0BD0* pLock;   // 0x28
    char pad30[0x8];   // 0x30
    void* pValue;   // 0x38
};

// 0x00000001412E0BD0
void sub_00000001412E0BD0(Guarded_1412E0BD0* pThis, void* pValue)
{
    LockGuard_1412E0BD0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
