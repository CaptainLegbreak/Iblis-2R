// Returns a small value read from a code point's property word, or -1 for a value past the last code point.
int sub_0000000141434710(int nValue, int nIndex);   // 0x0000000141434710
extern const unsigned short g_0000000141704320[];   // 0x0000000141704320

// 0x0000000140AE2660
int sub_0000000140AE2660(void* pUnused, unsigned int nCodePoint)
{
    if (nCodePoint > 0x10FFFF)
        return -1;
    unsigned int nProps = (unsigned int)sub_0000000141434710((int)nCodePoint, 0) & 0xC000FF;
    if (nProps < 0x400000)
        return nProps;
    if (nProps < 0x800000)
        return 0;
    if (nProps < 0xC00000)
        return 1;
    return g_0000000141704320[nProps & 0xFF];
}
