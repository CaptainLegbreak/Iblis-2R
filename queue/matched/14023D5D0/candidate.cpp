extern "C" unsigned int __cdecl _rotl(unsigned int nValue, int nShift);
#pragma intrinsic(_rotl)

// 0x000000014023D5D0
void sub_000000014023D5D0(unsigned int* pValue)
{
    *pValue = _rotl(*pValue - 0xB46ADAF, 2);
}
