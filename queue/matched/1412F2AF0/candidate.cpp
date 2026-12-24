struct Lock_1412F2AF0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Owner_1412F2AF0
{
    char pad00[0x20];
    Lock_1412F2AF0* pLock;    // 0x20
    char pad28[0x420 - 0x28];
    unsigned short tValue;    // 0x418
};

struct Guard_1412F2AF0
{
    Lock_1412F2AF0* pLock;
    explicit Guard_1412F2AF0(Lock_1412F2AF0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412F2AF0() { pLock->Unlock(); }
};

// Stores the value under the owner's lock.
// 0x00000001412F2AF0
void sub_00000001412F2AF0(Owner_1412F2AF0* pOwner, unsigned short tValue)
{
    Guard_1412F2AF0 tGuard(pOwner->pLock);
    pOwner->tValue = tValue;
}
