#include <string.h>

int sub_0000000140BC9980(unsigned char nByte, unsigned int* pCodePoint, int* pState);   // 0x0000000140BC9980

// True when the UTF-8 text decodes cleanly and every code point fits in Latin-1 (0xFF or below).
// 0x000000014015CB40
bool sub_000000014015CB40(const char* szText)
{
    unsigned long long nLength = strlen(szText);
    while (nLength)
    {
        const char* pEnd = szText + nLength;
        int nState = 0;
        unsigned int nCodePoint;
        const char* p = szText;
        for (;;)
        {
            if (p == pEnd)
                return false;
            int nResult = sub_0000000140BC9980((unsigned char)*p, &nCodePoint, &nState);
            if (nResult == 0)
                break;
            if (nResult == 1)
                ++p;
            else if (nResult == 3)
                return false;
        }
        ++p;
        nLength -= p - szText;
        szText = p;
        if (nCodePoint > 0xFF)
            return false;
    }
    return true;
}
