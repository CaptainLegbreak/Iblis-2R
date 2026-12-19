extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct AsyncOp_140B2DC00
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

struct AsyncOpRef_140B2DC00
{
    AsyncOp_140B2DC00* pOp;           // 0x00
    AsyncOp_140B2DC00** ppSlot;       // 0x08
};

struct AsyncOpTable_140B2DC00
{
    AsyncOpRef_140B2DC00 sub_0000000140B2C930(long long nOp);   // 0x0000000140B2C930
};

struct Tact_140B2DC00
{
    char _unk0x00[8];
    AsyncOpTable_140B2DC00 tOps;      // 0x08
};

// Cancels one async operation of the tact instance and drops its slot, logging when there is no instance.
// 0x0000000140B2DC00
void sub_0000000140B2DC00(Tact_140B2DC00* pTact, long long nOp)
{
    if (!pTact)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to cancel async op. Invalid tact instance.");
        return;
    }
    AsyncOpRef_140B2DC00 tRef = pTact->tOps.sub_0000000140B2C930(nOp);
    AsyncOp_140B2DC00* pOp = tRef.pOp;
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
