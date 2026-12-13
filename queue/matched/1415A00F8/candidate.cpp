// 0x00000001415A00F8
float sub_00000001415A00F8(unsigned int nBits)
{
    union
    {
        unsigned int nBits;
        float fValue;
    } value;
    value.nBits = nBits | 0x400000;
    return value.fValue;
}
