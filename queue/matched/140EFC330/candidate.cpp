extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

struct Counted_140EFC330
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;   // 0x08
};

struct Object_140E862C0
{
    char pad00[0x60];
    void* pFirst;                 // 0x60
    void* pSecond;                // 0x68
    char pad70[0x8];
    Counted_140EFC330* pCounted;  // 0x78
};

void sub_0000000140E862C0(Object_140E862C0* pThis);   // 0x0000000140E862C0

// Clears the cached pointers, drops the counted reference, then finishes the reset.
// 0x0000000140EFC330
void sub_0000000140EFC330(Object_140E862C0* pOwner)
{
    pOwner->pFirst = 0;
    pOwner->pSecond = 0;
    Counted_140EFC330* pCounted = pOwner->pCounted;
    if (pCounted)
    {
        pOwner->pCounted = 0;
        if (_InterlockedExchangeAdd(&pCounted->nRefCount, -1) == 1)
            pCounted->Destroy();
    }
    sub_0000000140E862C0(pOwner);
}
