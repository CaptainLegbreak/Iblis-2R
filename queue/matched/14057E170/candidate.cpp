// 0x000000014057E170  lane 2r-djd1
// Drops the object's shared reference held at +0x10/+0x18 (control block as in 0x140847080) and returns the object.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_000000014057E170
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_14057E170
{
    char aPadding[0x10];
    void* pObject;                              // 0x10
    RefCount_000000014057E170* pRefCount;       // 0x18

    Object_14057E170* ReleaseShared();
};

// 0x000000014057E170
Object_14057E170* Object_14057E170::ReleaseShared()
{
    RefCount_000000014057E170* pOld = pRefCount;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
    return this;
}
