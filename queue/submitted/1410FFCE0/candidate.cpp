typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
// Tells the listener (state 3) and hands the request to the target with a callback that calls 0x1410FF830 with this
// owner; with no listener or an empty request, detaches it with reason 3. The callback is built in place as
// 0x1400DD4D0 copies it: the captures, then the vtable.
// 0x00000001410FFCE0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct FunctionImplBase_1410FFCE0
{
    virtual void* Destroy(unsigned int nFlags);
};

struct Capture_1400DD4D0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

extern void* g_000000014171B3A8[];   // 0x000000014171B3A8

// The callable held in the function's own storage: a function pointer called with the captured owner.
struct Captures_1400DD4D0
{
    void (*pfnCallback)(void* pContext);    // 0x00
    Capture_1400DD4D0 tCapture;             // 0x08

    Captures_1400DD4D0() {}
    Captures_1400DD4D0(const Captures_1400DD4D0& tOther) : pfnCallback(tOther.pfnCallback), tCapture(tOther.tCapture) {}
};

struct Callable_1410FFCE0
{
    void** pVtbl;                           // 0x00
    Captures_1400DD4D0 tCaptures;           // 0x08
};

struct Function_1410FFCE0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase_1410FFCE0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_1410FFCE0*)(nValue & ~1ull) : (FunctionImplBase_1410FFCE0*)this;
    }
    ~Function_1410FFCE0()
    {
        FunctionImplBase_1410FFCE0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Listener_1410FFDD0;
struct ListenerVtbl_1410FFDD0
{
    void (*pfnDeletingDestructor)(Listener_1410FFDD0* pThis, unsigned int nFlags);   // 0x00
    void* apSlots[10];
    void (*pfnSetState)(Listener_1410FFDD0* pThis, int nId, int nState);           // 0x58
};
struct Listener_1410FFDD0
{
    ListenerVtbl_1410FFDD0* pVtbl;
};

struct Request_1410FFCE0
{
    void* p00;
    unsigned long long nSize;               // 0x08
};

struct Owner_1410FFDD0
{
    char unk0x00[0x30];
    void* pTarget;                          // 0x30
    char unk0x38[0x10];
    Listener_1410FFDD0* pListener;          // 0x48
    int nId;                                // 0x50
};

void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0
void sub_0000000141141BE0(void* pTarget, void* pArg, Request_1410FFCE0* pRequest, Function_1410FFCE0* pCallback);   // 0x0000000141141BE0
void sub_00000001410FF830(void* pContext);   // 0x00000001410FF830

// Tells the listener (state 3) and hands the request to the target with a callback that calls 0x1410FF830 with this
// owner; with no listener or an empty request, detaches it with reason 3. The callback is built in place as
// 0x1400DD4D0 copies it: the captures, then the vtable.
// 0x00000001410FFCE0
void sub_00000001410FFCE0(Owner_1410FFDD0* pOwner, Request_1410FFCE0* pRequest, void* pArg)
{
    Listener_1410FFDD0* pListener = pOwner->pListener;
    if (!pListener || !pRequest->nSize)
    {
        sub_00000001410FFDD0(pOwner, 3);
        return;
    }
    pListener->pVtbl->pfnSetState(pListener, pOwner->nId, 3);
    Captures_1400DD4D0 tCaptures;
    tCaptures.pfnCallback = sub_00000001410FF830;
    tCaptures.tCapture.pSecond = pOwner;
    Function_1410FFCE0 tCallback;
    Callable_1410FFCE0* pCallable = (Callable_1410FFCE0*)&tCallback;
    ::new (&pCallable->tCaptures) Captures_1400DD4D0(tCaptures);
    pCallable->pVtbl = g_000000014171B3A8;
    pOwner->nId = 3;
    sub_0000000141141BE0(pOwner->pTarget, pArg, pRequest, &tCallback);
}
