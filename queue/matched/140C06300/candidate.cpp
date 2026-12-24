struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchange)

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct BufferArray_14009FD50;
void sub_000000014009FD50(BufferArray_14009FD50* pArray);   // 0x000000014009FD50

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A callback kept in place, or on the heap when bit 0 of its first word is set.
struct Callback_140C06300
{
    virtual void Destroy(bool bFree);
    virtual void Invoke(void* pArgument);
};

union StoredCallback_140C06300
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callback_140C06300* Get()
    {
        return bHeap ? (Callback_140C06300*)(nValue & ~1ull) : (Callback_140C06300*)this;
    }
};

struct State_140C06300
{
    char pad000000[0x508198];
    volatile long nPhase;                   // +0x508198
    char pad50819C[0xD4];
    _RTL_SRWLOCK tLock;                     // +0x508270
    char aBuffers[0x18];                    // +0x508278
    char aArgument[8];                      // +0x508290
    void* pResult;                          // +0x508298
    char pad5082A0[8];
    StoredCallback_140C06300 tCallback;     // +0x5082A8
};

struct RegistryView_140C06300
{
    char pad000000[0x508590];
    State_140C06300* pState;                // +0x508590
};

// When the pending request has finished (phase 4), hands its result to the stored callback, frees the buffers,
// destroys the callback and moves the request to phase 3.
// 0x0000000140C06300
void sub_0000000140C06300()
{
    State_140C06300* pState = reinterpret_cast<RegistryView_140C06300*>(sub_0000000140B8B7B0())->pState;
    if (!pState)
        return;
    AcquireSRWLockExclusive(&pState->tLock);
    if (_InterlockedCompareExchange(&pState->nPhase, -1, 4) == 4)
    {
        if (pState->tCallback.Get())
            pState->tCallback.Get()->Invoke(pState->aArgument);
        sub_000000014009FD50(reinterpret_cast<BufferArray_14009FD50*>(pState->aBuffers));
        pState->pResult = nullptr;
        if (Callback_140C06300* pCallback = pState->tCallback.Get())
        {
            pCallback->Destroy(false);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(&pState->tCallback));
        }
        _InterlockedExchange(&pState->nPhase, 3);
    }
    ReleaseSRWLockExclusive(&pState->tLock);
}
