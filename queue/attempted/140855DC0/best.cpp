extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_140855DC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C

    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

extern const char g_0000000141759F28[];   // 0x0000000141759F28
void sub_000000014088BA30(void* pObj, int nFlags);   // 0x000000014088BA30

struct Object_140855DC0
{
    const void* pVtbl;              // 0x00
    char _unk0x08[0x18];
    void* pOwned;                   // 0x20
    void* pShared;                  // 0x28
    RefCount_140855DC0* pRep;       // 0x30
};

// Destructor body: resets the vtable, drops the shared reference at +0x28 and deletes the owned object at +0x20.
// 0x0000000140855DC0
void sub_0000000140855DC0(Object_140855DC0* pThis)
{
    pThis->pVtbl = g_0000000141759F28;
    if (pThis->pRep)
        pThis->pRep->Decref();
    if (pThis->pOwned)
        sub_000000014088BA30(pThis->pOwned, 1);
}
