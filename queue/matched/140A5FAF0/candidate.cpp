// A two-stage table of 16-bit values for every code point.
struct Trie
{
    const unsigned short* pIndex;       // 0x00
    const unsigned short* pData16;      // 0x08
    const unsigned int* pData32;        // 0x10
    int nIndexLength;                   // 0x18
    int nDataLength;                    // 0x1C
    unsigned short nIndex2Null;         // 0x20
    unsigned short nDataNull;           // 0x22
    unsigned int nInitialValue;         // 0x24
    unsigned int nErrorValue;           // 0x28
    int nHighStart;                     // 0x2C
    int nHighValueIndex;                // 0x30
    void* pMemory;                      // 0x38
    int nMemoryLength;                  // 0x40
    signed char bMemoryOwned;           // 0x44
    signed char bPadding1;              // 0x45
    short nPadding2;                    // 0x46
    void* pNewTrie;                     // 0x48
};

struct CaseProperties
{
    void* pMemory;                      // 0x00
    const int* pIndexes;                // 0x08
    const unsigned short* pExceptions;  // 0x10
    const unsigned short* pUnfold;      // 0x18
    Trie tTrie;                         // 0x20
    unsigned char aFormatVersion[4];    // 0x70
};

// Gives the next code point of the text around a character: nDirection picks the way and is 0 to go on.
typedef int (*ContextIterator)(void* pContext, signed char nDirection);

int sub_0000000140A5EC30(const CaseProperties* pProperties, int c);   // 0x0000000140A5EC30
int sub_0000000140A5ECF0(const CaseProperties* pProperties, int c);   // 0x0000000140A5ECF0
int sub_0000000140A5EDB0(const CaseProperties* pProperties, int c);   // 0x0000000140A5EDB0
int sub_0000000140A5EE60(const char* pszLocale, int* pnLocale);   // 0x0000000140A5EE60

// Where the value of a code point stands: 0x820 is the start of the first stage less what the lowest code points omit,
// and 0x140 leads the first halves of surrogate pairs to their own part of the second stage.
#define INDEX_RAW(offset, pIndex, c) \
    (((int)((pIndex)[(offset) + ((c) >> 5)]) << 2) + ((c) & 0x1F))
#define INDEX_FROM_SUPPLEMENTARY(pIndex, c) \
    (((int)((pIndex)[(pIndex)[0x820 + ((c) >> 11)] + (((c) >> 5) & 0x3F)]) << 2) + ((c) & 0x1F))

static __forceinline unsigned short GetValue(const unsigned short* pIndex, int nIndexLength, int nHighStart, int nHighValueIndex, int c)
{
    return pIndex[(unsigned int)c < 0xD800 ? INDEX_RAW(0, pIndex, c) :
        (unsigned int)c <= 0xFFFF ? INDEX_RAW(c <= 0xDBFF ? 0x140 : 0, pIndex, c) :
            (unsigned int)c > 0x10FFFF ? nIndexLength + 0x80 :
                c >= nHighStart ? nHighValueIndex : INDEX_FROM_SUPPLEMENTARY(pIndex, c)];
}

enum
{
    kRoot = 1,
    kTurkish = 2,
    kLithuanian = 3
};

// The case properties of every code point.
// 0x000000014159A7F0
extern const CaseProperties g_000000014159A7F0;

// What that table holds in these fields. The compiler of the original saw its contents and used the numbers themselves,
// but not the pointers.
static const int kIndexLength = 3228;
static const int kHighStart = 0xE0800;
static const int kHighValueIndex = 0x2CFC;

// 0x0000000141568C30
extern const char g_0000000141568C30[];   // ""

int sub_0000000140A5EFE0(const CaseProperties* pProperties, int c, ContextIterator pfnIterator, void* pContext, const wchar_t** ppString, const char* pszLocale, int* pnLocale);   // 0x0000000140A5EFE0
int sub_0000000140A5F4E0(const CaseProperties* pProperties, int c, ContextIterator pfnIterator, void* pContext, const wchar_t** ppString, const char* pszLocale, int* pnLocale, bool bUpperNotTitle);   // 0x0000000140A5F4E0
// iblis: differs the verified caller only passes its arguments on and calls them all pointers; the function itself takes these

static __forceinline signed char IsSoftDotted(const CaseProperties* pProperties, int c)
{
    return (signed char)(sub_0000000140A5EDB0(pProperties, c) == 0x20);
}

static __forceinline signed char IsCaseSensitive(const CaseProperties* pProperties, int c)
{
    unsigned short nProps = GetValue(pProperties->tTrie.pIndex, kIndexLength, kHighStart, kHighValueIndex, c);
    return (signed char)((nProps & 8) != 0);
}

static __forceinline int ToFullUpper(const CaseProperties* pProperties, int c, ContextIterator pfnIterator, void* pContext, const wchar_t** ppString, const char* pszLocale, int* pnLocale)
{
    return sub_0000000140A5F4E0(pProperties, c, pfnIterator, pContext, ppString, pszLocale, pnLocale, true);
}

static __forceinline int ToFullTitle(const CaseProperties* pProperties, int c, ContextIterator pfnIterator, void* pContext, const wchar_t** ppString, const char* pszLocale, int* pnLocale)
{
    return sub_0000000140A5F4E0(pProperties, c, pfnIterator, pContext, ppString, pszLocale, pnLocale, false);
}

// Tells whether a character has one of the case properties.
// 0x0000000140A5FAF0
int sub_0000000140A5FAF0(int c, int nProperty)
{
    const wchar_t* pszResult;
    int nLocale;

    const CaseProperties* pProperties = &g_000000014159A7F0;
    if (pProperties == nullptr)
        return 0;
    switch (nProperty)
    {
    case 22:
        return (signed char)(1 == sub_0000000140A5EC30(pProperties, c));
    case 30:
        return (signed char)(2 == sub_0000000140A5EC30(pProperties, c));
    case 27:
        return IsSoftDotted(pProperties, c);
    case 34:
        return IsCaseSensitive(pProperties, c);
    case 49:
        return (signed char)(0 != sub_0000000140A5EC30(pProperties, c));
    case 50:
        return (signed char)(sub_0000000140A5ECF0(pProperties, c) >> 2);
    case 51:
        nLocale = kRoot;
        return (signed char)(sub_0000000140A5EFE0(pProperties, c, nullptr, nullptr, &pszResult, g_0000000141568C30, &nLocale) >= 0);
    case 52:
        nLocale = kRoot;
        return (signed char)(ToFullUpper(pProperties, c, nullptr, nullptr, &pszResult, g_0000000141568C30, &nLocale) >= 0);
    case 53:
        nLocale = kRoot;
        return (signed char)(ToFullTitle(pProperties, c, nullptr, nullptr, &pszResult, g_0000000141568C30, &nLocale) >= 0);
    case 55:
        nLocale = kRoot;
        return (signed char)(sub_0000000140A5EFE0(pProperties, c, nullptr, nullptr, &pszResult, g_0000000141568C30, &nLocale) >= 0
            || ToFullUpper(pProperties, c, nullptr, nullptr, &pszResult, g_0000000141568C30, &nLocale) >= 0
            || ToFullTitle(pProperties, c, nullptr, nullptr, &pszResult, g_0000000141568C30, &nLocale) >= 0);
    default:
        return 0;
    }
}
