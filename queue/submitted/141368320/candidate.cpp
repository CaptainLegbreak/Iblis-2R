extern "C" unsigned __int64 _rotr64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotr64)

// 0x0000000141368320
void sub_0000000141368320(unsigned __int64* pValue)
{
    *pValue = ((_rotr64(*pValue, 26) ^ 0x966FA36A547372A1ull) + 0x7379C0B2B730E995ull) ^ 0xACEC230B0160E0EFull;
}
