extern "C" char* __cdecl strncpy(char* pDest, const char* pSrc, unsigned long long nCount);

// The body is here because the compiler of the original knew it.
// 0x0000000140806260
static __declspec(noinline) void sub_0000000140806260(unsigned int* pFlags, void* p2, ...)
{
    *pFlags |= 0x20003;
}

// Reports a value that is not "name(i0,i1)" and fails the parse.
// 0x0000000140817CF0
int sub_0000000140817CF0(const char* pText, unsigned int nLength, const char* szName, unsigned int* pFlags)
{
    char szValue[64] = {};
    strncpy(szValue, pText, nLength >= 64 ? 64 : nLength);
    sub_0000000140806260(pFlags, (void*)"syntax error in [%s]: \"%s\", expecting \"%s(i0,i1)\", with 'i0' and 'i1' two 32-bits integers", szName, szValue, szName);
    return 0;
}
