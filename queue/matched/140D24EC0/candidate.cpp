// Copies the 0x148-byte records [pFirst, pLast) to pDest one by one and returns the end of the copy.
struct Record_140D24EC0
{
    unsigned char aData[0x148];
};

// 0x0000000140D24EC0
Record_140D24EC0* sub_0000000140D24EC0(Record_140D24EC0* pFirst, Record_140D24EC0* pLast, Record_140D24EC0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
