// 0x0000000140817D80  parse "<keyword>(a, b, ...)" with nCount numbers into pValues; anything else goes to the
// plain parser (and a wrong keyword is an error)
#include <string.h>
// The body is here because the compiler of the original knew it.
// 0x0000000140806260
static __declspec(noinline) void sub_0000000140806260(unsigned int* pFlags, void* p2, ...)
{
    *pFlags |= 0x20003;
}

#define PARSE_ERROR(...) sub_0000000140806260(pErrors, (void*)__VA_ARGS__)

const char* sub_000000014080C030(float* pValue, const char* pText, const char* pEnd);   // 0x000000014080C030
unsigned int sub_0000000140817CF0(const char* pText, unsigned int nLength, const char* szKeyword, unsigned int* pErrors);   // 0x0000000140817CF0

// 0x0000000140817D80
unsigned int sub_0000000140817D80(const char* pText, unsigned int nLength, float* pValues, unsigned int nCount, const char* szKeyword, void*, unsigned int* pErrors)
{
    if (strncmp(pText, szKeyword, nLength >= 7 ? 7 : nLength))
    {
        PARSE_ERROR("unexpected expression: \"%s\", expecting [%s];", pText, szKeyword);
        return 0;
    }
    const char* pStart = pText + 7;
    const char* pEnd = pStart + nLength;
    const char* p = sub_000000014080C030(pValues, pStart, pEnd);
    if (p)
    {
        for (unsigned int i = 1; i < nCount; ++i)
        {
            if (p >= pEnd - 1 || *p != ',')
                goto fail;
            p = sub_000000014080C030(&pValues[i], p + 1, pEnd);
            if (!p)
                goto fail;
        }
        if (*p == ')')
            return (unsigned int)(p - pText) + 1;
        return sub_0000000140817CF0(pText, nLength, szKeyword, pErrors);
    }
    if (!nCount)
        return sub_0000000140817CF0(pText, nLength, szKeyword, pErrors);
fail:
    memset(pValues, 0, nCount * sizeof(float));
    return sub_0000000140817CF0(pText, nLength, szKeyword, pErrors);
}
