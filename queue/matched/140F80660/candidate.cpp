extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

struct Counted_140F80660
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;   // 0x08
};

struct Object_140F0A5F0
{
    char pad00[0x60];
    void* pFirst;                 // 0x60
    void* pSecond;                // 0x68
    char pad70[0x8];
    Counted_140F80660* pCounted;  // 0x78
};

void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// Clears the cached pointers, drops the counted reference, then finishes the reset.
// 0x0000000140F80660
void sub_0000000140F80660(Object_140F0A5F0* pOwner)
{
    pOwner->pFirst = 0;
    pOwner->pSecond = 0;
    Counted_140F80660* pCounted = pOwner->pCounted;
    if (pCounted)
    {
        pOwner->pCounted = 0;
        if (_InterlockedExchangeAdd(&pCounted->nRefCount, -1) == 1)
            pCounted->Destroy();
    }
    sub_0000000140F0A5F0(pOwner);
}
