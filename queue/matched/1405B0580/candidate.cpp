unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
struct D2Object14005FDA0Strc;
void String_140064800(D2Object14005FDA0Strc* pObject);   // 0x0000000140064800
extern const char g_000000014164F340[];   // 0x000000014164F340

static inline unsigned int HashText(const char* szText, unsigned int nHash)
{
    unsigned char c = (unsigned char)szText[0];
    if (c)
    {
        unsigned char lower = (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
        return sub_00000001400C5D90(szText + 1, (lower ^ nHash) * 0x1000193);
    }
    return nHash;
}

struct Named_1405B0580
{
    const void* pVtbl;                      // 0x00
    const char* szName;                     // 0x08 (start of the member sub_140064800 builds)
    char aUnk10[0xB0];
    unsigned int nHash;                     // 0xC0
    int nC4;                                // 0xC4
    bool bC8;                               // 0xC8

    Named_1405B0580();
};

// Builds the name member, then caches the case-insensitive FNV-1a hash of the name and clears the state.
// 0x00000001405B0580
Named_1405B0580::Named_1405B0580()
{
    pVtbl = g_000000014164F340;
    String_140064800(reinterpret_cast<D2Object14005FDA0Strc*>(&szName));
    nHash = HashText(szName, 0x811C9DC5);
    nC4 = 0;
    bC8 = false;
}
