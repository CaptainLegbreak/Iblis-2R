extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x0000000141368310
void sub_0000000141368310(unsigned char* pByte)
{
    *pByte = (unsigned char)(_rotr8(_rotl8(*pByte, 4), 1) - 0x61);
}
