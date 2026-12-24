#include <cstring>

int sub_0000000140B4F5E0(unsigned char nByte, unsigned int* pCodePoint, int* pState);   // 0x0000000140B4F5E0

// A setting with an optional override flag.
struct Settings_140490B10
{
    char pad00[7];
    bool bFirst;                            // 0x07
    bool bHasFirst;                         // 0x08
    char pad09[2];
    bool bSecond;                           // 0x0B
    bool bHasSecond;                        // 0x0C
    char pad0D[0x9B];
};

extern int g_0000000141CF2414;   // 0x0000000141CF2414
extern Settings_140490B10 g_0000000141D3AA00[];   // 0x0000000141D3AA00

// Whether a name is acceptable: a name starting with '_' always is; one holding more than six digits (counted over its
// UTF-8 characters) never is; otherwise the current settings decide.
// 0x0000000140490B10
bool sub_0000000140490B10(const char* pName)
{
    if (*pName == '_')
        return true;
    unsigned long long nLength = strlen(pName);
    int nDigits = 0;
    while (nLength)
    {
        const char* pStart = pName;
        const char* pEnd = pName + nLength;
        const char* p = pName;
        int nState = 0;
        unsigned int nCodePoint;
        bool bFirst = true;
        bool bDigit = false;
        for (;;)
        {
            if (p == pEnd)
            {
                nLength -= p - pStart;
                pName = p;
                break;
            }
            int nResult = sub_0000000140B4F5E0((unsigned char)*p, &nCodePoint, &nState);
            if (nResult == 0)
            {
                ++p;
                nLength -= p - pStart;
                pName = p;
                bDigit = nCodePoint - '0' <= 9;
                break;
            }
            if (nResult == 1)
            {
                ++p;
                bFirst = false;
            }
            else if (nResult == 3)
            {
                pName = bFirst ? p + 1 : p;
                nLength -= pName - pStart;
                break;
            }
        }
        if (bDigit)
            ++nDigits;
    }
    if (nDigits > 6)
        return false;
    const Settings_140490B10& tSettings = g_0000000141D3AA00[g_0000000141CF2414];
    if (tSettings.bHasFirst && !tSettings.bFirst)
        return false;
    return tSettings.bHasSecond ? tSettings.bSecond : true;
}
