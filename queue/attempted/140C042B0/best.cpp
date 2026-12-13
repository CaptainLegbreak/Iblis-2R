// Nanoseconds left until the manager's deadline (its base time plus its delay), measured against the system clock;
// zero once it has passed.
typedef unsigned __int64 uint64_t;
typedef __int64 int64_t;
typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

union D2LargeTimeStrc
{
    struct
    {
        uint32_t dwLow;                     // 0x00
        uint32_t dwHigh;                    // 0x04
    };
    uint64_t qwValue;                       // 0x00
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct Manager
{
    unsigned char pad0[0x554418];
    int64_t nDelay;                         // 0x554418
    unsigned char pad1[0x08];
    int64_t nBaseTime;                      // 0x554428
};
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

// 0x0000000140C042B0
int64_t sub_0000000140C042B0()
{
    Manager* pManager = sub_0000000140C062C0();
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const uint64_t nNow = (tTime.qwValue - 0x19DB1DED53E8000) * 100;
    int64_t nLeft = pManager->nBaseTime + pManager->nDelay - nNow;
    return nLeft > 0 ? nLeft : 0;
}
