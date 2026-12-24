// iblis: std:c++17
#include <new>
#include <chrono>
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

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_1412DBF60)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_1412DBF60 g_0000000141C2D868;   // 0x0000000141C2D868
// The time since 1970.
inline std::chrono::nanoseconds Now_1412DBF60()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline unsigned int NowMilliseconds_1412DBF60() { return (unsigned int)std::chrono::duration_cast<std::chrono::milliseconds>(Now_1412DBF60()).count(); }
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
enum ValueType { nullValue = 0 };
void sub_00000001414A83A0(void* pMember) noexcept;   // 0x00000001414A83A0
// jsoncpp's Value.
struct JsonValue_1412DD920
{
    unsigned long long a[3];                // 0x00

    JsonValue_1412DD920(ValueType type = nullValue);   // 0x00000001414A7FC0
    ~JsonValue_1412DD920() { sub_00000001414A83A0(this); }
};
struct Target_1412DBF60
{
    virtual void Destroy(int nFlags);
    virtual void Call(const unsigned long long& nError, const JsonValue_1412DD920& tValue);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
    Target_1412DBF60* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (Target_1412DBF60*)(nValue & ~1ull) : (Target_1412DBF60*)const_cast<Payload_1412F4B00*>(this);
    }
    void operator()(const unsigned long long& nError, const JsonValue_1412DD920& tValue) const { Get()->Call(nError, tValue); }
};
// A text that may be missing.
struct Optional_1412DBF60
{
    union { String_1400357E0 tText; };      // 0x00
    bool bHasValue;                         // 0x28

    Optional_1412DBF60(const Optional_1412DBF60& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            new (&tText) String_1400357E0(t.tText);
    }
    ~Optional_1412DBF60() {}
};
struct Queue_1412DBF60;
struct Source_1412DBF60
{
    virtual void Read(const String_1400357E0& tText, int nMilliseconds, Queue_1412DBF60* pQueue);
};
struct Context_1412DBF60
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char unk0x0AC[0x17C - 0xAC];
    int nTimeoutSeconds;                    // 0x17C

    bool IsBound() const { return (nFlags >> 4) & 1; }
};
struct Queue_1412DBF60 { char a[8]; };
struct Loader_1412DBF60
{
    char unk0x00[0x18];
    Source_1412DBF60* pSource;             // 0x18
    char unk0x20[0xB0 - 0x20];
    Context_1412DBF60* pContext;           // 0xB0
    char unk0xB0[8];
    Queue_1412DBF60 tQueue;                // 0xC0

    void sub_00000001412DB0E0(const String_1400357E0& tPath, Optional_1412DBF60 tOptions, bool bFlag, Payload_1412F4B00 tDone);   // 0x00000001412DB0E0
};
struct Closure_1412DBF60
{
    Loader_1412DBF60* pLoader;             // 0x00
    String_1400357E0 tPath;                 // 0x08
    Optional_1412DBF60 tOptions;           // 0x30
    Payload_1412F4B00 tDone;                // 0x60
    unsigned int nStart;                    // 0x88
};

// After a load that failed: asks again in a second until the time is over, then reports error 6; a load that is there goes on.
// 0x00000001412DBF60
void sub_00000001412DBF60(Closure_1412DBF60* pClosure, void* pError)
{
    Loader_1412DBF60* pLoader = pClosure->pLoader;
    if (!pError)
    {
        pLoader->sub_00000001412DB0E0(pClosure->tPath, pClosure->tOptions, false, pClosure->tDone);
        return;
    }
    if (pLoader->pContext && pLoader->pContext->IsBound() && g_0000000141DCE268)
        GetCurrentThreadId();
    const unsigned int nTimeout = pLoader->pContext->nTimeoutSeconds * 1000;
    const unsigned int nStart = pClosure->nStart;
    if (NowMilliseconds_1412DBF60() - nStart > nTimeout)
    {
        JsonValue_1412DD920 tValue(nullValue);
        pClosure->tDone(0xA00000006ull, tValue);
    }
    else
        pClosure->pLoader->pSource->Read(String_1400357E0("[INTERNAL] Agent::SendAgentRequest", 34), 1000, &pClosure->pLoader->tQueue);
}
