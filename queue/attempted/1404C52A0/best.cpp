// One step of the UTF-8 decoder: 0 = a code point is complete, 1 = more bytes follow, 3 = invalid byte, anything else
// = decode this byte again.
int sub_0000000140BC9980(unsigned char nByte, unsigned int* pCodePoint, unsigned int* pState);   // 0x0000000140BC9980

struct StringView_1404C52A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The byte offset reached after stepping over nCount UTF-8 code points of the view (or its end). An invalid byte
// ends a code point; an invalid byte after the first one of a sequence is left for the next step.
// 0x00000001404C52A0
unsigned long long sub_00000001404C52A0(const StringView_1404C52A0* pView, unsigned long long nCount)
{
    unsigned long long nLeft = pView->nSize;
    const char* pStart = pView->pData;
    const char* p = pStart;
    while (nLeft)
    {
        if (!nCount)
            break;
        const char* pEnd = p + nLeft;
        unsigned int nState = 0;
        const char* q = p;
        bool bFirst = true;
        while (q != pEnd)
        {
            const char* pByte = q;
            unsigned int nCodePoint;
            int nResult = sub_0000000140BC9980((unsigned char)*q, &nCodePoint, &nState);
            switch (nResult)
            {
            case 0:
                ++q;
                goto stepped;
            case 1:
                ++q;
                bFirst = false;
                break;
            case 3:
                ++q;
                q = !bFirst ? pByte : q;
                goto stepped;
            }
        }
    stepped:
        nLeft += p - q;
        p = q;
        --nCount;
    }
    return p - pStart;
}
