typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
// Tells the listener (state 3) and hands the request to the target with a callback that calls 0x14107B280 with this
// owner; with no listener or an empty request, detaches it with reason 3. The callback is built in place as
// 0x1400C5CC0 copies it: the captures, then the vtable.
// 0x000000014107B730

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct FunctionImplBase_14107B730
{
    virtual void* Destroy(unsigned int nFlags);
};

struct Capture_1400C5CC0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

extern void* g_000000014162FAC8[];   // 0x000000014162FAC8

// The callable held in the function's own storage: a function pointer called with the captured owner.
struct Captures_1400C5CC0
{
    void (*pfnCallback)(void* pContext);    // 0x00
    Capture_1400C5CC0 tCapture;             // 0x08

    Captures_1400C5CC0() {}
    Captures_1400C5CC0(const Captures_1400C5CC0& tOther) : pfnCallback(tOther.pfnCallback), tCapture(tOther.tCapture) {}
};

struct Callable_14107B730
{
    void** pVtbl;                           // 0x00
    Captures_1400C5CC0 tCaptures;           // 0x08
};

struct Function_14107B730
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase_14107B730* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_14107B730*)(nValue & ~1ull) : (FunctionImplBase_14107B730*)this;
    }
    ~Function_14107B730()
    {
        FunctionImplBase_14107B730* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Listener_14107B820;
struct ListenerVtbl_14107B820
{
    void (*pfnDeletingDestructor)(Listener_14107B820* pThis, unsigned int nFlags);   // 0x00
    void* apSlots[10];
    void (*pfnSetState)(Listener_14107B820* pThis, int nId, int nState);           // 0x58
};
struct Listener_14107B820
{
    ListenerVtbl_14107B820* pVtbl;
};

struct Request_14107B730
{
    void* p00;
    unsigned long long nSize;               // 0x08
};

struct Owner_14107B820
{
    char unk0x00[0x30];
    void* pTarget;                          // 0x30
    char unk0x38[0x10];
    Listener_14107B820* pListener;          // 0x48
    int nId;                                // 0x50
};

void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820
void sub_00000001410BD5A0(void* pTarget, void* pArg, Request_14107B730* pRequest, Function_14107B730* pCallback);   // 0x00000001410BD5A0
void sub_000000014107B280(void* pContext);   // 0x000000014107B280

// Tells the listener (state 3) and hands the request to the target with a callback that calls 0x14107B280 with this
// owner; with no listener or an empty request, detaches it with reason 3. The callback is built in place as
// 0x1400C5CC0 copies it: the captures, then the vtable.
// 0x000000014107B730
void sub_000000014107B730(Owner_14107B820* pOwner, Request_14107B730* pRequest, void* pArg)
{
    Listener_14107B820* pListener = pOwner->pListener;
    if (!pListener || !pRequest->nSize)
    {
        sub_000000014107B820(pOwner, 3);
        return;
    }
    pListener->pVtbl->pfnSetState(pListener, pOwner->nId, 3);
    Captures_1400C5CC0 tCaptures;
    tCaptures.pfnCallback = sub_000000014107B280;
    tCaptures.tCapture.pSecond = pOwner;
    Function_14107B730 tCallback;
    Callable_14107B730* pCallable = (Callable_14107B730*)&tCallback;
    ::new (&pCallable->tCaptures) Captures_1400C5CC0(tCaptures);
    pCallable->pVtbl = g_000000014162FAC8;
    pOwner->nId = 3;
    sub_00000001410BD5A0(pOwner->pTarget, pArg, pRequest, &tCallback);
}
