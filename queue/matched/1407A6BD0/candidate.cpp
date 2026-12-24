extern "C" char* __cdecl strncpy(char* pDest, const char* pSrc, unsigned long long nCount);

// The body is here because the compiler of the original knew it.
// 0x0000000140795140
static __declspec(noinline) void sub_0000000140795140(unsigned int* pFlags, void* p2, ...)
{
    *pFlags |= 0x20003;
}

// Reports a value that is not "name(i0,i1)" and fails the parse.
// 0x00000001407A6BD0
int sub_00000001407A6BD0(const char* pText, unsigned int nLength, const char* szName, unsigned int* pFlags)
{
    char szValue[64] = {};
    strncpy(szValue, pText, nLength >= 64 ? 64 : nLength);
    sub_0000000140795140(pFlags, (void*)"syntax error in [%s]: \"%s\", expecting \"%s(i0,i1)\", with 'i0' and 'i1' two 32-bits integers", szName, szValue, szName);
    return 0;
}
