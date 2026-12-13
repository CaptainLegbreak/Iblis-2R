// A destructor: sets its vtable, then releases the shared control block held at +0x20.
extern "C" long _InterlockedDecrement(long volatile* pnValue);
#pragma intrinsic(_InterlockedDecrement)

extern const char g_0000000141812C68[];   // 0x0000000141812C68

struct RefCount_141439B10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Object_141439B10
{
    const void* pVtbl;
    char unk0x08[0x18 - 0x08];
    void* pShared;                          // 0x18
    RefCount_141439B10* pRep;               // 0x20
};

// 0x0000000141439B10
void sub_0000000141439B10(Object_141439B10* pThis)
{
    pThis->pVtbl = g_0000000141812C68;
    RefCount_141439B10* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedDecrement(&pRep->nUses) == 0)
        {
            pRep->Destroy();
            if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                pRep->DeleteThis();
        }
    }
}
