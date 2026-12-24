#include <atomic>
struct D2UnitStrc;
int sub_0000000140236A20(D2UnitStrc* pUnit);   // 0x0000000140236A20
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90

struct Tile_1400F55C0
{
    int n00;                                // 0x00
    int nId;                                // 0x04
};
// How a file is asked for; the name comes back in it.
struct Request_1400F55C0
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
int sub_00000001400F3D00(void* p0, Request_1400F55C0* pRequest, void* pResult, int nIndex);   // 0x00000001400F3D00
int sub_0000000140C1F850(Request_1400F55C0* pRequest, char* szPath);   // 0x0000000140C1F850
int sub_0000000140C222E0(Request_1400F55C0* pRequest, void* p1, int n2);   // 0x0000000140C222E0

struct Entry_1400F55C0
{
    unsigned int nHash;                     // 0x00
    int nNumber;                            // 0x04
};
extern void* g_0000000141D6B9B8;   // 0x0000000141D6B9B8
extern void* g_0000000141D6B9C0;   // 0x0000000141D6B9C0
// Set with xchg by 0x0000000140C1F4C0, so it is atomic.
extern std::atomic<bool> g_0000000141D6455C;   // 0x0000000141D6455C

inline unsigned char ToLower_1400F55C0(unsigned char c)
{
    return (unsigned char)((unsigned char)(c - 'A') <= 25 ? c + 32 : c);
}
__forceinline unsigned int HashText_1400F55C0(const char* szText)
{
    return *szText ? sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ ToLower_1400F55C0(*szText)) * 0x1000193) : 0x811C9DC5;
}
__forceinline const char* FileName_1400F55C0(const char* szPath)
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
// 0x00000001400F55C0
int sub_00000001400F55C0(D2UnitStrc* pUnit, const Tile_1400F55C0* pTile)
{
    Request_1400F55C0 tRequest = {};
    tRequest.n18 = pTile->nId;
    tRequest.p40 = nullptr;
    unsigned char nUnit;
    nUnit = (unsigned char)sub_0000000140236A20(pUnit);
    tRequest.nKind = 0;
    tRequest.b09 = true;
    tRequest.nUnit = nUnit;
    int nResult;
    if (!sub_00000001400F3D00(nullptr, &tRequest, &nResult, -1))
        return 1;
    char szPath[0x104];
    if (sub_0000000140C1F850(&tRequest, szPath))
    {
        const char* const szName = FileName_1400F55C0(szPath);
        if (!g_0000000141D6455C)
        {
            const unsigned int nHash = HashText_1400F55C0(szName);
            const Entry_1400F55C0* pFirst = (const Entry_1400F55C0*)g_0000000141D6B9B8;
            const Entry_1400F55C0* const pEnd = pFirst + *(unsigned int*)&g_0000000141D6B9C0;
            const Entry_1400F55C0* pLast = pEnd;
            while (pFirst != pLast)
            {
                const Entry_1400F55C0* const pMiddle = pFirst + (pLast - pFirst) / 2;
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
    if (!sub_0000000140C222E0(&tRequest, nullptr, 1))
        return 1;
    return tRequest.nNumber << 8;
}
