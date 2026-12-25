#include <string.h>
// A UTF-8 decoder's state between bytes.
struct Utf8State_140B4F5E0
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
// 0x0000000140B4F5E0
static __declspec(noinline) int sub_0000000140B4F5E0(unsigned char nByte, unsigned int* pCodePoint, int* pState)
{
    Utf8State_140B4F5E0& tState = *(Utf8State_140B4F5E0*)pState;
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

// Reads the characters of a UTF-8 text one by one; U+FFFD for a byte that can't be part of one, or at the end.
struct Utf8Iterator_1401F20C0
{
    const char* p;
    const char* pEnd;

    unsigned int Next()
    {
        unsigned int nChar;
        int nState = 0;
        bool bFirst = true;
        while (p != pEnd)
        {
            const Utf8Iterator_1401F20C0 tAt = *this;
            switch (sub_0000000140B4F5E0((unsigned char)*p, &nChar, &nState))
            {
            case 0:
                ++p;
                return nChar;
            case 1:
                ++p;
                bFirst = false;
                break;
            case 3:
                p = bFirst ? tAt.p + 1 : tAt.p;
                return 0xFFFD;
            }
        }
        return 0xFFFD;
    }
};

inline unsigned int TakeChar_1401F20C0(const char*& pText, unsigned long long& nLength)
{
    Utf8Iterator_1401F20C0 it = { pText, pText + nLength };
    const unsigned int nChar = it.Next();
    nLength -= it.p - pText;
    pText = it.p;
    return nChar;
}

struct StringView_1401F20C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1401F20C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};
struct Strings_1401F20C0
{
    const String_1401F20C0* pData;          // 0x00
    unsigned long long nSize;               // 0x08
};
struct Grow_00000001401F2980
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;
};
void sub_00000001401F2980(Grow_00000001401F2980* pThis, unsigned long long nCount);   // 0x00000001401F2980

static __forceinline unsigned int ToUpper(unsigned int n) { return n - 'a' <= 'z' - 'a' ? n - 0x20 : n; }

static __forceinline bool SamePrefix(const String_1401F20C0& tText, const StringView_1401F20C0& tPrefix)
{
    if (!tText.nSize)
        return false;
    unsigned long long nText = tText.nSize; unsigned long long nPrefix = tPrefix.nSize; const char* pText = tText.pData; const char* pPrefix = tPrefix.pData; 
    while (nText && nPrefix) { const unsigned int nA = TakeChar_1401F20C0(pText, nText); const unsigned int nB = TakeChar_1401F20C0(pPrefix, nPrefix); if (ToUpper(nA) != ToUpper(nB)) return false; } return true;
}

// Collects the indices of the strings that begin with the text, whatever the case of its letters.
// 0x00000001401F20C0
void sub_00000001401F20C0(const StringView_1401F20C0* pPrefix, const Strings_1401F20C0* pStrings, Grow_00000001401F2980* pFound)
{
    for (unsigned long long i = 0; i < pStrings->nSize; ++i)
    {
        if (SamePrefix(pStrings->pData[i], *pPrefix))
        {
            if (pFound->nSize == pFound->nCapacity)
                sub_00000001401F2980(pFound, pFound->nCapacity + 1);
            pFound->pData[pFound->nSize] = i;
            ++pFound->nSize;
        }
    }
}
