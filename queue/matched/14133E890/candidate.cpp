extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Node_14133E890
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0x0A8, bit 4: checked for its owning thread
    char pad0AC[0x179 - 0xAC];
    bool bReady;                            // 0x179

    bool HasFlag(int n) const { return (nFlags >> n) & 1; }

    // A thread check whose result is not used in this build.
    void CheckThread() const
    {
        if (HasFlag(4))
        {
            long long nChecker = *static_cast<volatile long long*>((long long*)&g_0000000141EBD620);   // non-original: volatile keeps the load into a register
            if (nChecker)
                GetCurrentThreadId();
        }
    }
};

struct RefCount_14133E890
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// What the lookup returns: a weak reference and whether it was found.
struct Result_14133E890
{
    void* pObject;                          // 0x00
    RefCount_14133E890* pRefCount;          // 0x08
    bool bFound;                            // 0x10
    unsigned char aPad[7];

    ~Result_14133E890()
    {
        if (bFound)
        {
            RefCount_14133E890* pCount = pRefCount;
            if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Key_14133E890
{
    virtual void Slot0();
    virtual void* Get();
};

struct Finder_14133E890;
struct FinderVtbl_14133E890
{
    void* pSlots[3];
    Result_14133E890* (*Find)(Finder_14133E890* pThis, Result_14133E890* pResult, void* pKey, float fValue);
};
struct Finder_14133E890
{
    const FinderVtbl_14133E890* pVtbl;
};

struct Owner_14133E890
{
    char pad000[0xE8];
    Node_14133E890* pSecond;                // 0x0E8
    char pad0F0[0x08];
    Node_14133E890* pFirst;                 // 0x0F8
    char pad100[0x1F8 - 0x100];
    Finder_14133E890* pFinder;              // 0x1F8

    bool Has(Key_14133E890* pKey, float fValue);
};


// 0x000000014133E890
bool Owner_14133E890::Has(Key_14133E890* pKey, float fValue)
{
    if (pFirst)
        pFirst->CheckThread();
    if (!pFirst->bReady)
        return false;
    if (pSecond)
        pSecond->CheckThread();
    if (!pSecond->bReady)
        return false;
    Finder_14133E890* pTarget = pFinder;
    Result_14133E890* (*pfnFind)(Finder_14133E890*, Result_14133E890*, void*, float) = pTarget->pVtbl->Find;
    Result_14133E890 tResult;
    return pfnFind(pTarget, &tResult, pKey->Get(), fValue)->bFound;
}
