extern "C" unsigned long long __security_cookie;   // 0x000000014189C178
extern long long g_0000000141C77028;   // 0x0000000141C77028

extern "C" unsigned long long _rotr64(unsigned long long value, int shift);
#pragma intrinsic(_rotr64)

// 0x00000001414F4AB0
void* sub_00000001414F4AB0(void* pNewHandler)
{
    unsigned long long nCookie = __security_cookie;
    unsigned char nShift = static_cast<unsigned char>(nCookie & 0x3Fu);
    unsigned long long nEncoded = _rotr64(reinterpret_cast<unsigned long long>(pNewHandler), 64 - nShift) ^ nCookie;
    unsigned long long nOld = static_cast<unsigned long long>(g_0000000141C77028) ^ nCookie;
    g_0000000141C77028 = static_cast<long long>(nEncoded);
    return reinterpret_cast<void*>(_rotr64(nOld, nShift));
}
