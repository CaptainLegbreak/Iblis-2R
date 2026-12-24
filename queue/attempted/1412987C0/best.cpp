// 0x00000001412987C0  parses a boolean from a string view: true for "true", "True" or "1", false otherwise.

#include <cstring>

extern const char g_0000000141666DA8[];   // 0x0000000141666DA8  "1"

struct StringView_1412987C0
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08
};

static inline int Compare_1412987C0(const char* pData, unsigned long long nLength, const char* pOther, unsigned long long nOther)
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

// 0x00000001412987C0
void sub_00000001412987C0(const StringView_1412987C0* pText, bool* pValue)
{
    const char* pData = pText->pData;
    unsigned long long nLength = pText->nLength;
    if (Compare_1412987C0(pData, nLength, "true", 4) == 0
        || Compare_1412987C0(pData, nLength, "True", 4) == 0
        || Compare_1412987C0(pData, nLength, g_0000000141666DA8, 1) == 0)
        *pValue = true;
    else
        *pValue = false;
}
