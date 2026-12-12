extern "C" unsigned int __cdecl _rotl(unsigned int, int);
extern "C" unsigned int __cdecl _rotr(unsigned int, int);
#pragma intrinsic(_rotl, _rotr)

// 0x0000000140078460
void sub_0000000140078460(unsigned int* pValue)
{
    *pValue = _rotr(*pValue ^ 0x2A72EAC1, 11) - 0x7E97BB0;
}
