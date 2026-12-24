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

struct Target_1412ED280
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412ED280
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1412ED280()
    {
        Target_1412ED280* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412ED280*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412ED280*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct Handle_140170660
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Handle_140170660& operator=(const Handle_140170660& tOther);   // 0x0000000140170660
};
struct Address_1412BF430
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
struct Relay_1412ED280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Address_1412BF430 GetAddress();
};
struct Timers_1412ED280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual unsigned long long Start(const String_1400357E0& tName, unsigned int nMilliseconds, const Callback_1412ED280& tCallback);
    virtual void Stop(unsigned long long nTimer);
};
struct Listener_1412ED280
{
    virtual void Slot0();
    virtual void Ready(unsigned short nPort);
};
struct Table_1382790;
void sub_00000001412F3F40(Table_1382790* p);   // 0x00000001412F3F40
struct Service_1412ED280
{
    char unk0x00[0x28];
    Timers_1412ED280* pTimers;             // 0x28
    char unk0x30[0x210 - 0x30];
    Listener_1412ED280 tListener;          // 0x210
    char unk0x218[0x248 - 0x218];
    bool b240;                              // 0x248
    bool b241;                              // 0x249
    Handle_140170660 tRelay;                // 0x250
    char unk0x258[0x310 - 0x260];
    unsigned long long nTimer;              // 0x310
    char unk0x310[0x370 - 0x318];
    void* p368;                             // 0x370
    char unk0x370[8];
    char aTable[0x20];                      // 0x380

    unsigned short GetPort()
    {
        if (!tRelay.pObject || b241 || b240)
            return 0;
        return reinterpret_cast<Relay_1412ED280*>(tRelay.pObject)->GetAddress().nPort;
    }
    void Restart();
};
void sub_00000001412F3230(void* pThis);   // 0x00000001412F3230
struct Bound_1412ED280
{
    Service_1412ED280* pService;           // 0x00
};
void sub_00000001412F36A0(Bound_1412ED280* pBound);   // 0x00000001412F36A0
// iblis: differs only the first argument is set at this call
struct ImplBase_1412ED280
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
// The callable: its captures behind its vtable.
struct Impl_1412ED280 : ImplBase_1412ED280, Bound_1412ED280
{
    Impl_1412ED280(const Bound_1412ED280& t) : Bound_1412ED280(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412ED280 : Callback_1412ED280
{
    Callback2_1412ED280(const Bound_1412ED280& t) { new (aWords) Impl_1412ED280(t); }
};
inline void Service_1412ED280::Restart()
{
    Bound_1412ED280 tSelf = {this};
    sub_00000001412F3F40(reinterpret_cast<Table_1382790*>(aTable));
    pTimers->Stop(nTimer);
    nTimer = 0;
    nTimer = pTimers->Start(String_1400357E0(g_0000000141568C30, 0), 30000, Callback2_1412ED280(Bound_1412ED280{this}));
    if (!p368)
        sub_00000001412F3230(this);
    else
        sub_00000001412F36A0(&tSelf);
}
struct Closure_1412ED280
{
    Service_1412ED280* pService;           // 0x00
    Handle_140170660 tRelay;                // 0x08

    void sub_00000001412ED280();
};

// Takes the relay that was made: starts again with it and says which port it has.
// 0x00000001412ED280
void Closure_1412ED280::sub_00000001412ED280()
{
    pService->tRelay = tRelay;
    pService->b240 = false;
    pService->Restart();
    pService->tListener.Ready(pService->GetPort());
}
