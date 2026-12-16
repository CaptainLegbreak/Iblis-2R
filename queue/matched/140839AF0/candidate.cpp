struct Record_140839AF0
{
    unsigned long long a[17];               // 0x00
};

// Copies the records in [pFirst, pLast) to pDest and returns the end of the copy.
// 0x0000000140839AF0
Record_140839AF0* sub_0000000140839AF0(const Record_140839AF0* pFirst, const Record_140839AF0* pLast, Record_140839AF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
