// libcurl's Curl_ssl_connect_nonblocking (lib/vtls/vtls.c), with ssl_prefs_check and Curl_pgrsTime inlined. Every
// caller passes socket index 0, which link-time code generation folded into the body.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

extern long long g_0000000142623138;    // 0x0000000142623138
extern bool g_0000000142623140;         // 0x0000000142623140

struct Time_140B98730
{
    long long nSeconds;
    int nMicroseconds;
};

struct Curl_easy
{
    char aPad0[0x578];
    int nSslVersion;                    // 0x578
    int nSslVersionMax;                 // 0x57C
    char aPad580[0xB98 - 0x580];
    long long nTotal5;                  // 0xB98
    char aPadBA0[0xBC8 - 0xBA0];
    Time_140B98730 tStart;              // 0xBC8
};

struct Buffer_140B8B6F0
{
    int nState;                         // 0x00
    void* pData;                        // 0x08
    bool bBusy;                         // 0x10
};

struct Owner_140B8B6F0
{
    char unk0x00[0x278];
    Buffer_140B8B6F0 tPending;          // 0x278
    char unk0x290[0x3A2 - 0x290];
    bool bProxySslConnected;            // 0x3A2
};

struct Table140B8C3A0
{
    char unk0x00[0x68];
    int (*pfnConnectNonblocking)(Curl_easy* pData, Owner_140B8B6F0* pConn, int nSockIndex, bool* pbDone);   // 0x68
};
// File-local here (non-original): the link knew that nobody takes this pointer's address.
static Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608
void SetSslBackend(Table140B8C3A0* pBackend)
{
    g_0000000141998608 = pBackend;
}

void Curl_failf(Curl_easy* data, const char* fmt, ...);   // 0x0000000140B80AC0
int sub_0000000140B8B6F0(Owner_140B8B6F0* pOwner);   // 0x0000000140B8B6F0

static __forceinline long long ElapsedMicroseconds(Time_140B98730 tNow, Time_140B98730 tFrom)
{
    long long nSeconds = tNow.nSeconds - tFrom.nSeconds;
    if (nSeconds >= 9223372036854LL)
        return 0x7FFFFFFFFFFFFFFFLL;
    if (nSeconds <= -9223372036854LL)
        return (-0x7FFFFFFFFFFFFFFFLL - 1);
    return nSeconds * 1000000 - tFrom.nMicroseconds + tNow.nMicroseconds;
}

static __forceinline Time_140B98730 Now_140B98730()
{
    Time_140B98730 tNow;
    if (g_0000000142623140)
    {
        _LARGE_INTEGER li;
        QueryPerformanceCounter(&li);
        tNow.nSeconds = li.QuadPart / g_0000000142623138;
        tNow.nMicroseconds = (int)(li.QuadPart % g_0000000142623138 * 1000000 / g_0000000142623138);
    }
    else
    {
        unsigned long nTicks = GetTickCount();
        tNow.nSeconds = nTicks / 1000;
        tNow.nMicroseconds = (nTicks % 1000) * 1000;
    }

    return tNow;
}

// curl's Curl_pgrsTime with the TIMER_APPCONNECT event.
static __forceinline Time_140B98730 PgrsTimeAppConnect(Curl_easy* pData)
{
    Time_140B98730 tNow = Now_140B98730();
    long long* pTotal = &pData->nTotal5;
    if (pTotal)
    {
        long long nElapsed = ElapsedMicroseconds(tNow, pData->tStart);
        if (nElapsed < 1)
            nElapsed = 1;
        *pTotal += nElapsed;
    }
    return tNow;
}

static __forceinline bool SslPrefsCheck(Curl_easy* pData)
{
    const long nVersion = pData->nSslVersion;
    if (nVersion < 0 || nVersion >= 8)
    {
        Curl_failf(pData, "Unrecognized parameter value passed via CURLOPT_SSLVERSION");
        return false;
    }
    switch (pData->nSslVersionMax)
    {
    case 0:
    case 0x10000:
        break;
    default:
        if ((pData->nSslVersionMax >> 16) < nVersion)
        {
            Curl_failf(pData, "CURL_SSLVERSION_MAX incompatible with CURL_SSLVERSION");
            return false;
        }
    }
    return true;
}

// 0x0000000140B8B790
int sub_0000000140B8B790(Curl_easy* pData, Owner_140B8B6F0* pConn, int, bool* pbDone)
{
    int nResult;
    if (pConn->bProxySslConnected)
    {
        nResult = sub_0000000140B8B6F0(pConn);
        if (nResult)
            return nResult;
    }
    if (!SslPrefsCheck(pData))
        return 35;
    pConn->tPending.bBusy = true;
    nResult = g_0000000141998608->pfnConnectNonblocking(pData, pConn, 0, pbDone);
    if (!nResult && *pbDone)
        PgrsTimeAppConnect(pData);
    return nResult;
}
