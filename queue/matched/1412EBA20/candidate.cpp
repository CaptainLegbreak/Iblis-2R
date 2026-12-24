struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct LiteString_1412EBA20
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412EBA20()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

struct Entry_1412EBA20
{
    int n00;                            // 0x00
    LiteString_1412EBA20 tFirst;        // 0x08
    int n30;                            // 0x30
    short n34;                          // 0x34
    int n38;                            // 0x38
    LiteString_1412EBA20 tSecond;       // 0x40
    int n68;                            // 0x68
    short n6C;                          // 0x6C
    LiteString_1412EBA20 tThird;        // 0x70
    unsigned int nTime;                 // 0x98

    Entry_1412EBA20();
};

// Starts empty and stamps the current time in milliseconds since 1970.
// 0x00000001412EBA20
Entry_1412EBA20::Entry_1412EBA20() : n00(0), n30(0), n34(0), n38(0), n68(0), n6C(0)
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    nTime = (unsigned)(nanos / 1000000ll);
}
