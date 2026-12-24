struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Handler_140C1A160
{
    virtual void Slot0();
    virtual void Reset();
};

struct Listener_140C1A160
{
    virtual void Notify();
};

// A handler kept inline, or behind a pointer tagged with bit 0.
struct HandlerSlot_140C1A160
{
    unsigned long long nValue;              // 0x00
    char pad08[0x28 - 0x08];

    Handler_140C1A160* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<Handler_140C1A160*>(nValue & ~1ull);
        return reinterpret_cast<Handler_140C1A160*>(this);
    }
};

struct InsertResult_140AA1760
{
    void* pNode;
    void* pBucket;
    bool bInserted;
};

struct Set_140AA1760
{
    char pad00[0x20];
    // 0x0000000140AA1760
    InsertResult_140AA1760 sub_0000000140AA1760(const unsigned long long& nKey);
};

struct Manager_C84210
{
    char pad0[0x3D58];
    Set_140AA1760 tPending;                 // 0x3D58
    Listener_140C1A160* aListeners[0x2B];   // 0x3D78
    _RTL_SRWLOCK tLock;                     // 0x3ED0
    HandlerSlot_140C1A160 aHandlers[0x2B];  // 0x3ED8
};

Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0

// 0x0000000140C1A160
void sub_0000000140C1A160(unsigned long long nIndex)
{
    Manager_C84210* pManager = sub_0000000140C088E0();
    AcquireSRWLockExclusive(&pManager->tLock);
    if (nIndex < 0x2B)
    {
        pManager->aHandlers[nIndex].Get()->Reset();
        unsigned long long nKey = nIndex;
        pManager->aListeners[nIndex]->Notify();
        pManager->tPending.sub_0000000140AA1760(nKey);
    }
    ReleaseSRWLockExclusive(&pManager->tLock);
}
