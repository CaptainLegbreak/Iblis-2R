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
struct Target_141386220
{
    virtual void Destroy(int nFlags);
    virtual void Call(const unsigned long long& nError, const String_140035890& tText);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141386220
{
    unsigned long long aWords[5];           // 0x00

    Target_141386220* Get() const
    {
        return (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Target_141386220*>(aWords[0] & ~1ull) : reinterpret_cast<Target_141386220*>(const_cast<Callback_141386220*>(this));
    }
    void operator()(const unsigned long long& nError, const String_140035890& tText) const { Get()->Call(nError, tText); }
    void Reset()
    {
        if (Target_141386220* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_141386220() { Reset(); }
};
struct Timers_141386220
{
    virtual void Slot0();
    virtual unsigned long long Post(const String_140035890& tName, const Callback_141386220& tCallback);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Outer_141386220;
struct Bound_141386220
{
    Outer_141386220* pOuter;               // 0x00
};
struct ImplBase_141386220
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_141386220 : ImplBase_141386220, Bound_141386220
{
    Impl_141386220(const Bound_141386220& t) : Bound_141386220(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141386220 : Callback_141386220
{
    Callback2_141386220(const Bound_141386220& t) { new (aWords) Impl_141386220(t); }
};
struct Request_141386220
{
    void* pVtbl;                            // 0x00
    Timers_141386220* pTimers;             // 0x08
    char unk0x10[0x28];
    Callback_141386220 tDone;              // 0x38
    char unk0x60[0x10];
    unsigned long long nTimer;              // 0x70
    bool bWaiting;                          // 0x78
    char unk0x80[8];
    unsigned long long nRequest;            // 0x88

    void sub_0000000141386220(unsigned long long nId, unsigned long long nError);
};
struct Outer_141386220
{
    void* pVtbl;                            // 0x00
    Request_141386220 tRequest;            // 0x08
};

// The request failed: stops its timer, has the owner go on when it was a time-out, and passes the error to who waits.
// 0x0000000141386220
void Request_141386220::sub_0000000141386220(unsigned long long nId, unsigned long long nError)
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
        pTimers->Post(String_140035890("", 0), Callback2_141386220(Bound_141386220{reinterpret_cast<Outer_141386220*>(reinterpret_cast<char*>(this) - 8)}));
    }
    if (tDone.Get())
    {
        tDone(static_cast<const unsigned long long&>(+nError), String_140035890("", 0));
        tDone.Reset();
    }
}
