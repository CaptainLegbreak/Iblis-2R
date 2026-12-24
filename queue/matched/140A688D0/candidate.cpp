// Returns a small value read from a code point's property word, or -1 for a value past the last code point.
int sub_00000001413A58E0(int nValue, int nIndex);   // 0x00000001413A58E0
extern const unsigned short g_000000014161E6E0[];   // 0x000000014161E6E0

// 0x0000000140A688D0
int sub_0000000140A688D0(void* pUnused, unsigned int nCodePoint)
{
    if (nCodePoint > 0x10FFFF)
        return -1;
    unsigned int nProps = (unsigned int)sub_00000001413A58E0((int)nCodePoint, 0) & 0xC000FF;
    if (nProps < 0x400000)
        return nProps;
    if (nProps < 0x800000)
        return 0;
    if (nProps < 0xC00000)
        return 1;
    return g_000000014161E6E0[nProps & 0xFF];
}
