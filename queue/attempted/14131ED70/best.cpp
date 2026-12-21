// 0x000000014131ED70  parses a boolean from a string view: true for "true", "True" or "1", false otherwise.

#include <cstring>

extern const char g_0000000141753AB8[];   // 0x0000000141753AB8  "1"

struct StringView_14131ED70
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08
};

static inline int Compare_14131ED70(const char* pData, unsigned long long nLength, const char* pOther, unsigned long long nOther)
{
    unsigned long long nCompare = nLength < nOther ? nLength : nOther;
    if (nCompare)
    {
        int nResult = memcmp(pData, pOther, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLength - nOther);
}

// 0x000000014131ED70
void sub_000000014131ED70(const StringView_14131ED70* pText, bool* pValue)
{
    const char* pData = pText->pData;
    unsigned long long nLength = pText->nLength;
    if (Compare_14131ED70(pData, nLength, "true", 4) == 0
        || Compare_14131ED70(pData, nLength, "True", 4) == 0
        || Compare_14131ED70(pData, nLength, g_0000000141753AB8, 1) == 0)
        *pValue = true;
    else
        *pValue = false;
}
