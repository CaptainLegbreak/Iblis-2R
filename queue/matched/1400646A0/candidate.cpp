extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x00000001400646A0
void sub_00000001400646A0(unsigned char* pByte)
{
    *pByte = (unsigned char)((unsigned char)((unsigned char)(_rotl8(*pByte, 3) + 0x3A) ^ 0x73) - 0x1B);
}
