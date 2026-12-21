// Copy-constructs a range of 0x540-byte entries into uninitialized storage and returns the end of the copies.
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Block_1404CAB30
{
    char aData[0x418];

    Block_1404CAB30(const Block_1404CAB30& other);   // 0x00000001404CAB30
};

struct String_140035890
{
    char aData[0x28];
};
struct StringView_14008DAA0;
// iblis: differs takes the source string as its view
String_140035890* sub_000000014008DAA0(String_140035890* pString, const String_140035890* pSource);   // 0x000000014008DAA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Entry_1404CA6C0
{
    unsigned long long nKey;                // 0x000
    String_140035890 tName;                 // 0x008
    char unk0x30[0xF0];
    Block_1404CAB30 tBlock;                 // 0x120
    unsigned long long nValue;              // 0x538
};

// 0x00000001404CA6C0
Entry_1404CA6C0* sub_00000001404CA6C0(const Entry_1404CA6C0* pFirst, const Entry_1404CA6C0* pLast, Entry_1404CA6C0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->nKey = pFirst->nKey;
        sub_000000014008DAA0(&pDest->tName, &pFirst->tName);
        new (&pDest->tBlock) Block_1404CAB30(pFirst->tBlock);
        pDest->nValue = pFirst->nValue;
    }
    return pDest;
}
