extern "C" unsigned long long __cdecl _rotl64(unsigned long long nValue, int nShift);
extern "C" unsigned long long __cdecl _rotr64(unsigned long long nValue, int nShift);
#pragma intrinsic(_rotl64, _rotr64)

extern unsigned long long g_0000000141E11468;   // 0x0000000141E11468
void sub_0000000140087540(unsigned long long* pValue);   // 0x0000000140087540

// Stands for the compiler's dynamic initializer (??__E) of g_0000000141E11468.
// 0x000000014002CE60
void sub_000000014002CE60()
{
    unsigned long long nValue = 0x4CBC0857ADCDF27CULL;
    sub_0000000140087540(&nValue);
    g_0000000141E11468 = _rotl64(_rotr64(nValue ^ 0xA1C23A29775EB02BULL, 12), 7);
}
