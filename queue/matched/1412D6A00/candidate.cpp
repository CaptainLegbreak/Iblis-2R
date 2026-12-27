#include <chrono>

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union D2LargeIntegerStrc
{
    struct
    {
        unsigned int dwLowPart;
        unsigned int dwHighPart;
    };
    long long nQuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

inline long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = tTime.dwHighDateTime;
    tValue.dwLowPart = tTime.dwLowDateTime;
    return (tValue.nQuadPart - 116444736000000000ll) * 100;
}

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
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct ILock_1412D6A00
{
    virtual void Slot0();
    virtual void Lock(int nTimeout);        // slot 1
    virtual void Unlock();                  // slot 2
};

struct LockScope_1412D6A00
{
    ILock_1412D6A00* pLock;

    LockScope_1412D6A00(ILock_1412D6A00* p) : pLock(p) { pLock->Lock(0); }
    ~LockScope_1412D6A00() { pLock->Unlock(); }
};

// The system clock, in nanoseconds since 1970.
struct SystemClock_143794CB0
{
    using duration = std::chrono::nanoseconds;
    using rep = duration::rep;
    using period = duration::period;
    using time_point = std::chrono::time_point<SystemClock_143794CB0>;

    static time_point now() { return time_point(duration(GetSystemTimeNanoseconds())); }
};
inline int GetSystemTimeSeconds()
{
    return std::chrono::duration_cast<std::chrono::seconds>(SystemClock_143794CB0::now().time_since_epoch()).count();
}

// How many cookies of one name are held, and until when that count is good (in seconds).
struct CookieCount_1412D6A00
{
    int nCount;                             // 0x00
    int nExpires;                           // 0x04
};

struct CookieCounts_1412D6A00
{
    CookieCount_1412D6A00& operator[](const String_1400357E0& tName);   // 0x00000001412D9340
    unsigned long long Count(const String_1400357E0& tName) const;   // 0x0000000140BB2620
};

struct Connection_1412D6A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsOnline();                // slot 4

    char aUnknown08[0x18];
    ILock_1412D6A00* pLock;                 // 0x20
    char aUnknown28[0x344];
    int nService;                           // 0x36C
    char aUnknown370[0x10];
    CookieCounts_1412D6A00 tCounts;         // 0x380

    void RefreshCookies(const String_1400357E0& tName);   // 0x00000001412D8FE0
    int CountOfflineCookieFlags(const String_1400357E0& tName);
    int sub_00000001412D6A00();
};

// The count for one cookie name, asked for again when it is missing or has expired; 0 while online.
inline int Connection_1412D6A00::CountOfflineCookieFlags(const String_1400357E0& tName)
{
    LockScope_1412D6A00 tScope(pLock);
    if (IsOnline())
        return 0;
    if (tCounts.Count(tName))
    {
        const int nNow = GetSystemTimeSeconds();
        const int& nLimit = nNow;   // read before the lookup, as the original does
        if (tCounts[tName].nExpires > nLimit)
            return tCounts[tName].nCount;
    }
    RefreshCookies(tName);
    return tCounts[tName].nCount;
}

// The number of offline stash tab cookies, for the one service that has them.
// 0x00000001412D6A00
int Connection_1412D6A00::sub_00000001412D6A00()
{
    if (nService != 1)
        return 0;
    String_1400357E0 tName("stash-tab", 9);
    return CountOfflineCookieFlags(tName);
}
