// lower_bound over a sorted array of C strings for a (pointer, length) key: the first entry not ordered before it.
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

// 0x00000001408E8380
const char** sub_00000001408E8380(const char** ppFirst, const char** ppLast, const StringView_1408E8380* pKey)
{
    while (ppFirst != ppLast)
    {
        const char** ppMiddle = ppFirst + (ppLast - ppFirst) / 2;
        StringView_1408E8380 tKey = { pKey->pData, pKey->nLength };
        if (tKey.Compare(*ppMiddle, *(*ppMiddle) ? strlen(*ppMiddle) : 0) > 0)
            ppFirst = ppMiddle + 1;
        else
            ppLast = ppMiddle;
    }
    return ppFirst;
}
