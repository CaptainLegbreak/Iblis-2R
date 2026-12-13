extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_140C74990
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }
    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
};

struct Owner_140C74990
{
    unsigned char aUnknown00[0x58];
    void* pObject;         // 0x58
    RefCount_140C74990* pRep;     // 0x58+8
};

// Drops the owner's shared reference.
// 0x0000000140C74990
void sub_0000000140C74990(Owner_140C74990* pOwner)
{
    RefCount_140C74990* pRep = pOwner->pRep;
    pOwner->pObject = nullptr;
    pOwner->pRep = nullptr;
    if (pRep)
        pRep->Decref();
}
