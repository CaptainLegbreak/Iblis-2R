// upper_bound over a sorted array of 0x28-byte entries keyed by a (pointer, length) string at +0: the first entry
// ordered after the key.
#include <cstring>

struct StringView_1408E8380
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08

    int Compare(const char* szOther, unsigned long long nOtherLength) const
    {
        unsigned long long nCount = nOtherLength < nLength ? nOtherLength : nLength;
        int nResult = nCount ? memcmp(pData, szOther, nCount) : 0;
        if (nResult)
            return nResult;
        return (int)nLength - (int)nOtherLength;
    }
};

struct Entry_1407D9060
{
    StringView_1408E8380 tName;             // 0x00
    char pad10[0x28 - 0x10];
};

// 0x00000001407D9060
Entry_1407D9060* sub_00000001407D9060(Entry_1407D9060* pFirst, Entry_1407D9060* pLast, const StringView_1408E8380* pKey)
{
    while (pFirst != pLast)
    {
        Entry_1407D9060* pMiddle = pFirst + (pLast - pFirst) / 2;
        StringView_1408E8380 tKey = { pKey->pData, pKey->nLength };
        if (tKey.Compare(pMiddle->tName.pData, pMiddle->tName.nLength) < 0)
        {
            pLast = pMiddle;
            continue;
        }
        pFirst = pMiddle + 1;
    }
    return pFirst;
}
