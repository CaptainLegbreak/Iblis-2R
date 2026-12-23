#include <atomic>
struct D2UnitStrc;
int sub_000000014027D8B0(D2UnitStrc* pUnit);   // 0x000000014027D8B0
unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590

struct Tile_140114860
{
    int n00;                                // 0x00
    int nId;                                // 0x04
};
// How a file is asked for; the name comes back in it.
struct Request_140114860
{
    int nKind;                              // 0x00
    char pad04[4];
    char b08;                               // 0x08
    bool b09;                               // 0x09
    char pad0A[6];
    int n10;                                // 0x10
    char pad14[4];
    int n18;                                // 0x18
    char pad1C[0x38 - 0x1C];
    int nNumber;                            // 0x38
    char pad3C[0x40 - 0x3C];
    void* p40;                              // 0x40
    char pad48[0x58 - 0x48];
    int nUnit;                              // 0x58
    char pad5C[4];
};
int sub_0000000140113060(void* p0, Request_140114860* pRequest, void* pResult, int nIndex);   // 0x0000000140113060
int sub_0000000140C9B320(Request_140114860* pRequest, char* szPath);   // 0x0000000140C9B320
int sub_0000000140C9DDB0(Request_140114860* pRequest, void* p1, int n2);   // 0x0000000140C9DDB0

struct Entry_140114860
{
    unsigned int nHash;                     // 0x00
    int nNumber;                            // 0x04
};
extern void* g_0000000141E5AD88;   // 0x0000000141E5AD88
extern void* g_0000000141E5AD90;   // 0x0000000141E5AD90
// Set with xchg by 0x0000000140C9AF90, so it is atomic.
extern std::atomic<bool> g_0000000141E5AD98;   // 0x0000000141E5AD98

inline unsigned char ToLower_140114860(unsigned char c)
{
    return (unsigned char)((unsigned char)(c - 'A') <= 25 ? c + 32 : c);
}
__forceinline unsigned int HashText_140114860(const char* szText)
{
    return *szText ? sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ ToLower_140114860(*szText)) * 0x1000193) : 0x811C9DC5;
}
__forceinline const char* FileName_140114860(const char* szPath)
{
    const char* pLast = nullptr;
    for (const char* p = szPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            pLast = p;
    }
    return pLast ? pLast + 1 : szPath;
}

// The number a tile's file is kept under, times 256: from the table of file names where the file is in it, else as the
// file system counts it; 1 when there is no such file.
// 0x0000000140114860
int sub_0000000140114860(D2UnitStrc* pUnit, const Tile_140114860* pTile)
{
    Request_140114860 tRequest = {};
    tRequest.n18 = pTile->nId;
    tRequest.p40 = nullptr;
    unsigned char nUnit;
    nUnit = (unsigned char)sub_000000014027D8B0(pUnit);
    tRequest.nKind = 0;
    tRequest.b09 = true;
    tRequest.nUnit = nUnit;
    int nResult;
    if (!sub_0000000140113060(nullptr, &tRequest, &nResult, -1))
        return 1;
    char szPath[0x104];
    if (sub_0000000140C9B320(&tRequest, szPath))
    {
        const char* const szName = FileName_140114860(szPath);
        if (!g_0000000141E5AD98)
        {
            const unsigned int nHash = HashText_140114860(szName);
            const Entry_140114860* pFirst = (const Entry_140114860*)g_0000000141E5AD88;
            const Entry_140114860* const pEnd = pFirst + *(unsigned int*)&g_0000000141E5AD90;
            const Entry_140114860* pLast = pEnd;
            while (pFirst != pLast)
            {
                const Entry_140114860* const pMiddle = pFirst + (pLast - pFirst) / 2;
                if (pMiddle->nHash < nHash)
                    pFirst = pMiddle + 1;
                else if (pMiddle->nHash == nHash)
                {
                    pFirst = pMiddle;
                    break;
                }
                else
                    pLast = pMiddle;
            }
            if (pFirst != pEnd && pFirst->nHash == nHash)
                return pFirst->nNumber << 8;
        }
    }
    if (!sub_0000000140C9DDB0(&tRequest, nullptr, 1))
        return 1;
    return tRequest.nNumber << 8;
}
