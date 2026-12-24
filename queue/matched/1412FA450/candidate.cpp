struct Lock_1412FA450
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Owner_1412FA450
{
    char pad00[0x20];
    Lock_1412FA450* pLock;    // 0x20
    char pad28[0x290 - 0x28];
    void* tValue;    // 0x290
};

struct Guard_1412FA450
{
    Lock_1412FA450* pLock;
    explicit Guard_1412FA450(Lock_1412FA450* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412FA450() { pLock->Unlock(); }
};

// Stores the value under the owner's lock.
// 0x00000001412FA450
void sub_00000001412FA450(Owner_1412FA450* pOwner, void* tValue)
{
    Guard_1412FA450 tGuard(pOwner->pLock);
    pOwner->tValue = tValue;
}
