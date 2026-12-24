// Copy-constructs a range of 0x540-byte entries into uninitialized storage and returns the end of the copies.
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Block_14047E700
{
    char aData[0x418];

    Block_14047E700(const Block_14047E700& other);   // 0x000000014047E700
};

struct String_1400357E0
{
    char aData[0x28];
};
struct StringView_14007E3B0;
// iblis: differs takes the source string as its view
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const String_1400357E0* pSource);   // 0x000000014007E3B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Entry_14047E290
{
    unsigned long long nKey;                // 0x000
    String_1400357E0 tName;                 // 0x008
    char unk0x30[0xF0];
    Block_14047E700 tBlock;                 // 0x120
    unsigned long long nValue;              // 0x538
};

// 0x000000014047E290
Entry_14047E290* sub_000000014047E290(const Entry_14047E290* pFirst, const Entry_14047E290* pLast, Entry_14047E290* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->nKey = pFirst->nKey;
        sub_000000014007E3B0(&pDest->tName, &pFirst->tName);
        new (&pDest->tBlock) Block_14047E700(pFirst->tBlock);
        pDest->nValue = pFirst->nValue;
    }
    return pDest;
}
