// Drops the object's shared reference.
extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

class RefCount_140D5F7C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;
    long volatile nWeaks;
};

struct Owner_140D5F7C0
{
    char aPad0[0x18];
    RefCount_140D5F7C0* pRefCount;
};

// 0x0000000140D5F7C0
void sub_0000000140D5F7C0(Owner_140D5F7C0* pOwner)
{
    RefCount_140D5F7C0* pRefCount = pOwner->pRefCount;
    if (pRefCount)
    {
        if (_InterlockedDecrement(&pRefCount->nUses) == 0)
        {
            pRefCount->Destroy();
            if (_InterlockedDecrement(&pRefCount->nWeaks) == 0)
                pRefCount->DeleteThis();
        }
    }
}
