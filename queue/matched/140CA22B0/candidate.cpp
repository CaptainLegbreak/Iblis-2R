// Copies the 0x148-byte records [pFirst, pLast) to pDest one by one and returns the end of the copy.
struct Record_140CA22B0
{
    unsigned char aData[0x148];
};

// 0x0000000140CA22B0
Record_140CA22B0* sub_0000000140CA22B0(Record_140CA22B0* pFirst, Record_140CA22B0* pLast, Record_140CA22B0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
