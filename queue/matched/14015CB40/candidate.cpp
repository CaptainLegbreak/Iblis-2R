#include <string.h>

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

// Decodes the UTF-8 character at the iterator and moves it on; U+FFFD for a byte that can't be part of one, or at the end.
inline unsigned int NextChar_14015CB40(const char*& p, const char* pEnd)
{
    unsigned int nChar;
    int nState = 0;
    bool bFirst = true;
    while (p != pEnd)
    {
        const char* const pByte = p;
        switch (sub_0000000140BC9980((unsigned char)*pByte, &nChar, &nState))
        {
        case 0:
            ++p;
            return nChar;
        case 1:
            ++p;
            bFirst = false;
            break;
        case 3:
            p = bFirst ? pByte + 1 : pByte;
            return 0xFFFD;
        }
    }
    return 0xFFFD;
}

inline unsigned int TakeChar_14015CB40(const char*& pText, unsigned long long& nLength)
{
    const char* p = pText;
    const unsigned int nChar = NextChar_14015CB40(p, pText + nLength);
    nLength -= p - pText;
    pText = p;
    return nChar;
}

// True when the UTF-8 text decodes cleanly and every code point fits in Latin-1 (0xFF or below).
// 0x000000014015CB40
bool sub_000000014015CB40(const char* szText)
{
    unsigned long long nLength = strlen(szText);
    while (nLength)
    {
        if (TakeChar_14015CB40(szText, nLength) > 0xFF)
            return false;
    }
    return true;
}
