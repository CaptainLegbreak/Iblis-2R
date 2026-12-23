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

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_14136A920)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_14136A920 g_0000000141D1CA40;   // 0x0000000141D1CA40
// The time since 1970.
inline std::chrono::nanoseconds Now_14136A920()
{
    D2FileTimeStrc tFile;
    g_0000000141D1CA40(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline unsigned int NowMilliseconds_14136A920() { return (unsigned int)std::chrono::duration_cast<std::chrono::milliseconds>(Now_14136A920()).count(); }
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
enum ValueType { nullValue = 0 };
void sub_00000001415369E0(void* pMember) noexcept;   // 0x00000001415369E0
// jsoncpp's Value.
struct JsonValue_14136C180
{
    unsigned long long a[3];                // 0x00

    JsonValue_14136C180(ValueType type = nullValue);   // 0x0000000141536600
    ~JsonValue_14136C180() { sub_00000001415369E0(this); }
};
struct Target_14136A920
{
    virtual void Destroy(int nFlags);
    virtual void Call(const unsigned long long& nError, const JsonValue_14136C180& tValue);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    Target_14136A920* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (Target_14136A920*)(nValue & ~1ull) : (Target_14136A920*)const_cast<Payload_1413832F0*>(this);
    }
    void operator()(const unsigned long long& nError, const JsonValue_14136C180& tValue) const { Get()->Call(nError, tValue); }
};
// A text that may be missing.
struct Optional_14136A920
{
    union { String_140035890 tText; };      // 0x00
    bool bHasValue;                         // 0x28

    Optional_14136A920(const Optional_14136A920& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            new (&tText) String_140035890(t.tText);
    }
    ~Optional_14136A920() {}
};
struct Queue_14136A920;
struct Source_14136A920
{
    virtual void Read(const String_140035890& tText, int nMilliseconds, Queue_14136A920* pQueue);
};
struct Context_14136A920
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char unk0x0AC[0x17C - 0xAC];
    int nTimeoutSeconds;                    // 0x17C

    bool IsBound() const { return (nFlags >> 4) & 1; }
};
struct Queue_14136A920 { char a[8]; };
struct Loader_14136A920
{
    char unk0x00[0x18];
    Source_14136A920* pSource;             // 0x18
    char unk0x20[0xA8 - 0x20];
    Context_14136A920* pContext;           // 0xA8
    char unk0xB0[8];
    Queue_14136A920 tQueue;                // 0xB8

    void sub_0000000141369AB0(const String_140035890& tPath, Optional_14136A920 tOptions, bool bFlag, Payload_1413832F0 tDone);   // 0x0000000141369AB0
};
struct Closure_14136A920
{
    Loader_14136A920* pLoader;             // 0x00
    String_140035890 tPath;                 // 0x08
    Optional_14136A920 tOptions;           // 0x30
    Payload_1413832F0 tDone;                // 0x60
    unsigned int nStart;                    // 0x88
};

// After a load that failed: asks again in a second until the time is over, then reports error 6; a load that is there goes on.
// 0x000000014136A920
void sub_000000014136A920(Closure_14136A920* pClosure, void* pError)
{
    Loader_14136A920* pLoader = pClosure->pLoader;
    if (!pError)
    {
        pLoader->sub_0000000141369AB0(pClosure->tPath, pClosure->tOptions, false, pClosure->tDone);
        return;
    }
    if (pLoader->pContext && pLoader->pContext->IsBound() && g_0000000141EBD620)
        GetCurrentThreadId();
    const unsigned int nTimeout = pLoader->pContext->nTimeoutSeconds * 1000;
    const unsigned int nStart = pClosure->nStart;
    if (NowMilliseconds_14136A920() - nStart > nTimeout)
    {
        JsonValue_14136C180 tValue(nullValue);
        pClosure->tDone(0xA00000006ull, tValue);
    }
    else
        pClosure->pLoader->pSource->Read(String_140035890("", 0), 1000, &pClosure->pLoader->tQueue);
}
