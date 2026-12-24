// 0x0000000141511A1C
double sub_0000000141511A1C(unsigned long long nBits)
{
    nBits |= 0x8000000000000ULL;
    return *(double*)&nBits;
}
