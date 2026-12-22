// iblis: std:c++17
// FNV-1a over a NUL-terminated string (the loop LTCG made of 0x1400649B0's tail recursion).
inline unsigned long long HashString_140A617B0(const char* pString, unsigned long long nHash)
{
    unsigned char c;
    while ((c = (unsigned char)*pString++) != 0)
        nHash = (nHash ^ c) * 0x100000001B3ull;
    return nHash;
}

inline unsigned long long HashByte_140A617B0(unsigned long long nHash, unsigned char nByte)
{
    return (nHash ^ nByte) * 0x100000001B3ull;
}

inline unsigned long long HashDword_140A617B0(unsigned long long nHash, unsigned int nValue)
{
    for (int i = 0; i < 4; ++i)
        nHash = HashByte_140A617B0(nHash, (unsigned char)(nValue >> (i * 8)));
    return nHash;
}

struct Entry_140A617B0
{
    unsigned int nFirst;                    // 0x00
    unsigned char nSecond;                  // 0x04
    unsigned int nThird;                    // 0x08
    const char* pName;                      // 0x10
    unsigned int nFourth;                   // 0x18
};

struct Key_140A617B0
{
    unsigned int nFirst;                    // 0x00
    unsigned char nSecond;                  // 0x04
    unsigned int nCount;                    // 0x08
    const Entry_140A617B0* pEntries;        // 0x10
};

// FNV-1a hash of a key: its two leading fields, then each entry's fields and name.
// 0x0000000140A617B0
unsigned long long sub_0000000140A617B0(const Key_140A617B0& tKey)
{
    unsigned long long o_nHash = 0xCBF29CE484222325ull;
    unsigned long long& nHash = o_nHash;
    nHash = HashDword_140A617B0(nHash, tKey.nFirst);
    nHash = HashByte_140A617B0(nHash, tKey.nSecond);
    for (unsigned int i = 0; i < tKey.nCount; ++i)
    {
        const Entry_140A617B0& tEntry = tKey.pEntries[i];
        nHash = HashDword_140A617B0(nHash, tEntry.nFirst);
        nHash = HashByte_140A617B0(nHash, tEntry.nSecond);
        nHash = HashDword_140A617B0(nHash, tEntry.nThird);
        nHash = HashString_140A617B0(tEntry.pName, nHash);
        nHash = HashDword_140A617B0(nHash, tEntry.nFourth);
    }
    return nHash;
}
