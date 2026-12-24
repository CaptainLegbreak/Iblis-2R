#include <new>

struct PayloadInfo_14007FF80;
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    Payload_1412F4B00() {}
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
    __forceinline ~Payload_1412F4B00() { Clear(); }
    __forceinline void Swap(Payload_1412F4B00& other) { sub_0000000141095C00((PayloadSlot_141095C00*)this, (PayloadSlot_141095C00*)&other); }
    __forceinline IPayload_14007FF80* Get() { return ((Slot_14007FF80*)this)->Get(); }
    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    template <typename F> __forceinline Payload_1412F4B00& operator=(const F& f);
    __forceinline void Assign(void** pVtbl)
    {
        Payload_1412F4B00 tNew;
        *(void***)&tNew = pVtbl;
        Clear();
        sub_000000014007FF80(&nValue, &tNew.nValue);
    }
};

// The function objects' tables.
extern void* g_00000001417175D8[];   // 0x00000001417175D8
extern void* g_00000001417175A8[];   // 0x00000001417175A8
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141717698[];   // 0x0000000141717698
extern void* g_0000000141717608[];   // 0x0000000141717608
extern void* g_00000001417176C8[];   // 0x00000001417176C8

struct ITransport_141325200;

// The function object a finished request calls: the caller's callback and the transport.
struct Handler_141325200
{
    Payload_1412F4B00 tCallback;            // 0x00
    ITransport_141325200* pTransport;       // 0x28

    __forceinline Handler_141325200(const Payload_1412F4B00& other, ITransport_141325200* p) : tCallback(other), pTransport(p) {}
    __forceinline Handler_141325200(const Handler_141325200& other) : tCallback(other.tCallback), pTransport(other.pTransport) {}
};
struct CallableBase_141325200
{
    void** pVtbl;                           // 0x00
    __forceinline CallableBase_141325200() : pVtbl(g_000000014162B7F8) {}
};
struct HandlerCallable_141325200 : CallableBase_141325200
{
    Handler_141325200 tFunction;            // 0x08

    __forceinline HandlerCallable_141325200(const Handler_141325200& other) : tFunction(other) { pVtbl = g_0000000141717698; }
};
struct NewPayload_141325200 : Payload_1412F4B00
{
    __forceinline NewPayload_141325200(Handler_141325200 tFunction)
    {
        nValue = 1;
        void* pWhere = AllocPayload_14007FF80(sizeof(HandlerCallable_141325200));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) HandlerCallable_141325200(tFunction);
    }
};
template <typename F> __forceinline Payload_1412F4B00& Payload_1412F4B00::operator=(const F& f) { NewPayload_141325200(f).Swap(*this); return *this; }
__forceinline void SwapIn_141325200(Payload_1412F4B00* pSlot, const Handler_141325200& tFunction)
{
    NewPayload_141325200 tNew(tFunction);
    sub_0000000141095C00((PayloadSlot_141095C00*)&tNew, (PayloadSlot_141095C00*)pSlot);
}
__forceinline void SwapIn_141325200(Payload_1412F4B00* pSlot, void** pVtbl)
{
    Payload_1412F4B00 tNew;
    *(void***)&tNew = pVtbl;
    sub_0000000141095C00((PayloadSlot_141095C00*)&tNew, (PayloadSlot_141095C00*)pSlot);
}

__declspec(noreturn) void sub_000000014130A780(const char* szExpression, const char* szFile, int nLine);   // 0x000000014130A780
// iblis: differs the definition reads its three arguments through registers it never names; every caller passes them
#define RPC_ASSERT(expr, line) \
    if (!(expr)) \
        sub_000000014130A780("ASSERT(" #expr ")", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", line)

struct Object_141325200
{
    char unk0x00[0x30];
    Payload_1412F4B00 tCallback30;          // 0x30
    Payload_1412F4B00 tCallback58;          // 0x58
    Payload_1412F4B00 tCallback80;          // 0x80
    char unk0xa8[0x28];
    Payload_1412F4B00 tCallbackD0;          // 0xD0
    Payload_1412F4B00 tCallbackF8;          // 0xF8

    void Start(ITransport_141325200* transport, Payload_1412F4B00& tCallback);
};

// Installs the request's callbacks: callback is what the answer goes to, over transport.
// 0x0000000141325200
void Object_141325200::Start(ITransport_141325200* transport, Payload_1412F4B00& tCallback)
{
    IPayload_14007FF80* callback = tCallback.Get();
    if (callback)
    {
    if (transport)
    {
    Handler_141325200 tHandler(tCallback, transport);
    Payload_1412F4B00* p58 = &tCallback58;
    tCallback30.Assign(g_00000001417175D8);
    p58->Assign(g_00000001417175A8);
    tCallback80 = tHandler;
    SwapIn_141325200(&tCallbackD0, g_0000000141717608);
    SwapIn_141325200(&tCallbackF8, g_00000001417176C8);
    return;
    }
    sub_000000014130A780("ASSERT(transport)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14B);
    }
    sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14A);
}
