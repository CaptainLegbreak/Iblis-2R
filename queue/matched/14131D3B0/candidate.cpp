extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_14131D3B0
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;  // 0x08
    long volatile nWeaks; // 0x0C
};

struct Body_14131D3B0
{
    char aUnk000[0x110];
    void* pWeak;                      // 0x110
    RefCount_14131D3B0* pWeakCount;   // 0x118
    void* pShared;                    // 0x120
    RefCount_14131D3B0* pSharedCount; // 0x128
};

struct Owner_14131D3B0
{
    char aUnk00[0x10];
    Body_14131D3B0 tBody; // 0x10
};

struct Object_141314400
{
    ~Object_141314400();   // 0x0000000141314400
};

// Drops the body's shared and weak references, then destroys the rest of the body.
// 0x000000014131D3B0
void sub_000000014131D3B0(Owner_14131D3B0* pOwner)
{
    Body_14131D3B0* pBody = &pOwner->tBody;
    RefCount_14131D3B0* pSharedLocal = pBody->pSharedCount;
    RefCount_14131D3B0*& pShared = pSharedLocal;
    if (pShared && _InterlockedExchangeAdd(&pShared->nUses, -1) == 1)
    {
        pShared->Destroy();
        if (_InterlockedExchangeAdd(&pShared->nWeaks, -1) == 1)
            pShared->DeleteThis();
    }
    RefCount_14131D3B0* pWeakLocal = pBody->pWeakCount;
    RefCount_14131D3B0*& pWeak = pWeakLocal;
    if (pWeak)
    {
        long nWeaks = _InterlockedExchangeAdd(&pWeak->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pWeak->DeleteThis();
    }
    reinterpret_cast<Object_141314400*>(pBody)->~Object_141314400();
}
