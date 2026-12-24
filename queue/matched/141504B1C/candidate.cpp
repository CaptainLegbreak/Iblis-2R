extern "C" unsigned __int64 __cdecl _rotr64(unsigned __int64 nValue, int nShift);
#pragma intrinsic(_rotr64)
extern "C" unsigned __int64 __security_cookie;   // 0x000000014189C178
extern unsigned __int64 g_0000000141C77618;   // 0x0000000141C77618

// 0x0000000141504B1C
void sub_0000000141504B1C(void* pValue)
{
    g_0000000141C77618 = _rotr64((unsigned __int64)pValue, 64 - (int)(__security_cookie & 63)) ^ __security_cookie;
}
