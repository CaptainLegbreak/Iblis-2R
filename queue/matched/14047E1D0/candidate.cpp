struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A string with 0x100 bytes in place.
struct String_14047E1D0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x100];                // 0x18

    String_14047E1D0& operator=(const String_14047E1D0& tOther)
    {
        if (this != &tOther)
            ((String_1400357E0*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Entry_14047E1D0
{
    unsigned long long nId;             // 0x000
    String_14047E1D0 tName;             // 0x008
    String_14047E1D0 tPath;             // 0x120
    char pad238[0x538 - 0x238];
    unsigned long long nValue;          // 0x538

    Entry_14047E1D0& operator=(const Entry_14047E1D0& tOther)
    {
        nId = tOther.nId;
        tName = tOther.tName;
        tPath = tOther.tPath;
        nValue = tOther.nValue;
        return *this;
    }
};

// std::copy of the entries into already constructed storage.
// 0x000000014047E1D0
Entry_14047E1D0* sub_000000014047E1D0(const Entry_14047E1D0* pFirst, const Entry_14047E1D0* pLast, Entry_14047E1D0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
