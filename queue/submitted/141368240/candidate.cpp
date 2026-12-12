extern "C" unsigned __int64 _rotl64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotl64)

// 0x0000000141368240
void sub_0000000141368240(unsigned __int64* pValue)
{
    *pValue = _rotl64(((*pValue ^ 0xACEC230B0160E0EFull) - 0x7379C0B2B730E995ull) ^ 0x966FA36A547372A1ull, 26);
}
