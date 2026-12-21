#include <intrin.h>

namespace
{
// The verified unscrambler, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400645A0
__declspec(noinline) void sub_00000001400645A0(unsigned __int64* pValue)
{
    *pValue = (_rotr64(_rotr64(*pValue, 0x16), 0xC) - 0x2324AB3606712C9Aull) ^ 0x274309459805EAC7ull;
}
}

// Unscrambles a fixed constant in two stages and stores the result.
// 0x0000000140063DF0
unsigned __int64* sub_0000000140063DF0(unsigned __int64* pOut)
{
    unsigned __int64 nValue = 0x8B8809E175561670ull;
    sub_00000001400645A0(&nValue);
    *pOut = _rotl64((_rotl64(nValue, 19) - 0x6806454B9344F30Aull) ^ 0x929256FE3C20777Aull, 10) - 0x43D9FFF3123C45C7ull;
    return pOut;
}
