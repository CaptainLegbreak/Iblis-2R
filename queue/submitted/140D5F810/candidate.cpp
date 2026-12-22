// Destroys a sound engine entry: runs its finish callback, resets its handle and index, drops its shared reference,
// clears its callback block and count, then the shared reference's own destructor runs (finding it empty).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140D5F810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140D5F810
{
    void* pObject;                          // 0x00
    RefCount_140D5F810* pRep;               // 0x08

    void Reset()
    {
        RefCount_140D5F810* pOld = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                pOld->DeleteThis();
        }
    }
    ~SharedPtr_140D5F810()
    {
        RefCount_140D5F810* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

typedef void (*Callback_140D5F810)(void* pContext);

struct Entry_140D5F810
{
    char unk0x00[0x10];
    void* pHandle;                          // 0x10
    int nIndex;                             // 0x18
    int nCount;                             // 0x1C
    char unk0x20[0x60];
    SharedPtr_140D5F810 tShared;            // 0x80
    char unk0x90[0x30];
    void* pC0;                              // 0xC0
    void* pC8;                              // 0xC8
    void* pD0;                              // 0xD0
    void* pD8;                              // 0xD8
    Callback_140D5F810 pfnFinish;           // 0xE0
    void* pFinishContext;                   // 0xE8

    ~Entry_140D5F810()
    {
        if (pfnFinish)
            pfnFinish(pFinishContext);
        pHandle = nullptr;
        nIndex = -1;
        tShared.Reset();
        pC0 = nullptr;
        pC8 = nullptr;
        pD0 = nullptr;
        pD8 = nullptr;
        pfnFinish = nullptr;
        pFinishContext = nullptr;
        nCount = 0;
    }
};

// 0x0000000140D5F810
void sub_0000000140D5F810(Entry_140D5F810* pEntry)
{
    pEntry->~Entry_140D5F810();
}
