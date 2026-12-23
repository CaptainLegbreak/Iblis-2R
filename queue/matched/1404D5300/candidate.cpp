struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// A string with an inline buffer: the text pointer, its length and the buffer.
struct String_1404D5300
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    char aBuffer[0x48];                     // 0x10

    String_1404D5300& operator=(const String_1404D5300& tOther)
    {
        if (this != &tOther)
            ((String_140035890*)this)->assign(tOther.pText, tOther.nLength);
        return *this;
    }
};

// A 0x78-byte record: two ints, a name and three trailing values.
struct Record_1404D5300
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1404D5300 tName;                 // 0x08
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    unsigned long long n70;                 // 0x70
};

// Copies the records [pFirst, pLast) over pDest in order and returns the end of the destination (std::copy).
// 0x00000001404D5300
Record_1404D5300* sub_00000001404D5300(Record_1404D5300* pFirst, Record_1404D5300* pLast, Record_1404D5300* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
