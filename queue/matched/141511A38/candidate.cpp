// 0x0000000141511A38
float sub_0000000141511A38(unsigned int nBits)
{
    union
    {
        unsigned int nBits;
        float fValue;
    } value;
    value.nBits = nBits | 0x400000;
    return value.fValue;
}
