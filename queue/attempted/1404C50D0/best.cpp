int sub_0000000140BC9980(unsigned char nByte, unsigned int* pCodePoint, int* pState);   // 0x0000000140BC9980

struct Text_1404C50D0
{
    const unsigned char* pData;             // 0x00
    unsigned long long nSize;               // 0x08
};

// Counts the characters in the text, feeding the decoder a byte at a time: 0 ends a character, 1 asks for more,
// 3 ends it without using the byte (unless it was the first one).
// 0x00000001404C50D0
unsigned long long sub_00000001404C50D0(const Text_1404C50D0* pText)
{
    const unsigned char* p = pText->pData;
    unsigned long long nLeft = pText->nSize;
    unsigned long long nCount = 0;
    while (nLeft)
    {
        const unsigned char* pEnd = p + nLeft;
        int nState = 0;
        const unsigned char* pCur = p;
        bool bFirst = true;
        while (pCur != pEnd)
        {
            const unsigned char* pStart = pCur;
            unsigned int nCodePoint;
            int nResult = sub_0000000140BC9980(*pCur, &nCodePoint, &nState);
            if (nResult == 0)
            {
                ++pCur;
                break;
            }
            if (nResult == 1)
            {
                ++pCur;
                bFirst = false;
            }
            else if (nResult == 3)
            {
                pCur = bFirst ? pCur + 1 : pStart;
                break;
            }
        }
        nLeft -= pCur - p;
        ++nCount;
        p = pCur;
    }
    return nCount;
}
