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

struct Text_1404C5190
{
    const unsigned char* pData;             // 0x00
    unsigned long long nSize;               // 0x08
};

// The decoder's state and the character it last produced; the rest isn't used here.
struct Decoder_1404C5190
{
    int nState;                             // 0x00
    unsigned int nCodePoint;                // 0x04
    void* pUnused;                          // 0x08
};

// How many characters may be taken, if there is a limit.
struct Limit_1404C5190
{
    unsigned long long nValue;              // 0x00
    bool bHas;                              // 0x08
};

// Counts the bytes that the text's first characters take, up to the limit, feeding the decoder a byte at a time: 0 ends a
// character, 1 asks for more, 3 ends it without using the byte (unless it was the first one). The limit is used up.
// 0x00000001404C5190
unsigned long long sub_00000001404C5190(const Text_1404C5190* pText, Limit_1404C5190* pLimit)
{
    unsigned long long nLeft = pText->nSize;
    const unsigned char* p = pText->pData;
    unsigned long long nBytes = 0;
    while (nLeft)
    {
        if (pLimit->bHas && pLimit->nValue <= 0)
            break;
        const unsigned char* pEnd = p + nLeft;
        Decoder_1404C5190 tDecoder;
        tDecoder.nState = 0;
        unsigned long long nBefore = nLeft;
        const unsigned char* pCur = p;
        bool bFirst = true;
        while (pCur != pEnd)
        {
            const unsigned char* pStart = pCur;
            switch (sub_0000000140BC9980(*pCur, &tDecoder.nCodePoint, &tDecoder.nState))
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
        nLeft -= pCur - p;
        p = pCur;
        nBytes += nBefore - nLeft;
        if (pLimit->bHas)
            --pLimit->nValue;
    }
    pLimit->bHas = false;
    return nBytes;
}
