extern "C" unsigned char _rotl8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8)

// 0x0000000140078490
void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}
