
#include <cstring>

struct sub_000000014096E530_Entry
{
    bool bValid;                            // 0x00
    char pad0x01[0x0F];
    unsigned int nKey;                      // 0x10
    unsigned int nCount;                    // 0x14
    const unsigned int* pValues;            // 0x18
};

// 0x000000014096E530
bool sub_000000014096E530(const sub_000000014096E530_Entry* pThis, unsigned int nKey, unsigned int nCount, const unsigned int* pValues)
{
    if (!pThis->bValid || pThis->nKey != nKey || pThis->nCount != nCount)
    {
        return true;
    }
    if (nCount != 0 && memcmp(pValues, pThis->pValues, nCount * sizeof(unsigned int)) != 0)
    {
        return true;
    }
    return false;
}
