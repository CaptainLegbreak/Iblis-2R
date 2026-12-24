#include <intrin.h>

namespace
{
// The verified unscrambler, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140064590
__declspec(noinline) void sub_0000000140064590(unsigned __int64* pValue)
{
    *pValue = _rotl64(_rotl64(*pValue, 14), 29);
}
}

// Unscrambles a fixed constant in two stages and stores the result.
// 0x0000000140063E50
unsigned __int64* sub_0000000140063E50(unsigned __int64* pOut)
{
    unsigned __int64 nValue = 0xEE;
    sub_0000000140064590(&nValue);
    *pOut = _rotr64((_rotr64(nValue ^ 0xF3A036E3F1D846B2ull, 1) - 0x2DBBBD872AB2BCECull) ^ 0x092A056720B323C1ull, 27);
    return pOut;
}
