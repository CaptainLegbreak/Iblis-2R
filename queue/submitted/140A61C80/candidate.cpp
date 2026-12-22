struct Part_140A61C80
{
    unsigned int nId;                       // 0x00
    const char* szName;                     // 0x08
    unsigned int n10;                       // 0x10
    unsigned char b14;                      // 0x14
    unsigned char b15;                      // 0x15
    unsigned char b16;                      // 0x16
};

struct Key_140A61C80
{
    unsigned int nParts;                    // 0x00
    const Part_140A61C80* pParts;           // 0x08
    unsigned int nValues;                   // 0x10
    const unsigned int* pValues;            // 0x18
    unsigned int n20;                       // 0x20
};

// FNV-1a, byte by byte.
template <class T> inline unsigned long long HashValue(const T& tValue, unsigned long long nHash);
template <> inline unsigned long long HashValue<unsigned char>(const unsigned char& b, unsigned long long nHash)
{
    const unsigned char* p = &b;
    for (unsigned int i = 0; i < sizeof(b); ++i)
        nHash = (nHash ^ p[i]) * 0x100000001B3ull;
    return nHash;
}
template <> inline unsigned long long HashValue<unsigned int>(const unsigned int& n, unsigned long long nHash)
{
    nHash = (nHash ^ (n & 0xFF)) * 0x100000001B3ull;
    nHash = (nHash ^ ((n >> 8) & 0xFF)) * 0x100000001B3ull;
    nHash = (nHash ^ ((n >> 16) & 0xFF)) * 0x100000001B3ull;
    nHash = (nHash ^ (n >> 24)) * 0x100000001B3ull;
    return nHash;
}
template <> inline unsigned long long HashValue<const char*>(const char* const& szValue, unsigned long long nHash)
{
    const char* sz = szValue;
    unsigned char c = *sz++;
    while (c != 0)
    {
        nHash = (nHash ^ c) * 0x100000001B3ull;
        c = *sz++;
    }
    return nHash;
}
template <> inline unsigned long long HashValue<Part_140A61C80>(const Part_140A61C80& tPart, unsigned long long nHash)
{
    nHash = HashValue(tPart.nId, nHash);
    nHash = HashValue(tPart.szName, nHash);
    nHash = HashValue(tPart.n10, nHash);
    nHash = HashValue(tPart.b14, nHash);
    nHash = HashValue(tPart.b15, nHash);
    nHash = HashValue(tPart.b16, nHash);
    return nHash;

}
// Hashes the key onto the given value: every part, every value and the last number.
// 0x0000000140A61C80
unsigned long long sub_0000000140A61C80(const Key_140A61C80* pKey, unsigned long long nHash)
{
    for (unsigned int i = 0; i < pKey->nParts; ++i)
        nHash = HashValue(pKey->pParts[i], nHash);
    for (unsigned int i = 0; i < pKey->nValues; ++i)
        nHash = HashValue(pKey->pValues[i], nHash);
    return HashValue(pKey->n20, nHash);
}
