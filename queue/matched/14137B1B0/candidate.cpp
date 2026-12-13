struct Lock_14137B1B0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Owner_14137B1B0
{
    char pad00[0x20];
    Lock_14137B1B0* pLock;    // 0x20
    char pad28[0x218 - 0x28];
    void* tValue;    // 0x218
};

struct Guard_14137B1B0
{
    Lock_14137B1B0* pLock;
    explicit Guard_14137B1B0(Lock_14137B1B0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14137B1B0() { pLock->Unlock(); }
};

// Stores the value under the owner's lock.
// 0x000000014137B1B0
void sub_000000014137B1B0(Owner_14137B1B0* pOwner, void* tValue)
{
    Guard_14137B1B0 tGuard(pOwner->pLock);
    pOwner->tValue = tValue;
}
