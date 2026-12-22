// 0x00000001406D73C0  width of a UTF-8 string, glyph by glyph, up to nMax characters; newlines take no width,
// and in mode 1 a markup tag (sub_1406D6C20) is skipped whole
__declspec(noalias) int sub_0000000140BC9980(unsigned char nByte, unsigned int* pCodePoint, int* pState);   // 0x0000000140BC9980
__declspec(noalias) bool sub_00000001406D6C20(const char* p);   // 0x00000001406D6C20

struct Glyph_1406D73C0
{
    char _unk0x00[3];
    unsigned char nWidth;   // 0x03
};
typedef Glyph_1406D73C0* (*GlyphGetter_1406D73C0)(unsigned int nCodePoint);
extern GlyphGetter_1406D73C0 g_0000000141EF7168;   // 0x0000000141EF7168
extern const unsigned long long g_0000000141716D48;   // 0x0000000141716D48

// 0x00000001406D73C0
unsigned long long sub_00000001406D73C0(const char* psz, unsigned long long nMax, int nMode)
{
    unsigned long long nWidth = 0;
    unsigned long long nCount = 0;
    const char* p = psz;
    for (char c = *p; c; c = *p)
    {
        unsigned long long nTag = g_0000000141716D48;
        if (nCount >= nMax)
            break;
        if (c == '\n')
        {
            ++p;
        }
        else
        {
            if (nMode == 1 && nCount + nTag < nMax && sub_00000001406D6C20(p))
            {
                p += nTag;
                nCount += nTag;
                continue;
            }
            int nState = 0;
            bool bFirst = true;
            unsigned int nCodePoint;
            unsigned int nChar;
            bool bDone = false;
            while (!bDone)
            {
                switch (sub_0000000140BC9980((unsigned char)*p, &nCodePoint, &nState))
                {
                case 0:
                    nChar = nCodePoint;
                    ++p;
                    bDone = true;
                    break;
                case 1:
                    ++p;
                    bFirst = false;
                    break;
                case 3:
                    p = bFirst ? p + 1 : p;
                    nChar = 0xFFFD;
                    bDone = true;
                    break;
                }
            }
            nWidth += g_0000000141EF7168(nChar)->nWidth;
        }
        ++nCount;
    }
    return nWidth;
}
