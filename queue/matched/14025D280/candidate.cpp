extern "C" long _InterlockedCompareExchange(long volatile* Destination, long Exchange, long Comparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14025D280
{
    virtual void Slot0();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_14025E1B0
{
    char data[0xB8];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300
};

struct Entry_14025D280
{
    void* p00;                          // 0x00
    Payload_14025E1B0 tPayload;         // 0x08
    void* pObject;                      // 0xC0
    RefCount_14025D280* pRep;           // 0xC8

    Entry_14025D280(const Entry_14025D280& other);
};

// Copies the entry; the shared object is taken only while it is still alive (a weak reference locked), else left null.
// 0x000000014025D280
Entry_14025D280::Entry_14025D280(const Entry_14025D280& other) : p00(other.p00), tPayload(other.tPayload)
{
    pObject = other.pObject;
    RefCount_14025D280* pOtherRep = other.pRep;
    pRep = pOtherRep;
    if (pOtherRep)
    {
        long nCount = pOtherRep->nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&pOtherRep->nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return;
            nCount = nOld;
        }
        pObject = 0;
    }
}
