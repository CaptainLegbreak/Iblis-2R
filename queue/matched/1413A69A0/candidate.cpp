struct Source_1413A69A0
{
    char aPad00[0x28];
    const unsigned char* (*pfnGetText)(Source_1413A69A0* pSource, int* pLength);   // 0x28
};

void* sub_00000001413A6860(Source_1413A69A0* pSource, int nBytes);   // 0x00000001413A6860

// Returns the source's text widened to 16 bits a character, with its length; sets the error on a failure.
// 0x00000001413A69A0
unsigned short* sub_00000001413A69A0(Source_1413A69A0* pSource, int* pLength, int* pError)
{
    int nLength = 0;
    unsigned short* pResult = nullptr;
    if (pSource->pfnGetText)
    {
        const unsigned char* pText = pSource->pfnGetText(pSource, &nLength);
        if (pText)
        {
            pResult = (unsigned short*)sub_00000001413A6860(pSource, nLength * 2 + 2);
            if (!pResult)
            {
                *pError = 7;
            }
            else
            {
                unsigned short* pTo = pResult;
                for (int i = nLength + 1; i > 0; --i)
                    *pTo++ = *pText++;
            }
        }
    }
    else
    {
        *pError = 0x10;
    }
    if (pLength)
        *pLength = nLength;
    return pResult;
}
