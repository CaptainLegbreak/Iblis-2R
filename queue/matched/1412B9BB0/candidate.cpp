extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Connection_1412B9BB0
{
    virtual void Slot0();
    virtual void Release();
    volatile long nRefs;                // 0x08
    char aPad0C[0x14];
    volatile int nState;                // 0x20
};

struct RefCount_1412B9BB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_1412B9BB0
{
    Connection_1412B9BB0* pConnection;  // 0x00
    void* p08;                          // 0x08
    RefCount_1412B9BB0* pRep;           // 0x10, weak reference
};

void sub_00000001407ACAE0(Connection_1412B9BB0* pConnection);   // 0x00000001407ACAE0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001407AF450(Connection_1412B9BB0* pConnection, int nFlags);   // 0x00000001407AF450
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Closes and releases the connection when it is in state 6, then drops the weak reference.
// 0x00000001412B9BB0
void sub_00000001412B9BB0(Handle_1412B9BB0* pThis)
{
    if (pThis->pConnection && pThis->pConnection->nState == 6)
    {
        sub_00000001407ACAE0(pThis->pConnection);
        sub_00000001407AF450(pThis->pConnection, 0);
        Connection_1412B9BB0* pConnection = pThis->pConnection;
        if (_InterlockedExchangeAdd(&pConnection->nRefs, -1) == 1)
            pConnection->Release();
        pThis->pConnection = 0;
    }
    RefCount_1412B9BB0* pRep = pThis->pRep;
    if (pRep)
    {
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
