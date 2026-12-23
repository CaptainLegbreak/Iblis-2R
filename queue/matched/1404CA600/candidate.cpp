struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// A string with 0x100 bytes in place.
struct String_1404CA600
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x100];                // 0x18

    String_1404CA600& operator=(const String_1404CA600& tOther)
    {
        if (this != &tOther)
            ((String_140035890*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Entry_1404CA600
{
    unsigned long long nId;             // 0x000
    String_1404CA600 tName;             // 0x008
    String_1404CA600 tPath;             // 0x120
    char pad238[0x538 - 0x238];
    unsigned long long nValue;          // 0x538

    Entry_1404CA600& operator=(const Entry_1404CA600& tOther)
    {
        nId = tOther.nId;
        tName = tOther.tName;
        tPath = tOther.tPath;
        nValue = tOther.nValue;
        return *this;
    }
};

// std::copy of the entries into already constructed storage.
// 0x00000001404CA600
Entry_1404CA600* sub_00000001404CA600(const Entry_1404CA600* pFirst, const Entry_1404CA600* pLast, Entry_1404CA600* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
