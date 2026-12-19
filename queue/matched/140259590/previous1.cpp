extern "C" unsigned int __cdecl _rotl(unsigned int nValue, int nShift);
#pragma intrinsic(_rotl)

// 0x0000000140259590
void sub_0000000140259590(unsigned int* pValue)
{
    unsigned int n = *pValue;
    n = _rotl(n, 7);
    n = _rotl(n, 13);
    n -= 0x6695DC21;
    n = _rotl(n, 5);
    n = _rotl(n, 8);
    *pValue = n;
}
