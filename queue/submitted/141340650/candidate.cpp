extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Connection_141340650
{
    virtual void Slot0();
    virtual void Release();
    volatile long nRefs;                // 0x08
    char aPad0C[0x14];
    volatile int nState;                // 0x20
};

struct RefCount_141340650
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_141340650
{
    Connection_141340650* pConnection;  // 0x00
    void* p08;                          // 0x08
    RefCount_141340650* pRep;           // 0x10, weak reference
};

void sub_000000014081DC00(Connection_141340650* pConnection);   // 0x000000014081DC00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140820570(Connection_141340650* pConnection, int nFlags);   // 0x0000000140820570
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Closes and releases the connection when it is in state 6, then drops the weak reference.
// 0x0000000141340650
void sub_0000000141340650(Handle_141340650* pThis)
{
    if (pThis->pConnection && pThis->pConnection->nState == 6)
    {
        sub_000000014081DC00(pThis->pConnection);
        sub_0000000140820570(pThis->pConnection, 0);
        Connection_141340650* pConnection = pThis->pConnection;
        if (_InterlockedExchangeAdd(&pConnection->nRefs, -1) == 1)
            pConnection->Release();
        pThis->pConnection = 0;
    }
    RefCount_141340650* pRep = pThis->pRep;
    if (pRep)
    {
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
