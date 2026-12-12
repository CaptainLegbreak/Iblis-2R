struct Lock_1413337B0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1413337B0
{
    Lock_1413337B0* pLock;

    LockGuard_1413337B0(Lock_1413337B0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1413337B0()
    {
        pLock->Unlock();
    }
};

struct Guarded_1413337B0
{
    char pad0[0x10];   // 0x00
    Lock_1413337B0* pLock;   // 0x10
    char pad18[0x18];   // 0x18
    void* pValue;   // 0x30
};

// 0x00000001413337B0
void sub_00000001413337B0(Guarded_1413337B0* pThis, void* pValue)
{
    LockGuard_1413337B0 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
