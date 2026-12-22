// One step of the UTF-8 decoder: 0 = a code point is complete, 1 = more bytes follow, 3 = invalid byte, anything else
// = decode this byte again.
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
        int nState = 0;
        const char* q = p;
        bool bFirst = true;
        const char* const& pLast = pEnd;
        if (q != pEnd) do
        {
            const char* pByte = q;
            unsigned int nCodePoint;
            switch (sub_0000000140BC9980((unsigned char)*q, &nCodePoint, &nState))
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
        } while (q != pLast);
    stepped:
        nLeft += p - q;
        p = q;
        --nCount;
    }
    return p - pStart;
}
