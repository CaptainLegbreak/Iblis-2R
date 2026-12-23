// Removes every cookie whose expiry time has passed from the 256 hash chains, freeing it.
typedef void (*Free_140B83370)(void* pMemory);
extern Free_140B83370 gpfn_0000000141997548;   // 0x0000000141997548

typedef long long __time64_t;
__time64_t common_time(__time64_t* pTime);   // 0x000000014157A840

struct Cookie_140B83370
{
    Cookie_140B83370* pNext;    // 0x00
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

struct CookieInfo_140B83370
{
    Cookie_140B83370* aCookies[256];    // 0x000
    char* szFilename;                   // 0x800
    long nCookies;                      // 0x808
};

inline void FreeCookie_140B83370(Cookie_140B83370* pCookie)
{
    gpfn_0000000141997548(pCookie->szExpires);
    gpfn_0000000141997548(pCookie->szDomain);
    gpfn_0000000141997548(pCookie->szPath);
    gpfn_0000000141997548(pCookie->szSanitizedPath);
    gpfn_0000000141997548(pCookie->szName);
    gpfn_0000000141997548(pCookie->szValue);
    gpfn_0000000141997548(pCookie->szMaxAge);
    gpfn_0000000141997548(pCookie->szVersion);
    gpfn_0000000141997548(pCookie);
}

// 0x0000000140B83370
void sub_0000000140B83370(CookieInfo_140B83370* pCookies)
{
    long long nNow = (long long)common_time(nullptr);
    for (unsigned int i = 0; i < 256; i++)
    {
        Cookie_140B83370* pPrev = nullptr;
        Cookie_140B83370* pCookie = pCookies->aCookies[i];
        while (pCookie)
        {
            Cookie_140B83370* pNext = pCookie->pNext;
            if (pCookie->nExpires && pCookie->nExpires < nNow)
            {
                if (!pPrev)
                    pCookies->aCookies[i] = pCookie->pNext;
                else
                    pPrev->pNext = pCookie->pNext;
                pCookies->nCookies--;
                FreeCookie_140B83370(pCookie);
            }
            else
            {
                pPrev = pCookie;
            }
            pCookie = pNext;
        }
    }
}
