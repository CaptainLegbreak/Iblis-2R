struct Record_1407C8930
{
    unsigned long long a[17];               // 0x00
};

// Copies the records in [pFirst, pLast) to pDest and returns the end of the copy.
// 0x00000001407C8930
Record_1407C8930* sub_00000001407C8930(const Record_1407C8930* pFirst, const Record_1407C8930* pLast, Record_1407C8930* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
