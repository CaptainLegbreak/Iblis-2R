extern "C" unsigned long __cdecl _byteswap_ulong(unsigned long nValue);
#pragma intrinsic(_byteswap_ulong)
struct sub_0000000141402640_State { char pad[0x38]; unsigned int* pWords; };

// 0x0000000141402640
void sub_0000000141402640(sub_0000000141402640_State* pState, unsigned int* pOut)
{
    const unsigned int* pIn = pState->pWords;
    for (unsigned __int64 n = 5; n != 0; n--)
        { unsigned int x = *pIn++; *pOut++ = (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24); }
}
