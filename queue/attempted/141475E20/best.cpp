// iblis: std:c++17
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall GetProcessAffinityMask(void* hProcess, unsigned long long* pProcessMask, unsigned long long* pSystemMask);
extern "C" __declspec(dllimport) unsigned long long __stdcall SetThreadAffinityMask(void* hThread, unsigned long long nMask);
extern "C" __declspec(dllimport) int __stdcall GetThreadPriority(void* hThread);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* hThread, int nPriority);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
extern "C" char __iso_volatile_load8(const volatile char* pAddress);
#pragma intrinsic(__iso_volatile_load8)

extern const int g_000000014169BDC0[];   // 0x000000014169BDC0
int sub_000000014144F570();   // 0x000000014144F570

inline void SetAffinity_141475E20(void* hThread, unsigned long long nMask)
{
    unsigned long long nProcessMask;
    unsigned long long nSystemMask;
    if (GetProcessAffinityMask(GetCurrentProcess(), &nProcessMask, &nSystemMask))
        nMask &= nProcessMask;
    SetThreadAffinityMask(hThread, nMask);
}

inline void SetPriority_141475E20(void* hThread, int nPriority)
{
    SetThreadPriority(hThread, nPriority == 0 ? GetThreadPriority(GetCurrentThread()) : g_000000014169BDC0[nPriority]);
}

// A flag that other threads set, read without ordering, as the library writes it.
struct Flag_141475E20
{
    char nValue;                            // 0x00

    __forceinline operator bool() const { return __iso_volatile_load8(&nValue) != 0; }
};
struct State_141475E20
{
    char a00[0x10];
    Flag_141475E20 tStop;                   // 0x10
    Flag_141475E20 tHurry;                  // 0x11
};
struct ICallable_141475E20
{
    virtual void Slot0();
    virtual void Invoke();
};
// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141475E20
{
    unsigned long long nWord;                 // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ICallable_141475E20* Get() const { return (*(const unsigned char*)&nWord & 1) ? (ICallable_141475E20*)(nWord & ~1ull) : (ICallable_141475E20*)this; }
    __forceinline explicit operator bool() const { return Get() != nullptr; }
    __forceinline void operator()() const { Get()->Invoke(); }
};
struct Token_141475E20
{
    void* p;
};
struct IQueue_141475E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Process(Token_141475E20* pToken);
};
struct ISender_141475E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Update();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Flush();
};
struct Duration_141475E20
{
    long long nValue;                       // 0x00: nanoseconds
};
__forceinline void SleepFor_141475E20(long long nNanoseconds)
{
    const unsigned long long n = nNanoseconds / 1000000;
    unsigned long nMilliseconds = (unsigned long)n;
    if (nMilliseconds != n)
        nMilliseconds = 0xFFFFFFFF;
    Sleep(nMilliseconds);
}
struct Worker_141475E20
{
    void* p00;                              // 0x00
    IQueue_141475E20* pQueue;               // 0x08
    State_141475E20* pState;                // 0x10
    ISender_141475E20* pSender;             // 0x18
    char a20[0x18];
    bool bRepeat;                           // 0x38
    unsigned long long nAffinity;           // 0x40
    int nPriority;                          // 0x48
    Duration_141475E20 tInterval;           // 0x50
    Token_141475E20 tToken;                 // 0x58
    Function_141475E20 tOnStart;            // 0x60
    Function_141475E20 tOnStop;             // 0x88

    void sub_0000000141475E20();
};

// The telemetry thread: hands messages over until it is stopped, then sends what is left.
// 0x0000000141475E20
void Worker_141475E20::sub_0000000141475E20()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
    if (const unsigned long long nMask = nAffinity)
        SetAffinity_141475E20(GetCurrentThread(), nMask);
    SetPriority_141475E20(GetCurrentThread(), nPriority);
    if (tOnStart)
        tOnStart();
    while (!pState->tStop && bRepeat)
    {
        pQueue->Process(&tToken);
        pSender->Update();
        SleepFor_141475E20(pState->tHurry ? 10000000 : tInterval.nValue);
    }
    while (pQueue->Process(&tToken))
        pSender->Update();
    pSender->Flush();
    while (pSender->Update())
    {
    }
    if (tOnStop)
        tOnStop();
}
