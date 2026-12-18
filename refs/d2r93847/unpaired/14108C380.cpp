// Clears the pending pointer at +0x30 atomically, then fills the result through virtual function 5 of the object
// at +0x28; returns the result.

extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

struct sub_000000014108C380_Target;

struct sub_000000014108C380_TargetVTable
{
    void* pfUnknown[5];                                                                       // +0x00
    void* (*pfFunction)(sub_000000014108C380_Target* pThis, void* pResult);                          // +0x28
};

struct sub_000000014108C380_Target
{
    sub_000000014108C380_TargetVTable* pVTable;             // +0x00
};

struct sub_000000014108C380_Owner
{
    char _unk0x00[0x28];
    sub_000000014108C380_Target* pTarget;                   // +0x28
    void* volatile pPending;                         // +0x30
};

// 0x000000014108C380
void* sub_000000014108C380(sub_000000014108C380_Owner* pOwner, void* pResult)
{
    _InterlockedExchangePointer(&pOwner->pPending, nullptr);
    pOwner->pTarget->pVTable->pfFunction(pOwner->pTarget, pResult);
    return pResult;
}
