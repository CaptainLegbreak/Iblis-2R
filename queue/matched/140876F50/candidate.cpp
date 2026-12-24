// lower_bound over a sorted array of C strings for a (pointer, length) key: the first entry not ordered before it.
#include <cstring>

struct StringView_140876F50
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

// 0x0000000140876F50
const char** sub_0000000140876F50(const char** ppFirst, const char** ppLast, const StringView_140876F50* pKey)
{
    while (ppFirst != ppLast)
    {
        const char** ppMiddle = ppFirst + (ppLast - ppFirst) / 2;
        StringView_140876F50 tKey = { pKey->pData, pKey->nLength };
        if (tKey.Compare(*ppMiddle, *(*ppMiddle) ? strlen(*ppMiddle) : 0) > 0)
            ppFirst = ppMiddle + 1;
        else
            ppLast = ppMiddle;
    }
    return ppFirst;
}
