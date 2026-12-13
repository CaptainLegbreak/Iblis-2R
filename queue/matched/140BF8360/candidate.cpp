// 0x0000000140BF8360
// Returns the index of the highest set bit of nValue, or -1 when nValue is 0.

// 0x0000000140BF8360
int sub_0000000140BF8360(unsigned int nValue)
{
    if (nValue == 0)
        return -1;

    int nBit = 0;
    if (nValue >= 0x10000)
    {
        nValue >>= 16;
        nBit = 16;
    }
    if (nValue >= 0x100)
    {
        nBit += 8;
        nValue >>= 8;
    }
    if (nValue >= 0x10)
    {
        nValue >>= 4;
        nBit += 4;
    }
    if (nValue >= 4)
    {
        nValue >>= 2;
        nBit += 2;
    }
    if (nValue >= 2)
        nBit += 1;
    return nBit;
}
