// 0x0000000140667790  width of a UTF-8 string, glyph by glyph, up to nMax characters; newlines take no width,
// and in mode 1 a markup tag (sub_140666FF0) is skipped whole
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
__declspec(noalias) bool sub_0000000140666FF0(const char* p);   // 0x0000000140666FF0

struct Glyph_140667790
{
    char _unk0x00[3];
    unsigned char nWidth;   // 0x03
};
typedef Glyph_140667790* (*GlyphGetter_140667790)(unsigned int nCodePoint);
extern GlyphGetter_140667790 g_0000000141E07F00;   // 0x0000000141E07F00
extern const unsigned long long g_000000014162B008;   // 0x000000014162B008

// The next UTF-8 character; a byte that can't be part of one reads as U+FFFD.
inline unsigned int NextChar_140667790(const char*& p)
{
    int nState = 0;
    unsigned int nChar;
    bool bFirst = true;
    for (;;)
    {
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
            p = bFirst ? p + 1 : p;
            return 0xFFFD;
        }
    }
}

// Counts characters and tags against nMax. The tag length is read again after each glyph, as the original does.
// 0x0000000140667790
unsigned long long sub_0000000140667790(const char* psz, unsigned long long nMax, int nMode)
{
    unsigned long long nWidth = 0;
    unsigned long long nCount = 0;
    const char* p = psz;
    if (*p)
    {
        unsigned long long nTag = g_000000014162B008;
        for (char c = *p; c; c = *p)
        {
            if (nCount >= nMax)
                break;
            if (c != '\n')
            {
                if (nMode == 1 && nCount + nTag < nMax && sub_0000000140666FF0(p))
                {
                    p += nTag;
                    nCount += nTag;
                    continue;
                }
                nWidth += g_0000000141E07F00(NextChar_140667790(p))->nWidth;
                nTag = g_000000014162B008;
            }
            else
            {
                ++p;
            }
            ++nCount;
        }
    }
    return nWidth;
}
