#include <string.h>
struct D2FileTimeStrc
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
#pragma pack(push, 1)
struct Header_14048B9B0
{
    unsigned int nSignature;                // 0x000
    int nVersion;                           // 0x004
    int nSize;                              // 0x008
    int nChecksum;                          // 0x00C
    int n010;                               // 0x010
    unsigned int nFlags;                    // 0x014
    unsigned char nClass;                   // 0x018
    unsigned char nStats;                   // 0x019
    unsigned char nSkills;                  // 0x01A
    unsigned char nLevel;                   // 0x01B
    int nCreated;                           // 0x01C
    int nPlayed;                            // 0x020
    char pad024[0x54];
    unsigned char aComponents[16];          // 0x078
    unsigned char aColors[16];              // 0x088
    char pad098[0x60];
    unsigned char nKind;                    // 0x0F8
    char pad0F9[0x32];
    char szName[0x3D];                      // 0x12B
    char pad168[0x2B];
};
#pragma pack(pop)
static const unsigned char s_aComponents[16] = { 1, 1, 1, 1, 1, 0xFF, 0xFF, 0xFF, 1, 1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
extern Header_14048B9B0 g_0000000141DEF190;   // 0x0000000141DEF190

inline void CopyText(char* szOut, unsigned long long nMax, const char* szText)
{
    unsigned long long nLength = strlen(szText);
    unsigned long long nCopy = nMax - 1;
    if (nLength < nCopy)
        nCopy = nLength;
    memcpy(szOut, szText, nCopy);
    szOut[nCopy] = 0;
}
struct Ticks { long long n; };
inline unsigned long long ToNanoseconds(const Ticks& t)
{
    // non-original: a loop that runs once and does nothing; it keeps the multiplication behind the subtraction.
    for (int nOnce = 1; nOnce; --nOnce) {}
    return t.n * 100;
}
inline unsigned long long GetSystemNanoseconds()
{
    struct { D2FileTimeStrc tFile; union { D2FileTimeStrc tParts; unsigned long long n; }; } t;
    g_0000000141C2D868(&t.tFile);
    t.tParts.nHigh = t.tFile.nHigh;
    t.tParts.nLow = t.tFile.nLow;
    return ToNanoseconds(Ticks{static_cast<long long>(t.n - 0x19DB1DED53E8000)});
}
struct Time_14048B7E0
{
    long long nSeconds;                     // 0x00
    int nNanoseconds;                       // 0x08
    char pad0C[4];
};
inline Time_14048B7E0* SplitTime(Time_14048B7E0* pOut, unsigned long long nNanoseconds)
{
    Time_14048B7E0 tTime = {};
    tTime.nNanoseconds = static_cast<int>(nNanoseconds % 1000000000);
    tTime.nSeconds = nNanoseconds / 1000000000;
    *pOut = tTime;
    return pOut;
}
struct Pair_14048B7E0 { Time_14048B7E0 a; Time_14048B7E0 b; };
inline int GetSeconds(unsigned long long n) { Time_14048B7E0 t; char* p = reinterpret_cast<char*>(&t); for (int i = 0; i < 16; ++i) p[i] = 0; t.nSeconds = n / 1000000000; return static_cast<int>(t.nSeconds); }
// 14 bits as two bytes that are never zero.
inline void Encode14(unsigned char* pOut, unsigned short nValue)
{
    *pOut = static_cast<unsigned char>(nValue & 0x7F | 0x80);
    ++pOut;
    *pOut = static_cast<unsigned char>(nValue >> 7 & 0x7F | 0x80);
}

// Starts the save header of a new character, and writes how it looks into the text for the list of characters.
// 0x000000014048B7E0
void sub_000000014048B7E0(const char* szName, unsigned char nClass, unsigned long long pLook_, unsigned short nFlags, unsigned char nKind)
{
    unsigned char* pLook = (unsigned char*)pLook_;
    memset(&g_0000000141DEF190, 0, sizeof(g_0000000141DEF190));
    g_0000000141DEF190.nSignature = 0xAA55AA55;
    g_0000000141DEF190.nVersion = 105;
    CopyText(g_0000000141DEF190.szName, sizeof(g_0000000141DEF190.szName), szName);
    g_0000000141DEF190.nClass = nClass;
    g_0000000141DEF190.nLevel = 1;
    g_0000000141DEF190.nFlags = nFlags | 1;
    g_0000000141DEF190.nCreated = GetSeconds(GetSystemNanoseconds());
    g_0000000141DEF190.nPlayed = g_0000000141DEF190.nCreated;
    g_0000000141DEF190.nSize = sizeof(g_0000000141DEF190);
    g_0000000141DEF190.nStats = 16;
    g_0000000141DEF190.nSkills = 30;
    g_0000000141DEF190.nKind = nKind;
    Encode14(pLook, 17);
    pLook += 2;
    for (int i = 0; i < 16; ++i)
        g_0000000141DEF190.aComponents[i] = s_aComponents[i];
    for (int i = 0; i < 11; ++i)
    {
        *pLook = s_aComponents[i];
        ++pLook;
    }
    *pLook = static_cast<unsigned char>(nClass + 1);
    ++pLook;
    for (int i = 0; i < 16; ++i)
        g_0000000141DEF190.aColors[i] = 0xFF;
    for (int i = 0; i < 11; ++i)
    {
        *pLook = 0xFF;
        ++pLook;
    }
    const unsigned short nShown = static_cast<unsigned short>(g_0000000141DEF190.nFlags);
    *pLook = 1;
    ++pLook;
    Encode14(pLook, nShown);
    pLook += 2;
    Encode14(pLook, 0);
    pLook += 2;
    *pLook = 0xFF;
    ++pLook;
    *pLook = 0xFF;
    ++pLook;
    *pLook = 0xFF;
    ++pLook;
    *pLook = nKind;
    ++pLook;
    CopyText(reinterpret_cast<char*>(pLook), 1, "");
}
