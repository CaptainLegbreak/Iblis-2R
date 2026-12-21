// Moves the 0x58-byte records in [pFirst, pLast) onto pDest (std::move over a range): copies the int and
// move-assigns the two inline strings with 0x140088E90. Returns the end of the destination range.

struct InlineString16_0000000140C19FA0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aInline[16];           // 0x18
};

void Payload_1402A5F60(InlineString16_0000000140C19FA0* pDest, InlineString16_0000000140C19FA0* pSource);   // 0x0000000140088E90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Record_0000000140C19FA0
{
    int nId;                                    // 0x00
    InlineString16_0000000140C19FA0 tFirst;     // 0x08
    InlineString16_0000000140C19FA0 tSecond;    // 0x30
};

// 0x0000000140C19FA0
Record_0000000140C19FA0* sub_0000000140C19FA0(Record_0000000140C19FA0* pFirst, Record_0000000140C19FA0* pLast, Record_0000000140C19FA0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->nId = pFirst->nId;
        Payload_1402A5F60(&pDest->tFirst, &pFirst->tFirst);
        Payload_1402A5F60(&pDest->tSecond, &pFirst->tSecond);
    }
    return pDest;
}
