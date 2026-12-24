// A four-digit packed BCD value.
struct Bcd_1414B0B60
{
    unsigned short nOnes : 4;
    unsigned short nTens : 4;
    unsigned short nHundreds : 4;
    unsigned short nThousands : 4;
};

// Converts a four-digit packed BCD value to binary, reading any digit above 9 as 9.
// 0x00000001414B0B60
unsigned int sub_00000001414B0B60(unsigned short nValue)
{
    Bcd_1414B0B60 tBcd = *reinterpret_cast<Bcd_1414B0B60*>(&nValue);
    unsigned int nOnes = tBcd.nOnes > 9 ? 9 : tBcd.nOnes;
    unsigned int nTens = tBcd.nTens > 9 ? 9 : tBcd.nTens;
    unsigned int nHundreds = tBcd.nHundreds > 9 ? 9 : tBcd.nHundreds;
    unsigned int nThousands = tBcd.nThousands > 9 ? 9 : tBcd.nThousands;
    return ((nThousands * 10 + nHundreds) * 10 + nTens) * 10 + nOnes;
}
