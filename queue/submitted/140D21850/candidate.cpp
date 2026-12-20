// A 0x144-byte record copied as a whole.
struct Record_140D21850
{
    int aValues[0x144 / 4];
};

// Copies [pFirst, pLast) to pDest one record at a time; returns the end of the copy.
// 0x0000000140D21850
Record_140D21850* sub_0000000140D21850(const Record_140D21850* pFirst, const Record_140D21850* pLast, Record_140D21850* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
