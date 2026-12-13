extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
struct RefCount140C278A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};
struct IOwned140C278A0
{
    virtual void DeletingDestructor(int nFlags);
};
struct Object140C278A0
{
    char _unk0x00[0x10];
    RefCount140C278A0* pRefCount;
    char _unk0x18[0x28];
    IOwned140C278A0* pOwned;
};

// Destructor: deletes the owned object and drops the shared reference.
// 0x0000000140C278A0
void sub_0000000140C278A0(Object140C278A0* pObject)
{
    if (pObject->pOwned)
    {
        pObject->pOwned->DeletingDestructor(1);
    }
    RefCount140C278A0* pRefCount = pObject->pRefCount;
    if (pRefCount)
    {
        if (_InterlockedDecrement(&pRefCount->nUses) == 0)
        {
            pRefCount->Destroy();
            if (_InterlockedDecrement(&pRefCount->nWeaks) == 0)
            {
                pRefCount->DeleteThis();
            }
        }
    }
}
