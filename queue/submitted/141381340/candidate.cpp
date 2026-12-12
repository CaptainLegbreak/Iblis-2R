struct Lock_141381340
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Owner_141381340
{
    char pad00[0x20];
    Lock_141381340* pLock;    // 0x20
    char pad28[0x418 - 0x28];
    unsigned short tValue;    // 0x418
};

struct Guard_141381340
{
    Lock_141381340* pLock;
    explicit Guard_141381340(Lock_141381340* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141381340() { pLock->Unlock(); }
};

// Stores the value under the owner's lock.
// 0x0000000141381340
void sub_0000000141381340(Owner_141381340* pOwner, unsigned short tValue)
{
    Guard_141381340 tGuard(pOwner->pLock);
    pOwner->tValue = tValue;
}
