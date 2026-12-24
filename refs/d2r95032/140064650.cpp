
// Scrambles a 64-bit value in place.
// 0x0000000140064650
#include <intrin.h>

void sub_0000000140064650(unsigned __int64* pValue)
{
    *pValue = _rotl64(_rotl64((*pValue ^ 0x274309459805EAC7ull) + 0x2324AB3606712C9Aull, 0xC), 0x16);
}
