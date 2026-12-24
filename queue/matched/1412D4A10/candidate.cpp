class ILock_1412D4A10
{
public:
    virtual void Unknown00() = 0;
    virtual void Lock(int nFlags) = 0;
    virtual void Unlock() = 0;
};

struct LockGuard_1412D4A10
{
    ILock_1412D4A10* pLock;

    explicit LockGuard_1412D4A10(ILock_1412D4A10* pNewLock) : pLock(pNewLock) { pLock->Lock(0); }
    ~LockGuard_1412D4A10() { pLock->Unlock(); }
};

class Owner_1412D4A10
{
public:
    void* pVtbl;                    // 0x00
    char pad08[0x90];               // 0x08
    ILock_1412D4A10* pLock;         // 0x98
    char padA0[0x8];                // 0xA0
    void* pCurrent;                 // 0xA8

    void sub_00000001412D4A10(void* pNewCurrent);
};

// Swaps the current pointer under the owner's lock.
// 0x00000001412D4A10
void Owner_1412D4A10::sub_00000001412D4A10(void* pNewCurrent)
{
    LockGuard_1412D4A10 guard(pLock);
    pCurrent = pNewCurrent;
}
