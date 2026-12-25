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
void sub_00000001412D6CD0(String_1400357E0* pOut, void* pAddress);   // 0x00000001412D6CD0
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
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    explicit String_1400357E0(void* pAddress) { sub_00000001412D6CD0(this, pAddress); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412D7070
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412D7070
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412D7070* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412D7070*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412D7070*>(const_cast<Callback_1412D7070*>(this));
    }
    void Reset()
    {
        if (Target_1412D7070* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    bool IsEmpty() const { return (*reinterpret_cast<const unsigned char*>(aWords) & 1) && !(aWords[0] & ~1ull); }
    Callback_1412D7070() {}
    Callback_1412D7070(const Callback_1412D7070& t)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412D7070*>(&t)));
    }
    Callback_1412D7070(Callback_1412D7070&& t)
    {
        sub_000000014007FF80(aWords, t.aWords);
    }
    ~Callback_1412D7070() { Reset(); }
    Callback_1412D7070& operator=(const Callback_1412D7070& t)
    {
        if (&t != this)
        {
            Reset();
            sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412D7070*>(&t)));
        }
        return *this;
    }
};
struct ImplBase_1412D7070
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
struct Closure_1412D7070;
struct Bound_1412D7070
{
    Closure_1412D7070* pClosure;            // 0x00
    void* pContext;                         // 0x08
};
// The two captured words as the caller makes them, 16-byte aligned (the original loads both with one movaps).
struct alignas(16) Capture_1412D7070 : Bound_1412D7070
{
    Capture_1412D7070(Closure_1412D7070* p, void* pUser) { pClosure = p; pContext = pUser; }
};
struct Impl_1412D7070 : ImplBase_1412D7070, Bound_1412D7070
{
    Impl_1412D7070(const Bound_1412D7070& t) : Bound_1412D7070(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412D7070 : Callback_1412D7070
{
    Callback2_1412D7070(const Bound_1412D7070& t) { ::new ((void*)aWords) Impl_1412D7070(t); }
};
void sub_00000001412CF7A0(void* a0);   // 0x00000001412CF7A0
struct Timers_1412D7070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Client_1412D7070
{
    char unk0x000[0x130];
    String_1400357E0 tAddress;              // 0x130
    char unk0x158[0x198 - 0x158];
    Timers_1412D7070* pTimers;             // 0x198
    char unk0x1A0[0x2A0 - 0x1A0];
    Callback_1412D7070 tOnState;           // 0x2A0
    char unk0x2C8[0x10];
    unsigned long long nTimer;              // 0x2D8
    int nState;                             // 0x2E0

    void Connect(const String_1400357E0& t, const Callback_1412D7070& tCallback)
    {
        nState = 2;
        tAddress.assign(t.pData, t.nSize);
        tOnState = tCallback;
        if (nTimer)
        {
            pTimers->Cancel(nTimer);
            nTimer = 0;
        }
        sub_00000001412CF7A0(this);
    }
};
struct Closure_1412D7070
{
    char unk0x00[0x28];
    Client_1412D7070* pClient;             // 0x28
};

// Connects the client to an address, with a callback that knows the attempt.
// 0x00000001412D7070
void sub_00000001412D7070(Closure_1412D7070* pClosure, void* pContext, void* pAddress)
{
    String_1400357E0 tAddress(pAddress);
    pClosure->pClient->Connect(tAddress, Callback2_1412D7070(Capture_1412D7070(pClosure, pContext)));
}
