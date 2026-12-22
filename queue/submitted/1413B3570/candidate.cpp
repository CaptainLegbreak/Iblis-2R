#include <new>

struct PayloadInfo_14008F8C0;
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250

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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    Payload_1413832F0() {}
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    __forceinline ~Payload_1413832F0() { Clear(); }
    __forceinline void Swap(Payload_1413832F0& other) { sub_000000014111A250((PayloadSlot_14111A250*)this, (PayloadSlot_14111A250*)&other); }
    __forceinline IPayload_14008F8C0* Get() { return ((Slot_14008F8C0*)this)->Get(); }
    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    template <typename F> __forceinline Payload_1413832F0& operator=(const F& f);
    __forceinline void Assign(void** pVtbl)
    {
        Payload_1413832F0 tNew;
        *(void***)&tNew = pVtbl;
        Clear();
        sub_000000014008F8C0(&nValue, &tNew.nValue);
    }
};

// The function objects' tables.
extern void* g_00000001418044D8[];   // 0x00000001418044D8
extern void* g_0000000141804498[];   // 0x0000000141804498
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141804598[];   // 0x0000000141804598
extern void* g_0000000141804508[];   // 0x0000000141804508
extern void* g_00000001418045C8[];   // 0x00000001418045C8

struct ITransport_1413B3570;

// The function object a finished request calls: the caller's callback and the transport.
struct Handler_1413B3570
{
    Payload_1413832F0 tCallback;            // 0x00
    ITransport_1413B3570* pTransport;       // 0x28

    __forceinline Handler_1413B3570(const Payload_1413832F0& other, ITransport_1413B3570* p) : tCallback(other), pTransport(p) {}
    __forceinline Handler_1413B3570(const Handler_1413B3570& other) : tCallback(other.tCallback), pTransport(other.pTransport) {}
};
struct CallableBase_1413B3570
{
    void** pVtbl;                           // 0x00
    __forceinline CallableBase_1413B3570() : pVtbl(g_0000000141717548) {}
};
struct HandlerCallable_1413B3570 : CallableBase_1413B3570
{
    Handler_1413B3570 tFunction;            // 0x08

    __forceinline HandlerCallable_1413B3570(const Handler_1413B3570& other) : tFunction(other) { pVtbl = g_0000000141804598; }
};
struct NewPayload_1413B3570 : Payload_1413832F0
{
    __forceinline NewPayload_1413B3570(Handler_1413B3570 tFunction)
    {
        nValue = 1;
        void* pWhere = AllocPayload_14008F8C0(sizeof(HandlerCallable_1413B3570));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) HandlerCallable_1413B3570(tFunction);
    }
};
template <typename F> __forceinline Payload_1413832F0& Payload_1413832F0::operator=(const F& f) { NewPayload_1413B3570(f).Swap(*this); return *this; }
__forceinline void SwapIn_1413B3570(Payload_1413832F0* pSlot, const Handler_1413B3570& tFunction)
{
    NewPayload_1413B3570 tNew(tFunction);
    sub_000000014111A250((PayloadSlot_14111A250*)&tNew, (PayloadSlot_14111A250*)pSlot);
}
__forceinline void SwapIn_1413B3570(Payload_1413832F0* pSlot, void** pVtbl)
{
    Payload_1413832F0 tNew;
    *(void***)&tNew = pVtbl;
    sub_000000014111A250((PayloadSlot_14111A250*)&tNew, (PayloadSlot_14111A250*)pSlot);
}

__declspec(noreturn) void sub_00000001413995E0(const char* szExpression, const char* szFile, int nLine);   // 0x00000001413995E0
// iblis: differs the definition reads its three arguments through registers it never names; every caller passes them
#define RPC_ASSERT(expr, line) \
    if (!(expr)) \
        sub_00000001413995E0("ASSERT(" #expr ")", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", line)

struct Object_1413B3570
{
    char unk0x00[0x30];
    Payload_1413832F0 tCallback30;          // 0x30
    Payload_1413832F0 tCallback58;          // 0x58
    Payload_1413832F0 tCallback80;          // 0x80
    char unk0xa8[0x28];
    Payload_1413832F0 tCallbackD0;          // 0xD0
    Payload_1413832F0 tCallbackF8;          // 0xF8

    void Start(ITransport_1413B3570* transport, Payload_1413832F0& tCallback);
};

// Installs the request's callbacks: callback is what the answer goes to, over transport.
// 0x00000001413B3570
void Object_1413B3570::Start(ITransport_1413B3570* transport, Payload_1413832F0& tCallback)
{
    IPayload_14008F8C0* callback = tCallback.Get();
    if (callback)
    {
    if (transport)
    {
    Handler_1413B3570 tHandler(tCallback, transport);
    Payload_1413832F0* p58 = &tCallback58;
    tCallback30.Assign(g_00000001418044D8);
    p58->Assign(g_0000000141804498);
    tCallback80 = tHandler;
    SwapIn_1413B3570(&tCallbackD0, g_0000000141804508);
    SwapIn_1413B3570(&tCallbackF8, g_00000001418045C8);
    return;
    }
    sub_00000001413995E0("ASSERT(transport)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14B);
    }
    sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x14A);
}
