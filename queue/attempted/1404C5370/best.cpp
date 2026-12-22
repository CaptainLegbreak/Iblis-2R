// UTF-8 decoder step: feeds one byte, returns 0 when a character is complete, 1 to go on, 3 on a bad byte.
int sub_0000000140BC9980(unsigned char nByte, unsigned int* pCodepoint, unsigned int* pState);   // 0x0000000140BC9980

struct View_1404C5370
{
    const unsigned char* pData;             // 0x00
    unsigned long long nSize;               // 0x08
};

// Counts the whole UTF-8 characters at the start of the text that fit in nBudget bytes.
// 0x00000001404C5370
unsigned long long sub_00000001404C5370(const View_1404C5370* pText, unsigned long long nBudget)
{
    unsigned long long nSize = pText->nSize;
    const unsigned char* p = pText->pData;
    unsigned long long nCount = 0;
    while (nSize)
    {
        const unsigned char* pEnd = p + nSize;
        unsigned int nState = 0;
        const unsigned char* pStart = p;
        const unsigned char* q = p;
        bool bFirst = true;
        while (q != pEnd)
        {
            const unsigned char* pPrev = q;
            unsigned int nCodepoint;
            switch (sub_0000000140BC9980(*q, &nCodepoint, &nState))
            {
            case 0:
                ++q;
                goto done;
            case 1:
                ++q;
                bFirst = false;
                break;
            case 3:
                ++q;
                if (!bFirst)
                    q = pPrev;
                goto done;
            }
        }
    done:
        nSize += p - q;
        p = q;
        unsigned long long nLength = q - pStart;
        if (nBudget < nLength)
            break;
        nBudget -= nLength;
        ++nCount;
    }
    return nCount;
}
