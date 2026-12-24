extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x00000001400646C0
void sub_00000001400646C0(unsigned char* pByte)
{
    *pByte = _rotr8((unsigned char)((unsigned char)(*pByte + 0x52) ^ 0x5A), 3);
}
