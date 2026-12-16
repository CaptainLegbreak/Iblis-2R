extern "C" long _InterlockedCompareExchange(long volatile* Destination, long Exchange, long Comparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1402A4FD0
{
    virtual void Slot0();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Entry_1402A4FD0
{
    void* p00;                          // 0x00
    Payload_1402A5F00 tPayload;         // 0x08
    void* pObject;                      // 0xC0
    RefCount_1402A4FD0* pRep;           // 0xC8

    Entry_1402A4FD0(const Entry_1402A4FD0& other);
};

// Copies the entry; the shared object is taken only while it is still alive (a weak reference locked), else left null.
// 0x00000001402A4FD0
Entry_1402A4FD0::Entry_1402A4FD0(const Entry_1402A4FD0& other) : p00(other.p00), tPayload(other.tPayload)
{
    pObject = other.pObject;
    RefCount_1402A4FD0* pOtherRep = other.pRep;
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
