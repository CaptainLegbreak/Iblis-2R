void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Entry_14097B4B0
{
    int n00;                                // 0x00
    char pad0x04[0x04];
    int n08;                                // 0x08
    char pad0x0C[0x04];
    unsigned long long aValue[5];           // 0x10
};

// Copy-constructs [pFirst, pLast) into raw storage at pDest; returns the end of the copies.
// 0x000000014097B4B0
Entry_14097B4B0* sub_000000014097B4B0(Entry_14097B4B0* pFirst, Entry_14097B4B0* pLast, Entry_14097B4B0* pDest)
{
    if (pFirst != pLast)
    {
        long long nOffset = (char*)pFirst - (char*)pDest;
        do
        {
            Entry_14097B4B0* pSource = (Entry_14097B4B0*)((char*)pDest + nOffset);
            pDest->n00 = pSource->n00;
            pDest->n08 = pSource->n08;
            pDest->aValue[0] = 1;
            sub_00000001400781C0(pDest->aValue, pSource->aValue);
            ++pDest;
        } while ((Entry_14097B4B0*)((char*)pDest + nOffset) != pLast);
    }
    return pDest;
}
