// A file path: its text in a string with an inline buffer (the capacity's top bit marks storage it doesn't own),
// built from a view; a relative path is hashed (FNV-1a, seeded with the base) for the resolver.
struct StringView_140AA0BC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Path_140AA0BC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0xA0];                     // 0x18
    void* pUnknownB8;                       // 0xB8
    int nUnknownC0;                         // 0xC0
    void* pUnknownC8;                       // 0xC8
    Path_140AA0BC0(StringView_140AA0BC0 tPath, int nBase);
};

Path_140AA0BC0* sub_0000000140AA0430(Path_140AA0BC0* pPath, StringView_140AA0BC0 tPath, unsigned long long nHash, int nBase);   // 0x0000000140AA0430

inline bool IsSlash_140AA0BC0(char c)
{
    return c == '/' || c == '\\';
}

inline bool IsAbsolute_140AA0BC0(const char* szPath)
{
    if (IsSlash_140AA0BC0(szPath[0]))
        return true;
    return szPath[0] && szPath[1] == ':' && IsSlash_140AA0BC0(szPath[2]);
}

inline unsigned long long Hash_140AA0BC0(const char* szText, unsigned long long nSeed)
{
    unsigned long long nHash = nSeed;
    const char* p = szText;
    for (char c = *p++; c; c = *p++)
        nHash = (nHash ^ (unsigned char)c) * 0x100000001B3ull;
    return nHash;
}

// 0x0000000140AA0BC0
Path_140AA0BC0::Path_140AA0BC0(StringView_140AA0BC0 tPath, int nBase)
{
    const unsigned long long nLength = tPath.nSize;
    if (nLength)
    {
        const char* szPath = tPath.pData;
        if (IsAbsolute_140AA0BC0(szPath))
        {
            sub_0000000140AA0430(this, StringView_140AA0BC0{ szPath, nLength }, 0, (int)0x80000000);
        }
        else
        {
            const unsigned long long nHash = Hash_140AA0BC0(szPath, (long long)nBase);
            sub_0000000140AA0430(this, StringView_140AA0BC0{ szPath, nLength }, nHash, nBase);
        }
    }
    else
    {
        pData = aInline;
        nSize = 0;
        aInline[0] = 0;
        nCapacity = 0x800000000000009Aull;
        pUnknownB8 = nullptr;
        nUnknownC0 = 0;
        pUnknownC8 = nullptr;
    }
}
