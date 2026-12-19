struct Record_1405C0A00
{
    unsigned long long a[0xD0 / 8];
};

// Copies the records [pFirst, pLast) to pDest (trivially copyable elements); returns the end of the copy.
// 0x00000001405C0A00
Record_1405C0A00* sub_00000001405C0A00(const Record_1405C0A00* pFirst, const Record_1405C0A00* pLast, Record_1405C0A00* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
