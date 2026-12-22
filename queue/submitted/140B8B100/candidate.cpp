// curl's Curl_init_do: makes sure the transfer buffer exists, resets the per-request state and stamps the start time.
#include <string.h>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
extern long long g_0000000142623138;    // 0x0000000142623138
extern bool g_0000000142623140;         // 0x0000000142623140

struct Time_140B98730
{
    long long nSeconds;
    int nMicroseconds;
};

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

struct Handler_140B8B100
{
    char aPad0[0x84];
    unsigned int nFlags;                    // 0x84
};

struct Connection_140B8B100
{
    char aPad0[0x3B2];
    bool bDoMore;                           // 0x3B2
    char aPad3B3[0x3E8 - 0x3B3];
    Handler_140B8B100* pHandler;            // 0x3E8
};

struct Request_140B8B100
{
    long long nByteCount;                   // 0x00
    char aPad08[0x28 - 0x08];
    Time_140B98730 tStart;                  // 0x28
    Time_140B98730 tNow;                    // 0x38
    char aPad48[0xC8 - 0x48];
    bool bHeader;                           // 0xC8
    char aPadC9[0xCB - 0xC9];
    bool bIgnoreBody;                       // 0xCB
    char aPadCC[0xD0 - 0xCC];
};

struct Easy_140B8B100
{
    char aPad0[0x100];
    Request_140B8B100 tReq;                 // 0x100
    char aPad1D0[0x704 - 0x1D0];
    int nBufferSize;                        // 0x704
    char aPad708[0xADF - 0x708];
    bool bNoBody;                           // 0xADF
    char aPadAE0[0xB50 - 0xAE0];
    long long nDownloaded;                  // 0xB50
    long long nUploaded;                    // 0xB58
    char aPadB60[0xCD0 - 0xB60];
    Time_140B98730 tKeepsSpeed;             // 0xCD0
    char aPadCE0[0xD08 - 0xCE0];
    char* pBuffer;                          // 0xD08
    char aPadD10[0x11E8 - 0xD10];
    int nHttpReq;                           // 0x11E8
    char aPad11EC[0x1277 - 0x11EC];
    bool bWildcardMatch;                    // 0x1277
    bool bExpect100Header;                  // 0x1278
    char aPad1279[0x127C - 0x1279];
    bool bDone;                             // 0x127C
};

// 0x0000000140B8B100
int sub_0000000140B8B100(Easy_140B8B100* pData, Connection_140B8B100* pConn)
{
    if (!pData->pBuffer)
    {
        pData->pBuffer = (char*)gpfn_0000000141998558(pData->nBufferSize + 1);
        if (!pData->pBuffer)
            return 27;
    }
    if (pConn)
    {
        pConn->bDoMore = false;
        if (pData->bWildcardMatch && !(pConn->pHandler->nFlags & 0x1000))
            pData->bWildcardMatch = false;
    }
    pData->bDone = false;
    pData->bExpect100Header = false;
    if (pData->bNoBody)
        pData->nHttpReq = 5;
    Request_140B8B100* k = &pData->tReq;
    k->tStart = Now_140B98730();
    k->tNow = k->tStart;
    k->bHeader = true;
    k->nByteCount = 0;
    k->bIgnoreBody = false;
    memset(&pData->tKeepsSpeed, 0, sizeof(Time_140B98730));
    pData->nUploaded = 0;
    pData->nDownloaded = 0;
    return 0;
}
