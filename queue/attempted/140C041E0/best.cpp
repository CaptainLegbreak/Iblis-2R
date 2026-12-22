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

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

struct sub_0000000140C2DEF0_Entry { char a[0x128]; };
void sub_0000000140C0B070(sub_0000000140C2DEF0_Entry* pBegin, sub_0000000140C2DEF0_Entry* pEnd);   // 0x0000000140C0B070

// What the cached results were built for: 0x30 bytes, compared on the first word and the word at 0x1C.
struct Query_140C041E0
{
    uint64_t nOwner;                        // 0x00
    char unk0x08[0x14];
    uint32_t nKind;                         // 0x1C
    char unk0x20[0x10];
};

struct Cache_140C041E0
{
    char unk0x00[0x10];
    int64_t nMaxAge;                        // 0x10
    char unk0x18[0x08];
    int64_t nBuiltAt;                       // 0x20
    char unk0x28[0x20];
    Query_140C041E0 tQuery;                 // 0x48
    sub_0000000140C2DEF0_Entry* pEntries;   // 0x78
    unsigned long long nCount;              // 0x80
};
void sub_0000000140C2DF50(Cache_140C041E0* pCache);   // 0x0000000140C2DF50

// Rebuilds the manager's cached results for tQuery when it asks for something else or the cache is too old.
// 0x0000000140C041E0
void sub_0000000140C041E0(const Query_140C041E0* pQuery)
{
    Cache_140C041E0* pCache = (Cache_140C041E0*)((char*)sub_0000000140C062C0() + 0x554408);
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const int64_t nNow = (tTime.qwValue - 0x19DB1DED53E8000) * 100;
    if (pQuery->nOwner == pCache->tQuery.nOwner && pQuery->nKind == pCache->tQuery.nKind && nNow - pCache->nBuiltAt <= pCache->nMaxAge)
        return;
    sub_0000000140C0B070(pCache->pEntries, pCache->pEntries + pCache->nCount);
    pCache->nCount = 0;
    pCache->tQuery = *pQuery;
    sub_0000000140C2DF50(pCache);
    pCache->nBuiltAt = nNow;
}
