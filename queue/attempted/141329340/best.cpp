struct D2FileTimeStrc { unsigned long dwLowDateTime, dwHighDateTime; };
union ULARGE_INTEGER { struct { unsigned long LowPart, HighPart; }; unsigned long long QuadPart; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

// Seconds since 1970 from the system clock, truncated to 32 bits.
inline int NowSeconds_141329340()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return (int)(nanos / 1000000000ll);
}

struct Session_141329340
{
    char _unk0x00[0xAC];
    int nStartTime;                 // 0xAC
    int nIndex;                     // 0xB0
    char _unk0xB4[4];
    char tName[0x68];               // 0xB8
    int nNameLength;                // 0x120
    char _unk0x124[0x179 - 0x124];
    bool bEnabled;                  // 0x179
};

bool sub_0000000140BC4EB0(void* pSource);   // 0x0000000140BC4EB0
void sub_0000000141320320(bool* pEnabled, char* pName, int nNameLength);   // 0x0000000141320320

struct Owner_141329340
{
    void* pVtbl;                    // 0x00
    Session_141329340* pSession;    // 0x08
};

// Restarts the session: reads its enabled flag from the source, resets the index and stamps the start time.
// 0x0000000141329340
void sub_0000000141329340(Owner_141329340* pOwner, void* pSource)
{
    pOwner->pSession->bEnabled = sub_0000000140BC4EB0(pSource);
    Session_141329340* pSession = pOwner->pSession;
    sub_0000000141320320(&pSession->bEnabled, pSession->tName, pSession->nNameLength);
    pOwner->pSession->nIndex = -1;
    pOwner->pSession->nStartTime = NowSeconds_141329340();
}
