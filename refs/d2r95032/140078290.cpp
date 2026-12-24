#include <intrin.h>

#pragma intrinsic(_rotl, _rotr)

// 0x0000000140078290
void sub_0000000140078290(unsigned int* pValue)
{
    *pValue = _rotl(*pValue + 0x7E97BB0, 11) ^ 0x2A72EAC1;
}
