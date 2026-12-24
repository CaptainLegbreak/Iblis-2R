extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// 0x0000000141368300
void sub_0000000141368300(unsigned char* pByte)
{
    *pByte = _rotl8(_rotl8((unsigned char)(*pByte + 0x61), 1), 4);
}
