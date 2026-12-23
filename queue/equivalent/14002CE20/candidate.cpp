extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotr64)
void sub_0000000140087580(unsigned __int64* pValue);   // 0x0000000140087580
extern unsigned long long g_0000000141E11670;   // 0x0000000141E11670

// 0x000000014002CE20
void sub_000000014002CE20()
{
    unsigned long long nSeed = 0x44E576494E671141ull;
    sub_0000000140087580(&nSeed);
    g_0000000141E11670 = _rotr64(nSeed, 0x13) ^ 0x75CF3F6D06D53A61ull;
}
