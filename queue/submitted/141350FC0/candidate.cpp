// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_141350FC0
{
    virtual void Destroy(int nFlags);
    virtual void Call(const int& nWhat);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141350FC0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_141350FC0* Get() const
    {
        return bHeap ? reinterpret_cast<Target_141350FC0*>(aWords[0] & ~1ull) : reinterpret_cast<Target_141350FC0*>(const_cast<Callback_141350FC0*>(this));
    }
    void Reset()
    {
        if (Target_141350FC0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_141350FC0() { Reset(); }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
struct Context_141350FC0
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char unk0x0AC[0x179 - 0xAC];
    bool b179;                              // 0x179
    int nTimeout;                           // 0x17C

    bool IsBound() const { return (nFlags >> 4) & 1; }
};
struct ContextPtr_141350FC0
{
    Context_141350FC0* p;                  // 0x00

    Context_141350FC0* operator->() const
    {
        if (p && p->IsBound() && g_0000000141EBD620)
            GetCurrentThreadId();
        return p;
    }
};
struct Client_141350FC0;
void sub_0000000141351550(void* pClient);   // 0x0000000141351550
struct Client_141356120;
void sub_0000000141356120(Client_141356120* pClient);   // 0x0000000141356120
struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910
struct Timers_141350FC0
{
    virtual unsigned long long Start(const String_140035890& tName, int nMilliseconds, const Callback_141350FC0& tCallback);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Client_141350FC0
{
    char unk0x000[0x180];
    void* pSocket;                          // 0x180
    char unk0x188[0x10];
    Timers_141350FC0* pTimers;             // 0x198
    char unk0x1A0[0x1F8 - 0x1A0];
    ContextPtr_141350FC0 tContext;         // 0x1F8
    char unk0x200[0x2A0 - 0x200];
    Callback_141350FC0 tOnState;           // 0x2A0
    char unk0x2C8[0x10];
    unsigned long long nTimer;              // 0x2D8
};
struct Bound_141350FC0
{
    Client_141350FC0* pClient;             // 0x00
};
struct ImplBase_141350FC0
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_141350FC0 : ImplBase_141350FC0, Bound_141350FC0
{
    Impl_141350FC0(const Bound_141350FC0& t) : Bound_141350FC0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141350FC0 : Callback_141350FC0
{
    Callback2_141350FC0(const Bound_141350FC0& t) { new (aWords) Impl_141350FC0(t); }
};
struct Closure_141350FC0
{
    Client_141350FC0* pClient;             // 0x00
};

// The connection is gone: fails what waits, tells the state's callback, and starts the timer for the next try.
// 0x0000000141350FC0
void sub_0000000141350FC0(Closure_141350FC0* pClosure)
{
    sub_0000000141351550(pClosure->pClient);
    sub_0000000141356120(reinterpret_cast<Client_141356120*>(pClosure->pClient));
    if (pClosure->pClient->tOnState.Get())
    {
        const int nState = 2;
        pClosure->pClient->tOnState.Get()->Call(nState);
    }
    if (pClosure->pClient->pSocket)
    {
        pClosure->pClient->pTimers->Cancel(pClosure->pClient->nTimer);
        Client_141350FC0* pClient = pClosure->pClient;
        pClosure->pClient->nTimer = pClient->pTimers->Start(String_140035890("WebsocketRpcClient::Reconnect", 29), pClient->tContext->nTimeout, Callback2_141350FC0(Bound_141350FC0{pClient}));
    }
    sub_00000001404D4910(reinterpret_cast<SharedPtr_1404D4910*>(&pClosure->pClient->pSocket));
}
