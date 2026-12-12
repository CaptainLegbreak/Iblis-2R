// 0x00000001415A00DC
double sub_00000001415A00DC(unsigned long long nBits)
{
    nBits |= 0x8000000000000ULL;
    return *(double*)&nBits;
}
