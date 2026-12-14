void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Entry_140979D80
{
    int n00;                                // 0x00
    char pad0x04[0x04];
    int n08;                                // 0x08
    char pad0x0C[0x04];
    unsigned long long aValue[5];           // 0x10
};

// Copy-constructs [pFirst, pLast) into raw storage at pDest; returns the end of the copies.
// 0x0000000140979D80
Entry_140979D80* sub_0000000140979D80(Entry_140979D80* pFirst, Entry_140979D80* pLast, Entry_140979D80* pDest)
{
    if (pFirst != pLast)
    {
        long long nOffset = (char*)pFirst - (char*)pDest;
        do
        {
            Entry_140979D80* pSource = (Entry_140979D80*)((char*)pDest + nOffset);
            pDest->n00 = pSource->n00;
            pDest->n08 = pSource->n08;
            pDest->aValue[0] = 1;
            sub_000000014008F8C0(pDest->aValue, pSource->aValue);
            ++pDest;
        } while ((Entry_140979D80*)((char*)pDest + nOffset) != pLast);
    }
    return pDest;
}
