extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x0000000140064680
void sub_0000000140064680(unsigned char* pByte)
{
    *pByte = (unsigned char)((unsigned char)(_rotr8(*pByte, 2) - 0x2D) ^ 0x21);
}
