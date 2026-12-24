// Copies the requested number of mantissa digits of a decoded float into a buffer
// (with a leading guard digit), rounds the last digit by the current rounding mode,
// then drops the guard digit or bumps the exponent when the rounding carried into it.

#include <string.h>

extern "C" int* __cdecl _errno(void);
extern "C" void __cdecl _invalid_parameter_noinfo(void);
extern "C" int __cdecl fegetround(void);

struct StrFlt_141514174
{
    int nSign;
    int nDecimalPoint;
    char* pMantissa;
};

// 0x0000000141514174
int sub_0000000141514174(char* pBuffer, unsigned long long nBufferCount, int nDigits, StrFlt_141514174* pFlt, int nTrailing, int nRoundingMode)
{
    int nError;
    if (pBuffer == 0 || nBufferCount == 0)
        goto InvalidArgument;
    pBuffer[0] = 0;
    if (nBufferCount <= (unsigned long long)((nDigits > 0 ? nDigits : 0) + 1))
    {
        nError = 34;
        goto Fail;
    }
    if (pFlt == 0)
    {
InvalidArgument:
        nError = 22;
Fail:
        *_errno() = nError;
        _invalid_parameter_noinfo();
        return nError;
    }

    char* pOut = pBuffer;
    char* pDigit = pFlt->pMantissa;
    *pOut++ = '0';
    while (nDigits > 0)
    {
        *pOut++ = *pDigit ? *pDigit++ : '0';
        --nDigits;
    }
    *pOut = 0;

    if (nDigits < 0)
        goto Done;
    {
        int nSign = pFlt->nSign;
        bool bRoundUp;
        if (nRoundingMode == 0)
            bRoundUp = *pDigit >= '5';
        else
        {
            int nMode = fegetround();
            if (nMode == 0)
            {
                if (*pDigit > '5')
                    goto RoundUp;
                if (*pDigit < '5')
                    goto Done;
                if (nTrailing == 0)
                    goto RoundUp;
                const char* p = pDigit + 1;
                while (*p == '0')
                    ++p;
                if (*p != 0)
                    goto RoundUp;
                bRoundUp = ((pDigit[-1] - '0') % 2) != 0;
            }
            else if (nMode == 0x200)
            {
                if (*pDigit == '0' || nSign == '-')
                    goto Done;
                goto RoundUp;
            }
            else if (nMode == 0x100)
            {
                if (*pDigit == '0' || nSign != '-')
                    goto Done;
                goto RoundUp;
            }
            else
                bRoundUp = false;
        }
        if (!bRoundUp)
            goto Done;
    }
RoundUp:
    {
        --pOut;
        while (*pOut == '9')
            *pOut-- = '0';
        *pOut += 1;
    }
Done:

    if (*pBuffer == '1')
        ++pFlt->nDecimalPoint;
    else
        memcpy(pBuffer, pBuffer + 1, strlen(pBuffer + 1) + 1);
    return 0;
}
