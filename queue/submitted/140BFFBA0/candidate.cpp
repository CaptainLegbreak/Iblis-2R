#include <new>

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
inline void* AllocPayload(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416A4E08[];   // 0x00000001416A4E08

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
// A callable slot. Bit 0 set: a pointer to the object on the heap (1 alone is empty); clear: the object lives in the slot itself.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Payload_1412F4B00() {}
    __forceinline Payload_1412F4B00(const Payload_1412F4B00& other) { sub_00000001400660D0(&nValue, &other.nValue); }
    template <typename F> __forceinline Payload_1412F4B00(F tFunction, int);
    __forceinline IPayload_14007FF80* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this; }
    __forceinline ~Payload_1412F4B00()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct PlainPayload
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptyPayload_141326950 : PlainPayload
{
    __forceinline EmptyPayload_141326950() : PlainPayload() { nValue = 1; }
};
// The answer's handler, kept for later.
struct Handler
{
    Payload_1412F4B00 tHandler;             // 0x00

    __forceinline Handler(const Payload_1412F4B00& t) : tHandler(t) {}
    __forceinline Handler(Handler&& o) : tHandler(o.tHandler) {}
    __forceinline ~Handler() {}
};
template <typename F>
struct Callable
{
    void* pVtbl;                            // 0x00
    F tFunction;                            // 0x08

    __forceinline Callable(F&& t) : pVtbl(g_000000014162B7F8), tFunction(static_cast<F&&>(t)) { pVtbl = g_00000001416A4E08; }
};
template <typename F>
__forceinline Payload_1412F4B00::Payload_1412F4B00(F tFunction, int)
{
    nValue = 1;
    void* pWhere = AllocPayload(sizeof(Callable<F>));
    if (pWhere != this)
        nValue = (unsigned long long)pWhere | 1;
    new (pWhere) Callable<F>(static_cast<F&&>(tFunction));
}

// Blizzard's string, empty in its inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};

struct Object_141326F00;
struct ITarget_141326950
{
    virtual void Slot0();
    virtual void Send(Object_141326F00* pRequest);
};
struct Object_1413250D0;

struct Shared_141326950
{
    void* pObject;
    void* pShared;
    __forceinline Shared_141326950() : pObject(nullptr), pShared(nullptr) {}
};

// A request: its number, its type's id and its callbacks.
struct Request_141326950
{
    int nState;                             // 0x00
    int nId;                                // 0x04
    unsigned int nTypeId;                   // 0x08
    void* pTarget;                          // 0x10
    EmptyPayload_141326950 tCallback18;     // 0x18
    EmptyPayload_141326950 tCallback40;     // 0x40
    String_1400357E0 tString68;             // 0x68
    String_1400357E0 tString90;             // 0x90
    EmptyPayload_141326950 tCallbackB8;     // 0xB8
    Shared_141326950 tOwner;                // 0xE0

    __forceinline Request_141326950(int n, void* p) : nState(0), nId(n), nTypeId(0x3487CD60), pTarget(p) {}
};

void sub_0000000141368330(Object_141326F00* pThis, Payload_1412F4B00& tHandler);   // 0x0000000141368330
void sub_00000001413250D0(Object_1413250D0* pThis);   // 0x00000001413250D0

__forceinline Handler MakeHandler(const Payload_1412F4B00& t) { return Handler(t); }
__forceinline Payload_1412F4B00 Bind(const Payload_1412F4B00& t) { return Payload_1412F4B00(Handler(t), 0); }
struct IOwner
{
    virtual void Slot0();
    virtual void Enter(int nFlags);
    virtual void Leave();
};
struct Client_140BFFBA0
{
    int nId;                                // 0x00
    ITarget_141326950* pChannel;            // 0x08
    void* p10;                              // 0x10
    IOwner* pOwner;                         // 0x18

    void sub_0000000140BFFBA0(void* pTarget, const Payload_1412F4B00& tHandler);
};
// Keeps the owner busy while a call lasts.
struct Busy
{
    IOwner* pOwner;

    __forceinline Busy(IOwner* p) : pOwner(p) { pOwner->Enter(0); } 
    __forceinline ~Busy() { pOwner->Leave(); }
};

// Sends a request about pTarget whose answer goes to tHandler, and keeps the owner busy meanwhile.
// 0x0000000140BFFBA0
void Client_140BFFBA0::sub_0000000140BFFBA0(void* pTarget, const Payload_1412F4B00& tHandler)
{
    Busy tBusy(pOwner);
    Payload_1412F4B00 tCallback(Handler(tHandler), 0);
    Request_141326950 tRequest(nId, pTarget);
    sub_0000000141368330((Object_141326F00*)&tRequest, tCallback);
    pChannel->Send((Object_141326F00*)&tRequest);
    sub_00000001413250D0((Object_1413250D0*)&tRequest);
}
