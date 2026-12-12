extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x0000000140064690
void sub_0000000140064690(unsigned char* pByte)
{
    *pByte = _rotr8((unsigned char)((unsigned char)((unsigned char)(*pByte + 0x1B) ^ 0x73) - 0x3A), 3);
}
