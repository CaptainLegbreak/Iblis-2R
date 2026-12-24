struct Lock_1412EC960
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Owner_1412EC960
{
    char pad00[0x20];
    Lock_1412EC960* pLock;    // 0x20
    char pad28[0x218 - 0x28];
    void* tValue;    // 0x218
};

struct Guard_1412EC960
{
    Lock_1412EC960* pLock;
    explicit Guard_1412EC960(Lock_1412EC960* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412EC960() { pLock->Unlock(); }
};

// Stores the value under the owner's lock.
// 0x00000001412EC960
void sub_00000001412EC960(Owner_1412EC960* pOwner, void* tValue)
{
    Guard_1412EC960 tGuard(pOwner->pLock);
    pOwner->tValue = tValue;
}
