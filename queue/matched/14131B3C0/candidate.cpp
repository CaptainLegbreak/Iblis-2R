extern "C" unsigned __int64 __cdecl _rotl64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotl64)

// 0x000000014131B3C0
void sub_000000014131B3C0(unsigned __int64* pValue)
{
    *pValue = _rotl64(_rotl64(*pValue, 26) - 0x4E699F98DD613B28ull, 24) - 0x2C4BD9EBAAA31D23ull;
}
