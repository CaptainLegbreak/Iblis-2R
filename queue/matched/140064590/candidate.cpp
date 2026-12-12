extern "C" unsigned __int64 __cdecl _rotl64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotl64)

// 0x0000000140064590
void sub_0000000140064590(unsigned __int64* pValue)
{
    *pValue = _rotl64(_rotl64(*pValue, 14), 29);
}
