extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotr64)
extern "C" unsigned __int64 __security_cookie;   // 0x000000014198B178
extern unsigned __int64 g_0000000141D66818;   // 0x0000000141D66818

// 0x00000001415931DC
void sub_00000001415931DC(void* pValue)
{
    g_0000000141D66818 = _rotr64((unsigned __int64)pValue, 64 - (int)(__security_cookie & 63)) ^ __security_cookie;
}
