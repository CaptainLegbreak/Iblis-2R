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
    signed char bMemoryOwned;
    signed char bPadding1;
    short nPadding2;
    void* pNewTrie;                     // 0x48
};

struct CaseProperties
{
    void* pMemory;                      // 0x00
    const int* pIndexes;                // 0x08
    const unsigned short* pExceptions;  // 0x10
    const unsigned short* pUnfold;      // 0x18
    Trie tTrie;                         // 0x20
};

// Gives the next code point of the text around a character: nDirection picks the way and is 0 to go on.
typedef int (*ContextIterator)(void* pContext, signed char nDirection);

int sub_0000000140A5EC30(const CaseProperties* pProperties, int c);   // 0x0000000140A5EC30
int sub_0000000140A5ECF0(const CaseProperties* pProperties, int c);   // 0x0000000140A5ECF0
int sub_0000000140A5EDB0(const CaseProperties* pProperties, int c);   // 0x0000000140A5EDB0
int sub_0000000140A5EE60(const char* pszLocale, int* pnLocale);   // 0x0000000140A5EE60

// 0x000000014159A3F0
extern const unsigned char g_000000014159A3F0[256];   // how many bits are set in a byte

// Where the value of a code point stands: 0x820 is the start of the first stage less what the lowest code points omit,
// and 0x140 leads the first halves of surrogate pairs to their own part of the second stage.
#define INDEX_RAW(offset, pIndex, c) \
    (((int)((pIndex)[(offset) + ((c) >> 5)]) << 2) + ((c) & 0x1F))
#define INDEX_FROM_SUPPLEMENTARY(pIndex, c) \
    (((int)((pIndex)[(pIndex)[0x820 + ((c) >> 11)] + (((c) >> 5) & 0x3F)]) << 2) + ((c) & 0x1F))

static __forceinline unsigned short GetValue(const Trie* pTrie, int c)
{
    const unsigned short* pIndex = pTrie->pIndex;
    return pIndex[(unsigned int)c < 0xD800 ? INDEX_RAW(0, pIndex, c) :
        (unsigned int)c <= 0xFFFF ? INDEX_RAW(c <= 0xDBFF ? 0x140 : 0, pIndex, c) :
            (unsigned int)c > 0x10FFFF ? pTrie->nIndexLength + 0x80 :
                c >= pTrie->nHighStart ? pTrie->nHighValueIndex : INDEX_FROM_SUPPLEMENTARY(pIndex, c)];
}

#define HAS_SLOT(flags, idx) ((flags) & (1 << (idx)))
#define SLOT_OFFSET(flags, idx) g_000000014159A3F0[(flags) & ((1 << (idx)) - 1)]
#define GET_SLOT_VALUE(excWord, idx, pExc16, value) \
    if (((excWord) & 0x100) == 0) \
    { \
        (pExc16) += SLOT_OFFSET(excWord, idx); \
        (value) = *pExc16; \
    } \
    else \
    { \
        (pExc16) += 2 * SLOT_OFFSET(excWord, idx); \
        (value) = *pExc16++; \
        (value) = ((value) << 16) | *pExc16; \
    }

enum
{
    kRoot = 1,
    kTurkish = 2,
    kLithuanian = 3
};

static __forceinline signed char IsPrecededBySoftDotted(const CaseProperties* pProperties, ContextIterator pfnIterator, void* pContext)
{
    int c;
    int nDotType;
    signed char nDirection;

    if (pfnIterator == nullptr)
        return 0;

    for (nDirection = -1; (c = pfnIterator(pContext, nDirection)) >= 0; nDirection = 0)
    {
        nDotType = sub_0000000140A5EDB0(pProperties, c);
        if (nDotType == 0x20)
            return 1;
        else if (nDotType != 0x60)
            return 0;
    }

    return 0;
}

// Gives the upper case or title case of a character: a code point, the length of a string that ppString then points
// to, or the complement of the character when it has no other case.
// 0x0000000140A5F4E0
int sub_0000000140A5F4E0(const CaseProperties* pProperties, int c, ContextIterator pfnIterator, void* pContext, const wchar_t** ppString, const char* pszLocale, int* pnLocale, bool bUpperNotTitle)
{
    int nResult;
    unsigned short nProps;

    nResult = c;
    nProps = GetValue(&pProperties->tTrie, c);
    if (!(nProps & 0x10))
    {
        if ((nProps & 3) == 1)
            nResult = c + ((short)nProps >> 7);
    }
    else
    {
        const unsigned short* pe = pProperties->pExceptions + (nProps >> 5);
        const unsigned short* pe2;
        unsigned short nExc = *pe++;
        int nFull, nSlot;

        pe2 = pe;

        if (nExc & 0x4000)
        {
            int nLocale = sub_0000000140A5EE60(pszLocale, pnLocale);

            if (nLocale == kTurkish && c == 0x69)
            {
                return 0x130;
            }
            else if (nLocale == kLithuanian && c == 0x307 && IsPrecededBySoftDotted(pProperties, pfnIterator, pContext))
            {
                return 0;
            }
        }
        else if (HAS_SLOT(nExc, 7))
        {
            GET_SLOT_VALUE(nExc, 7, pe, nFull);

            // The strings for lower case and case folding come first.
            ++pe;
            pe += nFull & 0xF;
            nFull >>= 4;
            pe += nFull & 0xF;
            nFull >>= 4;

            if (bUpperNotTitle)
            {
                nFull &= 0xF;
            }
            else
            {
                pe += nFull & 0xF;
                nFull = (nFull >> 4) & 0xF;
            }

            if (nFull != 0)
            {
                *ppString = (const wchar_t*)pe;
                return nFull;
            }
        }

        if (!bUpperNotTitle && HAS_SLOT(nExc, 3))
        {
            nSlot = 3;
        }
        else if (HAS_SLOT(nExc, 2))
        {
            nSlot = 2;
        }
        else
        {
            return ~c;
        }
        GET_SLOT_VALUE(nExc, nSlot, pe2, nResult);
    }

    return (nResult == c) ? ~nResult : nResult;
}
