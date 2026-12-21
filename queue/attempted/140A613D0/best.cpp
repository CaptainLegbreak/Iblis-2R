// 64-bit FNV-1a hash of a list of 16-byte entries (three bytes, then three 32-bit values; the padding byte is
// skipped) followed by the list's trailing 32-bit value.
typedef unsigned long long U64;

static __forceinline U64 HashBytes_140A613D0(U64 nHash, const void* pData, U64 nSize)
{
    const unsigned char* pBytes = (const unsigned char*)pData;
    for (U64 i = 0; i < nSize; ++i)
    {
        nHash ^= pBytes[i];
        nHash *= 0x100000001B3ull;
    }
    return nHash;
}

template <class T>
static __forceinline U64 Hash_140A613D0(U64 nHash, const T& tValue)
{
    return HashBytes_140A613D0(nHash, &tValue, sizeof(T));
}

struct Entry_140A613D0
{
    unsigned char n0;                           // 0x00
    unsigned char n1;                           // 0x01
    unsigned char n2;                           // 0x02
    unsigned int n4;                            // 0x04
    unsigned int n8;                            // 0x08
    unsigned int nC;                            // 0x0C
};

struct List_140A613D0
{
    unsigned int nCount;                        // 0x00
    Entry_140A613D0* pEntries;                  // 0x08
    unsigned int n10;                           // 0x10
};

// 0x0000000140A613D0
U64 sub_0000000140A613D0(const List_140A613D0* pList)
{
    U64 nHash = 0xCBF29CE484222325ull;
    const Entry_140A613D0* pEnd = pList->pEntries + pList->nCount;
    for (const Entry_140A613D0* p = pList->pEntries; p != pEnd; ++p)
    {
        Entry_140A613D0 tEntry = *p;
        nHash = Hash_140A613D0(nHash, tEntry.n0);
        nHash = Hash_140A613D0(nHash, tEntry.n1);
        nHash = Hash_140A613D0(nHash, tEntry.n2);
        nHash = Hash_140A613D0(nHash, tEntry.n4);
        nHash = Hash_140A613D0(nHash, tEntry.n8);
        nHash = Hash_140A613D0(nHash, tEntry.nC);
    }
    return Hash_140A613D0(nHash, pList->n10);
}
