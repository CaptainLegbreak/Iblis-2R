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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412CFB20
{
    virtual void Destroy(int nFlags);
    virtual void Call(const int& nWhat);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412CFB20
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412CFB20* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412CFB20*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412CFB20*>(const_cast<Callback_1412CFB20*>(this));
    }
    void Reset()
    {
        if (Target_1412CFB20* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1412CFB20() { Reset(); }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
struct Context_1412CFB20
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char unk0x0AC[0x179 - 0xAC];
    bool b179;                              // 0x179
    int nTimeout;                           // 0x17C

    bool IsBound() const { return (nFlags >> 4) & 1; }
};
struct ContextPtr_1412CFB20
{
    Context_1412CFB20* p;                  // 0x00

    Context_1412CFB20* operator->() const
    {
        if (p && p->IsBound() && g_0000000141DCE268)
            GetCurrentThreadId();
        return p;
    }
};
struct Client_1412CFB20;
void sub_00000001412D00D0(void* pClient);   // 0x00000001412D00D0
struct Client_1412CAA80;
void sub_00000001412CAA80(Client_1412CAA80* pClient);   // 0x00000001412CAA80
struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0
struct Timers_1412CFB20
{
    virtual unsigned long long Start(const String_1400357E0& tName, int nMilliseconds, const Callback_1412CFB20& tCallback);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Client_1412CFB20
{
    char unk0x000[0x180];
    void* pSocket;                          // 0x180
    char unk0x188[0x10];
    Timers_1412CFB20* pTimers;             // 0x198
    char unk0x1A0[0x1F8 - 0x1A0];
    ContextPtr_1412CFB20 tContext;         // 0x1F8
    char unk0x200[0x2A0 - 0x200];
    Callback_1412CFB20 tOnState;           // 0x2A0
    char unk0x2C8[0x10];
    unsigned long long nTimer;              // 0x2D8
};
struct Bound_1412CFB20
{
    Client_1412CFB20* pClient;             // 0x00
};
struct ImplBase_1412CFB20
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
// The callable: its captures behind its vtable.
struct Impl_1412CFB20 : ImplBase_1412CFB20, Bound_1412CFB20
{
    Impl_1412CFB20(const Bound_1412CFB20& t) : Bound_1412CFB20(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412CFB20 : Callback_1412CFB20
{
    Callback2_1412CFB20(const Bound_1412CFB20& t) { new (aWords) Impl_1412CFB20(t); }
};
struct Closure_1412CFB20
{
    Client_1412CFB20* pClient;             // 0x00
};

// The connection is gone: fails what waits, tells the state's callback, and starts the timer for the next try.
// 0x00000001412CFB20
void sub_00000001412CFB20(Closure_1412CFB20* pClosure)
{
    sub_00000001412D00D0(pClosure->pClient);
    sub_00000001412CAA80(reinterpret_cast<Client_1412CAA80*>(pClosure->pClient));
    if (pClosure->pClient->tOnState.Get())
    {
        const int nState = 2;
        pClosure->pClient->tOnState.Get()->Call(nState);
    }
    if (pClosure->pClient->pSocket)
    {
        pClosure->pClient->pTimers->Cancel(pClosure->pClient->nTimer);
        Client_1412CFB20* pClient = pClosure->pClient;
        pClosure->pClient->nTimer = pClient->pTimers->Start(String_1400357E0("WebsocketRpcClient::Reconnect", 29), pClient->tContext->nTimeout, Callback2_1412CFB20(Bound_1412CFB20{pClient}));
    }
    sub_00000001404881F0(reinterpret_cast<SharedPtr_1404881F0*>(&pClosure->pClient->pSocket));
}
