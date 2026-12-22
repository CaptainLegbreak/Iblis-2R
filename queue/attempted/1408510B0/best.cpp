extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1408510B0
{
    long volatile nRefs;                    // 0x00
};

extern Shared_1408510B0* g_0000000141E4BEF0;   // 0x0000000141E4BEF0
extern Shared_1408510B0* g_0000000141E4BEE0;   // 0x0000000141E4BEE0
extern Shared_1408510B0* g_0000000141E4BEE8;   // 0x0000000141E4BEE8

struct Request_1408510B0
{
    const char* szName;                     // 0x00
    void* pArg;                             // 0x08
    int nArg;                               // 0x10
    bool bArg;                              // 0x14
};

struct Handle_1408510B0
{
    Shared_1408510B0* p;
    Handle_1408510B0() {}
    Handle_1408510B0(const Handle_1408510B0& t) : p(t.p) {}
};

struct Library_1408510B0
{
    Handle_1408510B0 sub_00000001408510B0(const char* szName, void* pArg, int nArg, bool bArg);
};

void sub_0000000140852DD0(Handle_1408510B0* pOut, const char* szName, Request_1408510B0* pRequest);   // 0x0000000140852DD0
void sub_000000014084CCB0(Shared_1408510B0* p);   // 0x000000014084CCB0

inline int CompareN(const char* a, const char* b, unsigned long long n)
{
    for (; n; --n)
    {
        int ca = (unsigned char)*a++;
        int cb = (unsigned char)*b++;
        if (!ca || ca != cb)
            return ca - cb;
    }
    return 0;
}

inline bool HasNoise(const char* szName)
{
    for (; *szName; ++szName)
    {
        if (CompareN(szName, "_NOISE", 6) == 0)
            return true;
    }
    return false;
}

// Looks the named resource up; when the lookup gives the missing placeholder, falls back to the shared noise or
// default resource (by whether the name contains "_NOISE"), taking a reference to it.
// 0x00000001408510B0
Handle_1408510B0 Library_1408510B0::sub_00000001408510B0(const char* szName, void* pArg, int nArg, bool bArg)
{
    Handle_1408510B0 tOut;
    Handle_1408510B0* pOut = &tOut;
    Request_1408510B0 tRequest;
    tRequest.szName = szName;
    tRequest.pArg = pArg;
    tRequest.nArg = nArg;
    tRequest.bArg = bArg;
    sub_0000000140852DD0(pOut, szName, &tRequest);
    if (pOut->p == g_0000000141E4BEF0)
    {
        Shared_1408510B0* pFallback = HasNoise(szName) ? g_0000000141E4BEE0 : g_0000000141E4BEE8;
        if (pFallback != pOut->p)
        {
            if (pOut->p)
                sub_000000014084CCB0(pOut->p);
            pOut->p = pFallback;
            if (pFallback)
                _InterlockedExchangeAdd(&pFallback->nRefs, 1);
        }
    }
    return tOut;
}
