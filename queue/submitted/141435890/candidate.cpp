struct Source_1414357D0
{
    char aPad00[0x20];
    const unsigned short* (*pfnGetWideText)(Source_1414357D0* pSource, int* pLength);   // 0x20
};

void* sub_0000000141435690(Source_1414357D0* pSource, int nBytes);   // 0x0000000141435690

// One bit for each of the 128 characters that may stand in the narrow text.
extern const unsigned int g_000000014170A600[4];   // 0x000000014170A600

// Returns the source's wide text as bytes, other characters than the allowed ones as 0; sets the error on a failure.
// 0x0000000141435890
unsigned char* sub_0000000141435890(Source_1414357D0* pSource, int* pLength, int* pError)
{
    if (pSource->pfnGetWideText)
    {
        const unsigned short* pText = pSource->pfnGetWideText(pSource, pLength);
        if (!pText)
            return nullptr;
        unsigned char* pResult = (unsigned char*)sub_0000000141435690(pSource, *pLength + 1);
        if (!pResult)
        {
            *pError = 7;
            return nullptr;
        }
        unsigned char* pTo = pResult;
        for (int i = *pLength + 1; i > 0; --i)
        {
            unsigned short c = *pText++;
            if (c > 0x7F || !(g_000000014170A600[c >> 5] & (1u << (c & 0x1F))))
                c = 0;
            *pTo++ = (unsigned char)c;
        }
        return pResult;
    }
    *pError = 0x10;
    return nullptr;
}
