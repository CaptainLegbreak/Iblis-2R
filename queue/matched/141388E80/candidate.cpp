struct Lock_141388E80
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Owner_141388E80
{
    char pad00[0x20];
    Lock_141388E80* pLock;    // 0x20
    char pad28[0x290 - 0x28];
    void* tValue;    // 0x290
};

struct Guard_141388E80
{
    Lock_141388E80* pLock;
    explicit Guard_141388E80(Lock_141388E80* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141388E80() { pLock->Unlock(); }
};

// Stores the value under the owner's lock.
// 0x0000000141388E80
void sub_0000000141388E80(Owner_141388E80* pOwner, void* tValue)
{
    Guard_141388E80 tGuard(pOwner->pLock);
    pOwner->tValue = tValue;
}
