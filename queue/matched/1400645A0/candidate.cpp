extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotr64)

// Decodes a scrambled 64-bit value in place.
// 0x00000001400645A0
void sub_00000001400645A0(unsigned __int64* pValue)
{
    *pValue = (_rotr64(_rotr64(*pValue, 0x16), 0xC) - 0x2324AB3606712C9Aull) ^ 0x274309459805EAC7ull;
}
