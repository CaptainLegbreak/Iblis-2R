struct Lock_1412E0DF0
{
    virtual void Vfunc0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct LockGuard_1412E0DF0
{
    Lock_1412E0DF0* pLock;

    LockGuard_1412E0DF0(Lock_1412E0DF0* pLockIn) : pLock(pLockIn)
    {
        pLock->Lock(false);
    }

    ~LockGuard_1412E0DF0()
    {
        pLock->Unlock();
    }
};

struct Map_1412E2AD0;
void* sub_00000001412E2AD0(const Map_1412E2AD0* pMap, unsigned long long nKey);   // 0x00000001412E2AD0

struct Guarded_1412E0DF0
{
    char aUnknown00[0x28];
    Lock_1412E0DF0* pLock;                  // 0x28
    char aUnknown30[0x78 - 0x30];
    char tMap[0x28];                        // 0x78
};

// Looks a key up in the map under the lock.
// 0x00000001412E0DF0
void* sub_00000001412E0DF0(Guarded_1412E0DF0* pThis, unsigned long long nKey)
{
    LockGuard_1412E0DF0 tGuard(pThis->pLock);
    return sub_00000001412E2AD0(reinterpret_cast<const Map_1412E2AD0*>(pThis->tMap), nKey);
}
