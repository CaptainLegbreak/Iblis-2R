// A UTF-8 decoder's state between bytes.
struct Utf8State_140BC9980
{
    unsigned int nValue : 24;
    unsigned int nUnused : 2;
    unsigned int nIndex : 2;                // continuation bytes read, from 1 once the lead byte is in
    unsigned int nLeft : 2;                 // continuation bytes to come

    int Fail()
    {
        nIndex = 0;
        nLeft = 0;
        return 3;
    }
};

// Takes one byte: 0 when a character is complete (stored in *pCodePoint), 1 when more bytes are needed, 3 for a
// byte or a character that isn't valid.
// 0x0000000140BC9980
static __declspec(noinline) int sub_0000000140BC9980(unsigned char nByte, unsigned int* pCodePoint, int* pState)
{
    Utf8State_140BC9980& tState = *(Utf8State_140BC9980*)pState;
    switch (tState.nIndex)
    {
    case 0:
        if ((nByte & 0x80) == 0)
        {
            tState.nValue = nByte;
            tState.nLeft = 0;
        }
        else if ((nByte & 0xE0) == 0xC0)
        {
            if (nByte < 0xC2)
                return 3;
            tState.nValue = nByte & 0x1F;
            tState.nLeft = 1;
        }
        else if ((nByte & 0xF0) == 0xE0)
        {
            tState.nValue = nByte & 0x0F;
            tState.nLeft = 2;
        }
        else if ((nByte & 0xF8) == 0xF0)
        {
            if (nByte >= 0xF5)
                return 3;
            tState.nValue = nByte & 0x07;
            tState.nLeft = 3;
        }
        else
        {
            return 3;
        }
        if (!tState.nLeft)
        {
            *pCodePoint = tState.nValue;
            return 0;
        }
        tState.nIndex = 1;
        return 1;
    case 1:
        switch (tState.nLeft)
        {
        case 1:
            if (tState.nValue < 2)
            {
            Bad:
                return tState.Fail();
            }
            break;
        case 2:
            if (tState.nValue == 0 && nByte < 0xA0)
                goto Bad;
            if (tState.nValue == 0xD)
            {
                if (nByte < 0xA0)
                    break;
                goto Bad;
            }
            break;
        case 3:
            if (tState.nValue == 0 && nByte < 0x90)
                goto Bad;
            if (tState.nValue == 4 && nByte >= 0x90)
                goto Bad;
            break;
        }
        break;
    }
    if (tState.nLeft)
    {
        if ((nByte & 0xC0) != 0x80)
        {
            return tState.Fail();
        }
        tState.nValue = tState.nValue << 6 | nByte & 0x3F;
        ++tState.nIndex;
        --tState.nLeft;
        if (tState.nLeft)
            return 1;
    }
    tState.nIndex = 0;
    const unsigned int nChar = tState.nValue;
    if (nChar < 0x110000 && ((nChar & 0xFFFE) == 0xFFFE || nChar >= 0xFDD0 && nChar <= 0xFDEF))
        return 3;
    *pCodePoint = nChar;
    return 0;
}

struct View_1404C5370
{
    const unsigned char* pData;             // 0x00
    unsigned long long nSize;               // 0x08
};

// Counts the characters of the text that fit in the byte budget.
// 0x00000001404C5370
unsigned long long sub_00000001404C5370(const View_1404C5370* pText, unsigned long long nBudget)
{
    unsigned long long nLeft = pText->nSize;
    unsigned long long nCount = 0;
    const unsigned char* p = pText->pData;
    const unsigned char* pStart;
    while (nLeft)
    {
        const unsigned char* pEnd = p + nLeft;
        int nState = 0;
        const unsigned char* pBegin = p;
        const unsigned char* pCur = p;
        int bFirst = true;
        while (pCur != pEnd)
        {
            pStart = pCur;
            unsigned int nCodePoint;
            switch (sub_0000000140BC9980(*pCur, &nCodePoint, &nState))
            {
            case 0:
                ++pCur;
                goto Done;
            case 1:
                ++pCur;
                bFirst = false;
                break;
            case 3:
                ++pCur;
                pCur = !bFirst ? pStart : pCur;
                goto Done;
            }
        }
    Done:
        nLeft += p - pCur;
        p = pCur;
        const unsigned long long nLength = pCur - pBegin;
        if (nBudget < nLength)
            break;
        nBudget -= nLength;
        ++nCount;
    }
    return nCount;
}
