// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Payload_1412F4B00;
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_140BA1A90
{
    virtual void Destroy(int nFlags);
};
// A callable slot: inline, its vtable first, or on the heap behind a pointer whose lowest bit is set; 1 alone is empty.
struct Payload_1412F4B00
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    char aStorage[0x20];                    // 0x08
};
struct Callback_140BA1A90 : Payload_1412F4B00
{
    Callback_140BA1A90() {}
    Callback_140BA1A90(Callback_140BA1A90&& t) { sub_00000001400660D0(&nValue, &t.nValue); }
    Target_140BA1A90* Get()
    {
        return bHeap ? reinterpret_cast<Target_140BA1A90*>(nValue & ~1ull) : reinterpret_cast<Target_140BA1A90*>(this);
    }
    ~Callback_140BA1A90()
    {
        if (Target_140BA1A90* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
// What the caller wants called with the answer, and a word of its own.
struct Lambda_140BA1A90
{
    Callback_140BA1A90 tDone;               // 0x00
    unsigned long long n28;                 // 0x28

    Lambda_140BA1A90(Lambda_140BA1A90&& t) : tDone(static_cast<Callback_140BA1A90&&>(t.tDone)), n28(t.n28) {}
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169FFC8[];   // 0x000000014169FFC8
struct FunctorBase_140BA1A90
{
    void* const* pVtbl;                     // 0x00

    FunctorBase_140BA1A90() : pVtbl(g_000000014162B7F8) {}
};
struct Functor_140BA1A90 : FunctorBase_140BA1A90
{
    Lambda_140BA1A90 tLambda;               // 0x08

    Functor_140BA1A90(Lambda_140BA1A90&& t) : tLambda(static_cast<Lambda_140BA1A90&&>(t)) { pVtbl = g_000000014169FFC8; }
};
struct Handler_140BA1A90 : Callback_140BA1A90
{
    Handler_140BA1A90(Lambda_140BA1A90 t)
    {
        nValue = 1;
        void* const p = sub_0000000140B3AC60()->Allocate(sizeof(Functor_140BA1A90), 0x10);
        if (p != this)
            nValue = reinterpret_cast<unsigned long long>(p) | 1;
        ::new (p) Functor_140BA1A90(static_cast<Lambda_140BA1A90&&>(t));
    }
};
struct EmptyPayload_141326950 : Payload_1412F4B00
{
    __forceinline EmptyPayload_141326950() : Payload_1412F4B00() { nValue = 1; }
};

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

    __forceinline Request_141326950(int n, void* p) : nState(0), nId(n), nTypeId(0x4B1C3B85), pTarget(p) {}
};

void sub_0000000141328D10(Object_141326F00* pThis, Payload_1412F4B00& tHandler);   // 0x0000000141328D10
void sub_00000001413250D0(Object_1413250D0* pThis);   // 0x00000001413250D0

struct ILock_140BA1A90
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_140BA1A90
{
    ILock_140BA1A90* pLock;

    Guard_140BA1A90(ILock_140BA1A90* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_140BA1A90() { pLock->Unlock(); }
};
struct Client_140BA1A90
{
    void* pVtbl;                            // 0x00
    int nId;                                // 0x08
    ITarget_141326950* pChannel;            // 0x10
    void* p18;                              // 0x18
    ILock_140BA1A90* pLock;                 // 0x20

    void Request(void* pTarget, Lambda_140BA1A90&& tDone);
};

// Sends a request about pTarget, under the client's lock, whose answer goes to tDone.
// 0x0000000140BA1A90
void Client_140BA1A90::Request(void* pTarget, Lambda_140BA1A90&& tDone)
{
    Guard_140BA1A90 tGuard(pLock);
    Handler_140BA1A90 tHandler(static_cast<Lambda_140BA1A90&&>(tDone));
    Request_141326950 tRequest(nId, pTarget);
    sub_0000000141328D10((Object_141326F00*)&tRequest, tHandler);
    pChannel->Send((Object_141326F00*)&tRequest);
    sub_00000001413250D0((Object_1413250D0*)&tRequest);
}
