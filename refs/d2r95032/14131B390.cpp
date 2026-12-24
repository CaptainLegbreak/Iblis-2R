extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotr64)

// 0x000000014131B390
void sub_000000014131B390(unsigned __int64* pValue)
{
    *pValue = _rotr64(_rotr64(*pValue + 0x2C4BD9EBAAA31D23ull, 24) + 0x4E699F98DD613B28ull, 26);
}
