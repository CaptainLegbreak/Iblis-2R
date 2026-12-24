struct Key_1409EF360
{
    const char* szName;                     // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
};

// FNV-1a
__forceinline unsigned long long HashString_1409EF360(const char* sz)
{
    unsigned long long nHash = 0xCBF29CE484222325;
    for (unsigned char c = *sz++; c; c = *sz++)
        nHash = (nHash ^ c) * 0x100000001B3;
    return nHash;
}
template<class T> __forceinline unsigned long long Hash_1409EF360(const T& tValue, unsigned long long nHash)
{
    const unsigned char* p = (const unsigned char*)&tValue;
    for (unsigned long long i = 0; i < sizeof(T); ++i)
        nHash = (nHash ^ p[i]) * 0x100000001B3;
    return nHash;
}

// 0x00000001409EF360
unsigned long long sub_00000001409EF360(const Key_1409EF360* pKey)
{
    unsigned long long nHash = HashString_1409EF360(pKey->szName);
    nHash = Hash_1409EF360(pKey->n08, nHash);
    nHash = Hash_1409EF360(pKey->n10, nHash);
    return Hash_1409EF360(pKey->n18, nHash);
}
