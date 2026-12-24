extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct AsyncOp_140AB3C20
{
    virtual void Slot0();
    virtual void Destroy();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Cancel();
    long volatile nRefs;              // 0x08
    char _unk0x0C[0x26];
    bool bCancelled;                  // 0x32
};

struct AsyncOpRef_140AB3C20
{
    AsyncOp_140AB3C20* pOp;           // 0x00
    AsyncOp_140AB3C20** ppSlot;       // 0x08
};

struct AsyncOpTable_140AB3C20
{
    AsyncOpRef_140AB3C20 sub_0000000140AB2890(long long nOp);   // 0x0000000140AB2890
};

struct Tact_140AB3C20
{
    char _unk0x00[8];
    AsyncOpTable_140AB3C20 tOps;      // 0x08
};

// Cancels one async operation of the tact instance and drops its slot, logging when there is no instance.
// 0x0000000140AB3C20
void sub_0000000140AB3C20(Tact_140AB3C20* pTact, long long nOp)
{
    if (!pTact)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to cancel async op. Invalid tact instance.");
        return;
    }
    AsyncOpRef_140AB3C20 tRef = pTact->tOps.sub_0000000140AB2890(nOp);
    AsyncOp_140AB3C20* pOp = tRef.pOp;
    if (pOp)
    {
        pOp->bCancelled = true;
        pOp->Cancel();
    }
    if (tRef.ppSlot)
        *tRef.ppSlot = nullptr;
    if (pOp && _InterlockedExchangeAdd(&pOp->nRefs, -1) == 1)
        tRef.pOp->Destroy();
}
