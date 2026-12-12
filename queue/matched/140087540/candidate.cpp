extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);

// 0x0000000140087540
void sub_0000000140087540(unsigned __int64* pValue)
{
    *pValue = _rotr64(*pValue - 0x1BE76D1D0B46ADAF, 0x1E);
}
