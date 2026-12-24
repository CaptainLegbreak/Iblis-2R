// Removes every cookie whose expiry time has passed from the 256 hash chains, freeing it.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

typedef long long __time64_t;
__time64_t common_time(__time64_t* pTime);   // 0x00000001414E7F94

struct Cookie_140B09400
{
    Cookie_140B09400* pNext;    // 0x00
    char* szName;               // 0x08
    char* szValue;              // 0x10
    char* szPath;               // 0x18
    char* szSanitizedPath;      // 0x20
    char* szDomain;             // 0x28
    long long nExpires;         // 0x30
    char* szExpires;            // 0x38
    char* szVersion;            // 0x40
    char* szMaxAge;             // 0x48
};

struct CookieInfo_140B09400
{
    Cookie_140B09400* aCookies[256];    // 0x000
    char* szFilename;                   // 0x800
    long nCookies;                      // 0x808
};

inline void FreeCookie_140B09400(Cookie_140B09400* pCookie)
{
    gpfn_00000001418A86E8(pCookie->szExpires);
    gpfn_00000001418A86E8(pCookie->szDomain);
    gpfn_00000001418A86E8(pCookie->szPath);
    gpfn_00000001418A86E8(pCookie->szSanitizedPath);
    gpfn_00000001418A86E8(pCookie->szName);
    gpfn_00000001418A86E8(pCookie->szValue);
    gpfn_00000001418A86E8(pCookie->szMaxAge);
    gpfn_00000001418A86E8(pCookie->szVersion);
    gpfn_00000001418A86E8(pCookie);
}

// 0x0000000140B09400
void sub_0000000140B09400(CookieInfo_140B09400* pCookies)
{
    long long nNow = (long long)common_time(nullptr);
    for (unsigned int i = 0; i < 256; i++)
    {
        Cookie_140B09400* pPrev = nullptr;
        Cookie_140B09400* pCookie = pCookies->aCookies[i];
        while (pCookie)
        {
            Cookie_140B09400* pNext = pCookie->pNext;
            if (pCookie->nExpires && pCookie->nExpires < nNow)
            {
                if (!pPrev)
                    pCookies->aCookies[i] = pCookie->pNext;
                else
                    pPrev->pNext = pCookie->pNext;
                pCookies->nCookies--;
                FreeCookie_140B09400(pCookie);
            }
            else
            {
                pPrev = pCookie;
            }
            pCookie = pNext;
        }
    }
}
