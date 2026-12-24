extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1407DFF00
{
    long volatile nRefs;                    // 0x00
};

extern Shared_1407DFF00* g_0000000141D5CC40;   // 0x0000000141D5CC40
extern Shared_1407DFF00* g_0000000141D5CC30;   // 0x0000000141D5CC30
extern Shared_1407DFF00* g_0000000141D5CC38;   // 0x0000000141D5CC38

struct Request_1407DFF00
{
    const char* szName;                     // 0x00
    void* pArg;                             // 0x08
    int nArg;                               // 0x10
    bool bArg;                              // 0x14
};

struct Handle_1407DFF00
{
    Shared_1407DFF00* p;
    Handle_1407DFF00() {}
    Handle_1407DFF00(const Handle_1407DFF00& t) : p(t.p) {}
};

struct Library_1407DFF00
{
    Handle_1407DFF00 sub_00000001407DFF00(const char* szName, void* pArg, int nArg, bool bArg);
};

void sub_00000001407E1C20(Handle_1407DFF00* pOut, const char* szName, Request_1407DFF00* pRequest);   // 0x00000001407E1C20
void sub_00000001407DBB70(Shared_1407DFF00* p);   // 0x00000001407DBB70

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
// 0x00000001407DFF00
Handle_1407DFF00 Library_1407DFF00::sub_00000001407DFF00(const char* szName, void* pArg, int nArg, bool bArg)
{
    Handle_1407DFF00 tOut;
    Handle_1407DFF00* pOut = &tOut;
    Request_1407DFF00 tRequest;
    tRequest.szName = szName;
    tRequest.pArg = pArg;
    tRequest.nArg = nArg;
    tRequest.bArg = bArg;
    sub_00000001407E1C20(pOut, szName, &tRequest);
    if (pOut->p == g_0000000141D5CC40)
    {
        Shared_1407DFF00* pFallback = HasNoise(szName) ? g_0000000141D5CC30 : g_0000000141D5CC38;
        if (pFallback != pOut->p)
        {
            if (pOut->p)
                sub_00000001407DBB70(pOut->p);
            pOut->p = pFallback;
            if (pFallback)
                _InterlockedExchangeAdd(&pFallback->nRefs, 1);
        }
    }
    return tOut;
}
