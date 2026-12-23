// When the owner is set, locks the weak listener and notifies it, then hands the owner to sub_000000014081FE40.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

class RefCount_141349770
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

class Listener_141349770
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Notify();
};

// A strong reference made by locking a weak one; empty when the object is gone.
struct Locked_141349770
{
    Listener_141349770* pObject;
    RefCount_141349770* pRefCount;

    template <class Weak>
    explicit Locked_141349770(const Weak& tWeak) : pObject(0), pRefCount(0)
    {
        RefCount_141349770* pCount = tWeak.pRefCount;
        if (!pCount)
            return;
        long nCount;
        do
        {
            nCount = pCount->nUses;
            if (nCount == 0)
                return;
        } while (_InterlockedCompareExchange(&pCount->nUses, nCount + 1, nCount) != nCount);
        pObject = tWeak.pObject;
        pRefCount = pCount;
    }

    ~Locked_141349770()
    {
        RefCount_141349770* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Connection_140822BE0;
void sub_000000014081FE40(Connection_140822BE0* pConnection);   // 0x000000014081FE40

// A weak reference to the listener.
struct WeakPtr_141349770
{
    Listener_141349770* pObject;            // 0x00
    RefCount_141349770* pRefCount;          // 0x08
};

struct Object_141349770
{
    char aUnknown00[0x20];
    WeakPtr_141349770 tListener;            // 0x20
    char aUnknown30[0x40];
    void* pOwner;                           // 0x70
};

// 0x0000000141349770
void sub_0000000141349770(Object_141349770* pThis)
{
    if (!pThis->pOwner)
        return;
    {
        Locked_141349770 tLocked(pThis->tListener);
        if (tLocked.pObject)
            tLocked.pObject->Notify();
    }
    sub_000000014081FE40((Connection_140822BE0*)pThis->pOwner);
}
