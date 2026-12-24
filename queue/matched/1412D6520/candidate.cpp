struct Lock_1412D6520
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1412D6520
{
    Lock_1412D6520* pLock;

    LockGuard_1412D6520(Lock_1412D6520* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1412D6520()
    {
        pLock->Unlock();
    }
};

struct Guarded_1412D6520
{
    char pad0[0x20];   // 0x00
    Lock_1412D6520* pLock;   // 0x20
    char pad28[0x28];   // 0x28
    void* pValue;   // 0x50
};

// 0x00000001412D6520
void sub_00000001412D6520(Guarded_1412D6520* pThis, void* pValue)
{
    LockGuard_1412D6520 tGuard(pThis->pLock);
    pThis->pValue = pValue;
}
