class ILock_14135F7E0
{
public:
    virtual void Unknown00() = 0;
    virtual void Lock(int nFlags) = 0;
    virtual void Unlock() = 0;
};

struct LockGuard_14135F7E0
{
    ILock_14135F7E0* pLock;

    explicit LockGuard_14135F7E0(ILock_14135F7E0* pNewLock) : pLock(pNewLock) { pLock->Lock(0); }
    ~LockGuard_14135F7E0() { pLock->Unlock(); }
};

class Owner_14135F7E0
{
public:
    void* pVtbl;                    // 0x00
    char pad08[0x90];               // 0x08
    ILock_14135F7E0* pLock;         // 0x98
    char padA0[0x8];                // 0xA0
    void* pCurrent;                 // 0xA8

    void sub_000000014135F7E0(void* pNewCurrent);
};

// Swaps the current pointer under the owner's lock.
// 0x000000014135F7E0
void Owner_14135F7E0::sub_000000014135F7E0(void* pNewCurrent)
{
    LockGuard_14135F7E0 guard(pLock);
    pCurrent = pNewCurrent;
}
