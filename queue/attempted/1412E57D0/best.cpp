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

struct Target_1412E57D0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E57D0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1412E57D0()
    {
        Target_1412E57D0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412E57D0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412E57D0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_1412E57D0)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_1412E57D0 g_0000000141C2D868;   // 0x0000000141C2D868
// Nanoseconds since 1970.
inline unsigned long long Now_1412E57D0()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; unsigned long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    return (tValue.n - 0x19DB1DED53E8000) * 100;
}
struct Timers_1412E57D0
{
    virtual unsigned long long Start(const String_1400357E0& tName, unsigned int nMilliseconds, const Callback_1412E57D0& tCallback);
};
struct sub_0000000141373680_Target
{
    char unk0x00[0x18];
    Timers_1412E57D0* pTimers;             // 0x18
    char unk0x20[0xC8 - 0x20];
    int nInterval;                          // 0xC8  milliseconds
    char unk0xCC[0x198 - 0xCC];
    unsigned long long nLast;               // 0x198 nanoseconds
    char unk0x1A0[0x1C8 - 0x1A0];
    unsigned long long nTimer;              // 0x1C8
};
struct Bound_1412E57D0
{
    sub_0000000141373680_Target* pTarget;   // 0x00
};
struct ImplBase_1412E57D0
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
// The callable: its captures behind its vtable.
struct Impl_1412E57D0 : ImplBase_1412E57D0, Bound_1412E57D0
{
    Impl_1412E57D0(const Bound_1412E57D0& t) : Bound_1412E57D0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412E57D0 : Callback_1412E57D0
{
    Callback2_1412E57D0(const Bound_1412E57D0& t) { new (aWords) Impl_1412E57D0(t); }
};

// A time in nanoseconds.
struct Time_1412E57D0
{
    unsigned long long n;                   // 0x00
};
// Starts the timer for the next request unless it runs: after nValue milliseconds, or with 0 when the interval since the
// last answer is over.
// 0x00000001412E57D0
void sub_00000001412E57D0(sub_0000000141373680_Target* pTarget, int nValue)
{
    if (pTarget->nTimer)
        return;
    const Time_1412E57D0 tNow = {Now_1412E57D0()};
    long long nDelay = nValue;
    if (nValue == 0)
    {
        Time_1412E57D0 tNext;
        tNext.n = pTarget->nLast + pTarget->nInterval * 1000000ll;
        if (tNext.n > tNow.n)
            nDelay = (long long)(tNext.n - tNow.n) / 1000000;
    }
    pTarget->nTimer = pTarget->pTimers->Start(String_1400357E0("PingClientPullIps", 17), (unsigned int)nDelay, Callback2_1412E57D0(Bound_1412E57D0{pTarget}));
}
