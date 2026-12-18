// Splits a byte into its low and high nibbles (ItemMode.cpp).

struct sub_000000014046DC70_Nibbles
{
    unsigned short nLow;                             // +0x00
    unsigned short nHigh;                            // +0x02
};

// 0x000000014046DC70
sub_000000014046DC70_Nibbles sub_000000014046DC70(unsigned char nValue)
{
    sub_000000014046DC70_Nibbles tNibbles;
    tNibbles.nLow = nValue & 0xF;
    tNibbles.nHigh = nValue >> 4;
    return tNibbles;
}
