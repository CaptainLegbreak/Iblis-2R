// Checks that a NUL-terminated string is well-formed UTF-8: each sequence's lead byte must fall in one of the nine
// rule ranges, and every following byte of the sequence in that rule's range for its position.
struct ByteRange_1410A3E20
{
    unsigned char nLow;
    unsigned char nHigh;

    bool Contains(unsigned char nByte) const
    {
        return nByte >= nLow && nByte <= nHigh;
    }
};

struct Utf8Rule_1410A3E20
{
    unsigned int nLength;               // 0x00
    ByteRange_1410A3E20 aRanges[4];     // 0x04
};

extern Utf8Rule_1410A3E20 g_0000000141C38140[9];   // 0x0000000141C38140

// 0x00000001410A3E20
bool sub_00000001410A3E20(const unsigned char* pText)
{
    while (*pText)
    {
        unsigned long long i;
        for (i = 0; i < 9; ++i)
        {
            if (g_0000000141C38140[i].aRanges[0].Contains(*pText))
            {
                for (unsigned long long j = 1; j < g_0000000141C38140[i].nLength; ++j)
                {
                    if (!g_0000000141C38140[i].aRanges[j].Contains(pText[j]))
                        return false;
                }
                pText += g_0000000141C38140[i].nLength;
                break;
            }
        }
        if (i == 9)
            return false;
    }
    return true;
}
