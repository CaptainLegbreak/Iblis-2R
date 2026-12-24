#include "D2Assert.h"
struct Entry_140282080
{
    unsigned int nKey;                      // 0x00
    int nFirst;                             // 0x04
    int nSecond;                            // 0x08
    int nLimit;                             // 0x0C
};
struct Table_140282080
{
    Entry_140282080* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
    Entry_140282080* begin() const { return pEntries; }
    Entry_140282080* end() const { return pEntries + nCount; }
};
inline Entry_140282080* LowerBound(Entry_140282080* pFirst, Entry_140282080* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Entry_140282080* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
inline Entry_140282080* UpperBound(Entry_140282080* pFirst, Entry_140282080* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Entry_140282080* pMid = pFirst + (pLast - pFirst) / 2;
        if (!(nKey < pMid->nKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
// 0 when the table has an entry with this key and both numbers whose limit isn't below nValue, else 1.
// 0x0000000140282080
int sub_0000000140282080(const Table_140282080* pTable, unsigned int nKey, int nFirst, int nSecond, int nValue)
{
    Entry_140282080* pBegin = LowerBound(pTable->begin(), pTable->end(), nKey);
    Entry_140282080* pEnd = UpperBound(pTable->begin(), pTable->end(), nKey);
    for (Entry_140282080* p = pBegin; p != pEnd; ++p)
    {
        D2_ASSERT(p->nKey == nKey);
        if (p->nFirst == nFirst && p->nSecond == nSecond && p->nLimit >= nValue)
            return 0;
    }
    return 1;
}
