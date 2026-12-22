// Destructor body: deletes the owned object at +0x40, then drops the shared reference at +0x08/+0x10.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140C278A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};


struct Owned_0000000140C278A0
{
    virtual void Destroy(int nFlags);
};

struct Object_0000000140C278A0
{
    char unk0x00[0x08];
    void* pObject;                              // 0x08
    RefCount_0000000140C278A0* pRefCount;      // 0x10
    char unk0x18[0x28];
    Owned_0000000140C278A0* pOwned;             // 0x40
};

// 0x0000000140C278A0
void sub_0000000140C278A0(Object_0000000140C278A0* pThis)
{
    if (pThis->pOwned)
        pThis->pOwned->Destroy(1);
    RefCount_0000000140C278A0* pOld = pThis->pRefCount;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
}
