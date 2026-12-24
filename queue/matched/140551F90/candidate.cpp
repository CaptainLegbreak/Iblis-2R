struct Record_140551F90
{
    unsigned long long a[0xD0 / 8];
};

// Copies the records [pFirst, pLast) to pDest (trivially copyable elements); returns the end of the copy.
// 0x0000000140551F90
Record_140551F90* sub_0000000140551F90(const Record_140551F90* pFirst, const Record_140551F90* pLast, Record_140551F90* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
