struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A string with an inline buffer: the text pointer, its length and the buffer.
struct String_140488BE0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    char aBuffer[0x48];                     // 0x10

    String_140488BE0& operator=(const String_140488BE0& tOther)
    {
        if (this != &tOther)
            ((String_1400357E0*)this)->assign(tOther.pText, tOther.nLength);
        return *this;
    }
};

// A 0x78-byte record: two ints, a name and three trailing values.
struct Record_140488BE0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_140488BE0 tName;                 // 0x08
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    unsigned long long n70;                 // 0x70
};

// Copies the records [pFirst, pLast) over pDest in order and returns the end of the destination (std::copy).
// 0x0000000140488BE0
Record_140488BE0* sub_0000000140488BE0(Record_140488BE0* pFirst, Record_140488BE0* pLast, Record_140488BE0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
