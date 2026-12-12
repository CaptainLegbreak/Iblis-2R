extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);

// 0x0000000140087580
void sub_0000000140087580(unsigned __int64* pValue)
{
    *pValue = _rotr64(*pValue + 0x7F43AB8A00BD0DAF, 0x12);
}
