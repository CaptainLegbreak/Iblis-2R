extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x00000001400645D0
void sub_00000001400645D0(unsigned char* pByte)
{
    *pByte = _rotl8((unsigned char)((unsigned char)(*pByte ^ 0x21) + 0x2D), 2);
}
