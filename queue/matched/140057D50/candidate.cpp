// Dynamic initializer of the UTF-8 sequence table: nine entries of a byte count and up to four allowed byte ranges
// (lowest, highest). Ranges a row does not use are default-constructed; the first entry's count and range are
// constant-initialized.
struct sub_00000001404B3650_Flags
{
    bool bFirst;
    bool bSecond;
};
sub_00000001404B3650_Flags* sub_00000001404B3650(sub_00000001404B3650_Flags* pFlags);   // 0x00000001404B3650

struct ByteRange_1410A3E20
{
    unsigned char nLow;
    unsigned char nHigh;
};

struct Utf8Rule_1410A3E20
{
    unsigned int nLength;                   // 0x00
    ByteRange_1410A3E20 aRanges[4];         // 0x04
};
extern Utf8Rule_1410A3E20 g_0000000141C38140[9];   // 0x0000000141C38140

inline void SetRange_140057D50(ByteRange_1410A3E20& tRange, unsigned char nLow, unsigned char nHigh)
{
    tRange.nLow = nLow;
    tRange.nHigh = nHigh;
}

inline void Construct_140057D50(Utf8Rule_1410A3E20& tSequence, int nFirst)
{
    ByteRange_1410A3E20* pRange = &tSequence.aRanges[nFirst];
    for (unsigned long long n = 4 - nFirst; n; --n, ++pRange)
        sub_00000001404B3650((sub_00000001404B3650_Flags*)pRange);
}

// 0x0000000140057D50
void sub_0000000140057D50()
{
    Utf8Rule_1410A3E20* t = g_0000000141C38140;
    Construct_140057D50(t[0], 1);
    t[1].nLength = 2;
    SetRange_140057D50(t[1].aRanges[0], 0xC2, 0xDF);
    SetRange_140057D50(t[1].aRanges[1], 0x80, 0xBF);
    Construct_140057D50(t[1], 2);
    t[2].nLength = 3;
    SetRange_140057D50(t[2].aRanges[0], 0xE0, 0xE0);
    SetRange_140057D50(t[2].aRanges[1], 0xA0, 0xBF);
    SetRange_140057D50(t[2].aRanges[2], 0x80, 0xBF);
    Construct_140057D50(t[2], 3);
    t[3].nLength = 3;
    SetRange_140057D50(t[3].aRanges[0], 0xE1, 0xEC);
    SetRange_140057D50(t[3].aRanges[1], 0x80, 0xBF);
    SetRange_140057D50(t[3].aRanges[2], 0x80, 0xBF);
    Construct_140057D50(t[3], 3);
    t[4].nLength = 3;
    SetRange_140057D50(t[4].aRanges[0], 0xED, 0xED);
    SetRange_140057D50(t[4].aRanges[1], 0x80, 0x9F);
    SetRange_140057D50(t[4].aRanges[2], 0x80, 0xBF);
    Construct_140057D50(t[4], 3);
    t[5].nLength = 3;
    SetRange_140057D50(t[5].aRanges[0], 0xEE, 0xEF);
    SetRange_140057D50(t[5].aRanges[1], 0x80, 0xBF);
    SetRange_140057D50(t[5].aRanges[2], 0x80, 0xBF);
    Construct_140057D50(t[5], 3);
    t[6].nLength = 4;
    SetRange_140057D50(t[6].aRanges[0], 0xF0, 0xF0);
    SetRange_140057D50(t[6].aRanges[1], 0x90, 0xBF);
    SetRange_140057D50(t[6].aRanges[2], 0x80, 0xBF);
    SetRange_140057D50(t[6].aRanges[3], 0x80, 0xBF);
    t[7].nLength = 4;
    SetRange_140057D50(t[7].aRanges[0], 0xF1, 0xF3);
    SetRange_140057D50(t[7].aRanges[1], 0x80, 0xBF);
    SetRange_140057D50(t[7].aRanges[2], 0x80, 0xBF);
    SetRange_140057D50(t[7].aRanges[3], 0x80, 0xBF);
    t[8].nLength = 4;
    SetRange_140057D50(t[8].aRanges[0], 0xF4, 0xF4);
    SetRange_140057D50(t[8].aRanges[1], 0x80, 0x8F);
    SetRange_140057D50(t[8].aRanges[2], 0x80, 0xBF);
    SetRange_140057D50(t[8].aRanges[3], 0x80, 0xBF);
}
