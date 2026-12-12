extern "C" unsigned __int64 __cdecl _rotl64(unsigned __int64 nValue, int nShift);

// 0x0000000140087560
void sub_0000000140087560(unsigned __int64* pValue)
{
    *pValue = _rotl64(*pValue, 0x1E) + 0x1BE76D1D0B46ADAF;
}
