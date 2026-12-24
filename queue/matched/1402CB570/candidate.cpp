#include "D2Assert.h"
struct Entry_1402CB570
{
    unsigned int nKey;                      // 0x00
    int nFirst;                             // 0x04
    int nSecond;                            // 0x08
    int nLimit;                             // 0x0C
};
struct Table_1402CB570
{
    Entry_1402CB570* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
    Entry_1402CB570* begin() const { return pEntries; }
    Entry_1402CB570* end() const { return pEntries + nCount; }
};
inline Entry_1402CB570* LowerBound(Entry_1402CB570* pFirst, Entry_1402CB570* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Entry_1402CB570* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
inline Entry_1402CB570* UpperBound(Entry_1402CB570* pFirst, Entry_1402CB570* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Entry_1402CB570* pMid = pFirst + (pLast - pFirst) / 2;
        if (!(nKey < pMid->nKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
// 0 when the table has an entry with this key and both numbers whose limit isn't below nValue, else 1.
// 0x00000001402CB570
int sub_00000001402CB570(const Table_1402CB570* pTable, unsigned int nKey, int nFirst, int nSecond, int nValue)
{
    Entry_1402CB570* pBegin = LowerBound(pTable->begin(), pTable->end(), nKey);
    Entry_1402CB570* pEnd = UpperBound(pTable->begin(), pTable->end(), nKey);
    for (Entry_1402CB570* p = pBegin; p != pEnd; ++p)
    {
        D2_ASSERT(p->nKey == nKey);
        if (p->nFirst == nFirst && p->nSecond == nSecond && p->nLimit >= nValue)
            return 0;
    }
    return 1;
}
