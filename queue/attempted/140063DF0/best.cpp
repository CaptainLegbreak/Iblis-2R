extern "C" unsigned long long __cdecl _rotl64(unsigned long long nValue, int nShift);
#pragma intrinsic(_rotl64)

void sub_00000001400645A0(unsigned long long* pState, const void* pData, unsigned long long nSize);   // 0x00000001400645A0

// Hashes the data from a fixed seed, then finalizes the state.
// 0x0000000140063DF0
unsigned long long* sub_0000000140063DF0(unsigned long long* pOut, const void* pData, unsigned long long nSize)
{
    unsigned long long nState = 0x8B8809E175561670ull;
    sub_00000001400645A0(&nState, pData, nSize);
    *pOut = _rotl64((_rotl64(nState, 19) - 0x6806454B9344F30Aull) ^ 0x929256FE3C20777Aull, 10) - 0x43D9FFF3123C45C7ull;
    return pOut;
}
