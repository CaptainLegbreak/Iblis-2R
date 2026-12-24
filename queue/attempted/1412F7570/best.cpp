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
struct Target_1412F7570
{
    virtual void Destroy(int nFlags);
    virtual void Call(const unsigned long long& nError, const String_1400357E0& tText);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412F7570
{
    unsigned long long aWords[5];           // 0x00

    Target_1412F7570* Get() const
    {
        return (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Target_1412F7570*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412F7570*>(const_cast<Callback_1412F7570*>(this));
    }
    void operator()(const unsigned long long& nError, const String_1400357E0& tText) const { Get()->Call(nError, tText); }
    void Reset()
    {
        if (Target_1412F7570* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1412F7570() { Reset(); }
};
struct Timers_1412F7570
{
    virtual void Slot0();
    virtual unsigned long long Post(const String_1400357E0& tName, const Callback_1412F7570& tCallback);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Outer_1412F7570;
struct Bound_1412F7570
{
    Outer_1412F7570* pOuter;               // 0x00
};
struct ImplBase_1412F7570
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
// The callable: its captures behind its vtable.
struct Impl_1412F7570 : ImplBase_1412F7570, Bound_1412F7570
{
    Impl_1412F7570(const Bound_1412F7570& t) : Bound_1412F7570(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412F7570 : Callback_1412F7570
{
    Callback2_1412F7570(const Bound_1412F7570& t) { new (aWords) Impl_1412F7570(t); }
};
struct Request_1412F7570
{
    void* pVtbl;                            // 0x00
    Timers_1412F7570* pTimers;             // 0x08
    char unk0x10[0x28];
    Callback_1412F7570 tDone;              // 0x38
    char unk0x60[0x10];
    unsigned long long nTimer;              // 0x70
    bool bWaiting;                          // 0x78
    char unk0x80[8];
    unsigned long long nRequest;            // 0x88

    void sub_00000001412F7570(unsigned long long nId, unsigned long long nError);
};
struct Outer_1412F7570
{
    void* pVtbl;                            // 0x00
    Request_1412F7570 tRequest;            // 0x08
};

// The request failed: stops its timer, has the owner go on when it was a time-out, and passes the error to who waits.
// 0x00000001412F7570
void Request_1412F7570::sub_00000001412F7570(unsigned long long nId, unsigned long long nError)
{
    if (nId != nRequest)
        return;
    nRequest = 0;
    if (!nTimer)
        return;
    pTimers->Cancel(nTimer);
    nTimer = 0;
    if (nError == 0x300000006ull)
    {
        bWaiting = false;
        pTimers->Post(String_1400357E0("", 0), Callback2_1412F7570(Bound_1412F7570{reinterpret_cast<Outer_1412F7570*>(reinterpret_cast<char*>(this) - 8)}));
    }
    if (tDone.Get())
    {
        tDone(static_cast<const unsigned long long&>(+nError), String_1400357E0("", 0));
        tDone.Reset();
    }
}
