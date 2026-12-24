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
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nArg);   // 0x0000000140BA7B60
// iblis: differs the caller passes a second argument (1) that the tree's one-argument prototype leaves out

// Returns the current time in nanoseconds since 1970 plus the manager's offset, or 0 when the
// record is not ready or no offset is set.
// 0x0000000140B88300
int64_t sub_0000000140B88300()
{
    char* pManager = (char*)((Manager*)sub_0000000140B8B7B0());
    if (!sub_0000000140BA7B60((char*)((Manager*)sub_0000000140B8B7B0()) + 0x544FC0, 1))
        return 0;
    if (*(int64_t*)(pManager + 0x544FA0) == (int64_t)0x8000000000000000)
        return 0;
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const uint64_t nNow = (tTime.qwValue - 0x19DB1DED53E8000) * 100;
    return nNow + *(int64_t*)(pManager + 0x544FA0);
}
