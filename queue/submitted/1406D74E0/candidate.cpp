#include "D2Assert.h"
struct Glyph_1406D73C0
{
    char unk0x00[3];
    unsigned char nWidth;                   // 0x03
};
typedef Glyph_1406D73C0* (*GlyphGetter_1406D73C0)(unsigned int nChar);
extern GlyphGetter_1406D73C0 g_0000000141EF7168;   // 0x0000000141EF7168
extern const unsigned long long g_0000000141716D48;   // 0x0000000141716D48
bool sub_00000001406D6C20(const char* p);   // 0x00000001406D6C20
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

// The next UTF-8 character; a byte that can't be part of one reads as U+FFFD.
inline unsigned int NextChar_1406D74E0(const char*& p)
{
    int nState = 0;
    unsigned int nChar;
    bool bFirst = true;
    for (;;)
    {
        switch (sub_0000000140BC9980((unsigned char)*p, &nChar, &nState))
        {
        case 0:
            ++p;
            return nChar;
        case 1:
            ++p;
            bFirst = false;
            break;
        case 3:
            p = bFirst ? p + 1 : p;
            return 0xFFFD;
        }
    }
}

inline int Max_1406D74E0(int a, int b)
{
    return a > b ? a : b;
}
inline const int& MaxR_1406D74E0(const int& a, const int& b)
{
    return a > b ? a : b;
}

// The width of the text's widest line, without its color tags.
// 0x00000001406D74E0
int sub_00000001406D74E0(const char* pText)
{
    D2_ASSERT(pText);
    int nWidestLocal = 0;
    int& nWidest = nWidestLocal;
    int nWidth = 0;
    while (*pText)
    {
        if (*pText == '\n')
        {
            nWidest = nWidth > nWidest ? nWidth : nWidest;
            ++pText;
            nWidth = 0;
        }
        else if (sub_00000001406D6C20(pText))
            pText += g_0000000141716D48;
        else
            nWidth += g_0000000141EF7168(NextChar_1406D74E0(pText))->nWidth;
    }
    return nWidest > nWidth ? nWidest : nWidth;
}
