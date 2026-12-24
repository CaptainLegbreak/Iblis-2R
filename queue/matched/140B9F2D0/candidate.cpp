// Moves the 0x58-byte records in [pFirst, pLast) onto pDest (std::move over a range): copies the int and
// move-assigns the two inline strings with 0x14007A040. Returns the end of the destination range.

struct InlineString16_0000000140B9F2D0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aInline[16];           // 0x18
};

void MoveFrom(InlineString16_0000000140B9F2D0* pDest, InlineString16_0000000140B9F2D0* pSource);   // 0x000000014007A040
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Record_0000000140B9F2D0
{
    int nId;                                    // 0x00
    InlineString16_0000000140B9F2D0 tFirst;     // 0x08
    InlineString16_0000000140B9F2D0 tSecond;    // 0x30
};

// 0x0000000140B9F2D0
Record_0000000140B9F2D0* sub_0000000140B9F2D0(Record_0000000140B9F2D0* pFirst, Record_0000000140B9F2D0* pLast, Record_0000000140B9F2D0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->nId = pFirst->nId;
        MoveFrom(&pDest->tFirst, &pFirst->tFirst);
        MoveFrom(&pDest->tSecond, &pFirst->tSecond);
    }
    return pDest;
}
