extern "C" unsigned char _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotr8)

// 0x0000000140078480
void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}
