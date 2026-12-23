struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// A string with N bytes kept in place.
template <unsigned long long N>
struct FixedString_140C2E330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[N];                        // 0x18

    FixedString_140C2E330& operator=(const FixedString_140C2E330& tOther)
    {
        if (this != &tOther)
            ((String_140035890*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Entry_140C2E330
{
    FixedString_140C2E330<0x40> tFirst;     // 0x00
    FixedString_140C2E330<0x80> tSecond;    // 0x58
    unsigned long long nF0;                 // 0xF0
    int nF8;                                // 0xF8
    unsigned long long n100;                // 0x100
    int n108;                               // 0x108
    int n10C;                               // 0x10C
    int n110;                               // 0x110
    int n114;                               // 0x114
    int n118;                               // 0x118
    int n11C;                               // 0x11C
    bool b120;                              // 0x120
};

// Copies [pFirst, pLast) over the entries at pDest; returns the end of the copy.
// 0x0000000140C2E330
Entry_140C2E330* sub_0000000140C2E330(const Entry_140C2E330* pFirst, const Entry_140C2E330* pLast, Entry_140C2E330* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
