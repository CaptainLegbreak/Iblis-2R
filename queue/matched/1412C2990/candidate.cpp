// When the owner is set, locks the weak listener and notifies it, then hands the owner to sub_00000001407AED20.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

class RefCount_1412C2990
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

class Listener_1412C2990
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Notify();
};

// A strong reference made by locking a weak one; empty when the object is gone.
struct Locked_1412C2990
{
    Listener_1412C2990* pObject;
    RefCount_1412C2990* pRefCount;

    template <class Weak>
    explicit Locked_1412C2990(const Weak& tWeak) : pObject(0), pRefCount(0)
    {
        RefCount_1412C2990* pCount = tWeak.pRefCount;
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

    ~Locked_1412C2990()
    {
        RefCount_1412C2990* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Connection_1407B1AC0;
void sub_00000001407AED20(Connection_1407B1AC0* pConnection);   // 0x00000001407AED20

// A weak reference to the listener.
struct WeakPtr_1412C2990
{
    Listener_1412C2990* pObject;            // 0x00
    RefCount_1412C2990* pRefCount;          // 0x08
};

struct Object_1412C2990
{
    char aUnknown00[0x20];
    WeakPtr_1412C2990 tListener;            // 0x20
    char aUnknown30[0x40];
    void* pOwner;                           // 0x70
};

// 0x00000001412C2990
void sub_00000001412C2990(Object_1412C2990* pThis)
{
    if (!pThis->pOwner)
        return;
    {
        Locked_1412C2990 tLocked(pThis->tListener);
        if (tLocked.pObject)
            tLocked.pObject->Notify();
    }
    sub_00000001407AED20((Connection_1407B1AC0*)pThis->pOwner);
}
