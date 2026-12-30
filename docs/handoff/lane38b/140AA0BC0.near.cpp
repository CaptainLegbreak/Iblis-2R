#include <new>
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
    void Clear() { nCapacity = 0x800000000000009Aull; pData = aInline; nSize = 0; aInline[0] = 0; }
    struct String { char* p; unsigned long long n, c; char a[0xA0]; String() : p(a), n(0), c(0x800000000000009Aull) { a[0] = 0; } };
    void SetInline(unsigned long long n) { pData = aInline; nSize = n; }
    Path_140AA0BC0(StringView_140AA0BC0 tPath);
};

Path_140AA0BC0* sub_0000000140AA0430(Path_140AA0BC0* pPath, StringView_140AA0BC0 tPath, unsigned long long nHash);   // 0x0000000140AA0430

inline bool IsSlash_140AA0BC0(char c)
{
    return c == '/' || c == '\\';
}

inline bool IsAbsolute_140AA0BC0(const char* szPath)
{
    return IsSlash_140AA0BC0(szPath[0]) || (szPath[0] && szPath[1] == ':' && IsSlash_140AA0BC0(szPath[2]));
}

inline unsigned long long Hash_140AA0BC0(const char* szText, unsigned long long nSeed)
{
    unsigned long long nHash = nSeed;
const char* p = szText;
    while (char c = *p++)
        nHash = (nHash ^ (unsigned char)c) * 0x100000001B3ull;
    return nHash;
}

inline unsigned long long HashView(const StringView_140AA0BC0& t, unsigned long long nSeed) { return Hash_140AA0BC0(t.pData, nSeed); }
inline unsigned long long HashRef(const char* const& t, const unsigned long long& nSeed) { return Hash_140AA0BC0(t, nSeed); }
inline unsigned long long HashBase(const char* t, int nBase) { return Hash_140AA0BC0(t, (long long)nBase); }
inline int RootLength(const char* p)
{
    if (IsSlash_140AA0BC0(p[0])) return 1;
    if (p[0] && p[1] == ':' && IsSlash_140AA0BC0(p[2])) return 3;
    return 0;
}
inline bool HasDrive(const char* p) { return p[0] && p[1] == ':'; }
inline bool IsAbs2(const char* p) { return IsSlash_140AA0BC0(p[0]) || (HasDrive(p) && IsSlash_140AA0BC0(p[2])); }
inline bool IsRel(const char* p) { return !IsSlash_140AA0BC0(p[0]) && !(p[0] && p[1] == ':' && IsSlash_140AA0BC0(p[2])); }
inline bool IsRel2(const char* p)
{
    if (IsSlash_140AA0BC0(p[0])) return false;
    if (!p[0]) return true;
    if (p[1] != ':') return true;
    return !IsSlash_140AA0BC0(p[2]);
}
inline const char* SkipRoot(const char* p)
{
    if (IsSlash_140AA0BC0(p[0])) return p + 1;
    if (p[0] && p[1] == ':' && IsSlash_140AA0BC0(p[2])) return p + 3;
    return p;
}
inline bool IsAbs3(const char* p, const char* pEnd) { return IsAbsolute_140AA0BC0(p); }
struct Fnv
{
    unsigned long long n;
    Fnv(unsigned long long nSeed) : n(nSeed) {}
    Fnv& Add(const char* p) { while (unsigned char c = *p++) n = (n ^ (unsigned char)c) * 0x100000001B3ull; return *this; }
};

// 0x0000000140AA0BC0
Path_140AA0BC0::Path_140AA0BC0(StringView_140AA0BC0 tPath)
{
    const unsigned long long nLength = tPath.nSize;
    if (nLength)
    {
        const char* szPath = tPath.pData;
        if (RootLength(szPath))
        {
            sub_0000000140AA0430(this, StringView_140AA0BC0{ szPath, nLength }, 0);
        }
        else
        {
            Fnv tHash((long long)(int)0x80000000);
            tHash.Add(szPath);
            sub_0000000140AA0430(this, StringView_140AA0BC0{ szPath, nLength }, tHash.n);
        }
    }
    else
    {
        nSize = 0;
        pData = aInline;
        pData[0] = 0;
        nCapacity = 0x800000000000009Aull;
        pUnknownB8 = nullptr;
        nUnknownC0 = 0;
        pUnknownC8 = nullptr;
    }
}
