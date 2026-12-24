struct Source_1413A69A0
{
    char aPad00[0x20];
    const unsigned short* (*pfnGetWideText)(Source_1413A69A0* pSource, int* pLength);   // 0x20
};

void* sub_00000001413A6860(Source_1413A69A0* pSource, int nBytes);   // 0x00000001413A6860

// One bit for each of the 128 characters that may stand in the narrow text.
extern const unsigned int g_000000014161E868[4];   // 0x000000014161E868

// Returns the source's wide text as bytes, other characters than the allowed ones as 0; sets the error on a failure.
// 0x00000001413A6A60
unsigned char* sub_00000001413A6A60(Source_1413A69A0* pSource, int* pLength, int* pError)
{
    if (pSource->pfnGetWideText)
    {
        const unsigned short* pText = pSource->pfnGetWideText(pSource, pLength);
        if (!pText)
            return nullptr;
        unsigned char* pResult = (unsigned char*)sub_00000001413A6860(pSource, *pLength + 1);
        if (!pResult)
        {
            *pError = 7;
            return nullptr;
        }
        unsigned char* pTo = pResult;
        for (int i = *pLength + 1; i > 0; --i)
        {
            unsigned short c = *pText++;
            if (c > 0x7F || !(g_000000014161E868[c >> 5] & (1u << (c & 0x1F))))
                c = 0;
            *pTo++ = (unsigned char)c;
        }
        return pResult;
    }
    *pError = 0x10;
    return nullptr;
}
